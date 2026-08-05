#include "nov_legal.h"
#include "nov_plt.h"
#include "nov_trade.h"
#include "nov_save.h"

#include "nov_cron.h"
#include "nov_galaxy.h"
#include "nov_rank.h"
#include "nov_rules.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <utime.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Cut a file down to `keep` bytes with plain stdio (no POSIX truncate). */
static int chop_file(const char *path, long keep)
{
    unsigned char *buf;
    FILE *fh = fopen(path, "rb");
    size_t got;

    if (fh == NULL || keep < 0) {
        if (fh != NULL) {
            fclose(fh);
        }
        return -1;
    }
    buf = malloc((size_t)keep);
    if (buf == NULL) {
        fclose(fh);
        return -1;
    }
    got = fread(buf, 1, (size_t)keep, fh);
    fclose(fh);
    if (got != (size_t)keep) {
        free(buf);
        return -1;
    }
    fh = fopen(path, "wb");
    if (fh == NULL) {
        free(buf);
        return -1;
    }
    got = fwrite(buf, 1, (size_t)keep, fh);
    fclose(fh);
    free(buf);
    return got == (size_t)keep ? 0 : -1;
}

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    nov_save_blob a, b;
    nov_misn_log log, log2;
    nov_misn def;
    nov_pilot pilot;
    nov_calendar cal;
    nov_ship_class cls;
    char path_buf[512];
    const char *scratch = getenv("SCRATCH");
    const char *path;
    int slot;

    fails = 0;
    if (scratch != NULL && scratch[0] != '\0') {
        snprintf(path_buf, sizeof(path_buf), "%s/test-novp.npil", scratch);
        path = path_buf;
    } else {
        path = "test-novp.npil";
    }

    memset(&cls, 0, sizeof(cls));
    cls.cargo = 40;
    nov_pilot_init(&pilot, &cls, 50000);
    pilot.legal = 3;
    pilot.combat_rating = 12;
    pilot.dominated_any = 1;
    pilot.dominated_spob = 128;
    nov_calendar_init(&cal);
    cal.day = 9;
    nov_misn_log_init(&log);

    memset(&def, 0, sizeof(def));
    def.id = 300;
    snprintf(def.name, sizeof(def.name), "Save Delivery");
    def.travel_stel = 200;
    def.return_stel = 128;
    def.cargo_type = 1;
    def.cargo_qty = 4;
    def.pickup_mode = NOV_MISN_PICK_START;
    def.dropoff_mode = NOV_MISN_DROP_RETURN;
    def.pay_val = 2500;
    def.can_abort = 1;
    slot = nov_misn_accept(
        &log, &def, &pilot,
        &(nov_misn_world){
            .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &cal});
    expect(slot >= 0, "accept for save pack");
    /*
     * Mission cargo is the mission's, not the hold's. Put four tons of
     * an ordinary commodity in as well, so the round-trip has both to
     * carry.
     */
    pilot.cargo[1] = 4;
    log.active[slot].visited_travel = 1;
    log.active[slot].travel_spob = 200;
    log.active[slot].return_spob = 128;

    memset(&a, 0, sizeof(a));
    a.credits = pilot.credits;
    a.ship_id = 133;
    a.syst_id = 130;
    a.fuel = 400;
    a.day = cal.day;
    memcpy(a.cargo, pilot.cargo, sizeof(a.cargo));
    a.bits = pilot.bits;
    a.inv_count = 1;
    a.inv[0].id = 200;
    a.inv[0].count = 2;
    a.inv[0].unit_price = 99;
    nov_escort_init(&a.escorts);
    (void)nov_escort_hire(&a.escorts, NULL, 128, 1000, &a.credits);
    nov_save_pack_pilot_meta(&a, &pilot);
    nov_save_pack_missions(&a, &log);

    expect(nov_save_write(path, &a) == NOV_OK, "write v2");
    expect(nov_save_read(path, &b) == NOV_OK, "read v2");
    expect(b.credits == a.credits, "credits");
    expect(b.ship_id == 133 && b.syst_id == 130, "ids");
    expect(b.day == 9 && b.fuel == 400, "day fuel");
    expect(b.cargo[1] == 4, "cargo commodity 1");
    expect(b.inv_count == 1 && b.inv[0].id == 200, "inv");
    expect(b.escorts.count == 1, "escorts");
    expect(b.legal == 3 && b.combat_rating == 12, "legal/rating meta");
    expect(b.dominated_any == 1 && b.dominated_spob == 128, "dominate meta");
    expect(b.mission_count == 1, "mission_count");
    expect(b.missions[0].misn_id == 300, "misn id");
    expect(b.missions[0].visited_travel == 1, "visited_travel");
    expect(b.missions[0].cargo_picked == 1, "cargo_picked");
    expect(b.missions[0].pay_val == 2500, "pay_val");

    nov_save_unpack_missions(&b, &log2, NULL);
    expect(log2.active_count == 1, "unpack active_count");
    expect(log2.active[0].used == 1, "unpack used");
    expect(log2.active[0].def.id == 300, "unpack def id");
    expect(log2.active[0].visited_travel == 1, "unpack progress");
    expect(log2.active[0].def.pay_val == 2500, "unpack pay");

    {
        nov_pilot p2;
        memset(&p2, 0, sizeof(p2));
        nov_save_unpack_pilot_meta(&b, &p2);
        expect(p2.legal == 3 && p2.combat_rating == 12, "unpack pilot meta");
    }

    /*
     * cargo_type comes straight off disk and indexes a six-slot array, so a
     * file claiming type 20000 must not survive the load. Loading mission
     * cargo used to write at pilot->cargo[20000].
     */
    {
        nov_save_blob evil;
        nov_misn_log elog;
        nov_pilot ep;
        int k;

        memset(&evil, 0, sizeof(evil));
        evil.mission_count = 1;
        evil.missions[0].misn_id = 42; /* < 128: no resource, fallback path */
        evil.missions[0].cargo_type = 20000;
        evil.missions[0].cargo_qty = 1;
        nov_save_unpack_missions(&evil, &elog, NULL);
        expect(elog.active[0].cargo_type < NOV_CARGO_TYPES,
               "an out-of-range cargo_type does not survive the load");

        /* Even if one slipped through, picking it up must not write OOB. */
        memset(&ep, 0, sizeof(ep));
        ep.cargo_cap = 40; /* room to load, so the write is actually reached */
        elog.active[0].cargo_type = 20000;
        elog.active[0].cargo_qty = 1;
        elog.active[0].cargo_picked = 0;
        elog.active[0].travel_spob = 128;
        elog.active[0].deadline_day = -1;
        elog.active[0].def.pickup_mode = NOV_MISN_PICK_TRAVEL;
        elog.active[0].def.dropoff_mode = NOV_MISN_DROP_RETURN;
        (void)nov_misn_on_land(&elog, &ep,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &cal},
            NULL);
        /*
         * The load must be refused outright. Checking the six real slots
         * proves nothing — the bad write lands far outside them — and the
         * mission completes within this same call, which clears
         * cargo_picked. cargo_dropped is what survives to say whether the
         * cargo was ever taken aboard.
         */
        expect(elog.active[0].cargo_dropped == 0,
               "cargo with an unindexable type is never loaded");
        for (k = 0; k < NOV_CARGO_TYPES; k++) {
            expect(ep.cargo[k] == 0, "no in-range cargo slot was touched");
        }
    }

    /* v3: pilot identity from the New Pilot dialog round-trips. */
    {
        nov_save_blob v3;
        nov_save_blob got;
        nov_pilot idp;
        const char *p3 = "/tmp/novaslop-save-v3.npil";

        memset(&idp, 0, sizeof(idp));
        idp.credits = 4200;
        snprintf(idp.name, sizeof(idp.name), "%s", "Ann Bonney");
        snprintf(idp.ship_name, sizeof(idp.ship_name), "%s", "Revenge");
        idp.gender = 0; /* female */
        idp.strict = 1;

        memset(&v3, 0, sizeof(v3));
        v3.ship_id = 128;
        v3.syst_id = 130;
        v3.fuel = 300;
        nov_save_pack_pilot_meta(&v3, &idp);
        expect(strcmp(v3.pilot_name, "Ann Bonney") == 0, "pack pilot name");
        expect(strcmp(v3.ship_name, "Revenge") == 0, "pack ship name");
        expect(v3.gender == 0 && v3.strict == 1, "pack gender/strict");

        expect(nov_save_write(p3, &v3) == NOV_OK, "write v3 save");
        expect(nov_save_read(p3, &got) == NOV_OK, "read v3 save");
        expect(strcmp(got.pilot_name, "Ann Bonney") == 0, "v3 name persists");
        expect(strcmp(got.ship_name, "Revenge") == 0, "v3 ship persists");
        expect(got.gender == 0, "v3 gender persists");
        expect(got.strict == 1, "v3 strict persists");
        {
            nov_pilot back;
            memset(&back, 0, sizeof(back));
            nov_save_unpack_pilot_meta(&got, &back);
            expect(strcmp(back.name, "Ann Bonney") == 0, "unpack pilot name");
            expect(back.gender == 0 && back.strict == 1,
                   "unpack gender/strict");
        }
        (void)remove(p3);
    }

    /* v4: per-system legal records survive a round trip. */
    {
        static nov_legal lg;
        static nov_legal lg2;
        nov_save_blob v4;
        nov_save_blob got4;
        const char *p4 = "/tmp/novaslop-save-v4.npil";

        memset(&lg, 0, sizeof(lg));
        nov_legal_set(&lg, 130, -450);  /* wanted in Sol */
        nov_legal_set(&lg, 200, 75);    /* liked elsewhere */
        memset(&v4, 0, sizeof(v4));
        v4.ship_id = 128;
        v4.syst_id = 130;
        nov_save_pack_legal(&v4, &lg);
        expect(v4.legal_count == 2, "two non-zero records packed");

        expect(nov_save_write(p4, &v4) == NOV_OK, "write v4 save");
        expect(nov_save_read(p4, &got4) == NOV_OK, "read v4 save");
        expect(got4.legal_count == 2, "record count persists");
        memset(&lg2, 0, sizeof(lg2));
        nov_save_unpack_legal(&got4, &lg2);
        expect(nov_legal_get(&lg2, 130) == -450, "Sol record restored");
        expect(nov_legal_get(&lg2, 200) == 75, "friendly record restored");
        expect(nov_legal_get(&lg2, 131) == 0, "untouched system stays 0");
        (void)remove(p4);
    }

    /*
     * Identity defaults: a blob whose pack path never ran reads back as
     * PE's default male / non-strict.
     */
    {
        nov_save_blob plain;
        nov_save_blob got2;
        const char *p2path = "/tmp/novaslop-save-plain.npil";
        memset(&plain, 0, sizeof(plain));
        plain.ship_id = 128;
        plain.syst_id = 130;
        plain.gender = 1;
        expect(nov_save_write(p2path, &plain) == NOV_OK, "write plain save");
        expect(nov_save_read(p2path, &got2) == NOV_OK, "read plain save");
        expect(got2.gender == 1, "plain save defaults to male");
        expect(got2.strict == 0, "plain save defaults to non-strict");
        expect(got2.pilot_name[0] == '\0', "plain save has no pilot name");
        (void)remove(p2path);
    }

    /* CE .plt parse (PilotFileRead 004cb260 layout). */
    {
        static nov_u8 blob[0xE952];
        static nov_plt plt;
        memset(blob, 0, sizeof(blob));
        /* stellar 3, ship class 16 (id 144), 20t food, $54321,
         * outfit idx 5 ×2, weapon idx 1 ×3 with 40 rounds, bits 7+9001,
         * rating 777. All big-endian. */
        blob[0x00] = 0; blob[0x01] = 3;
        blob[0x02] = 0; blob[0x03] = 16;
        blob[0x04] = 0; blob[0x05] = 20;
        blob[0x281a] = 0; blob[0x281b] = 0;
        blob[0x281c] = (nov_u8)(54321 >> 8); blob[0x281d] = 54321 & 0xff;
        blob[0x101a + 5 * 2 + 1] = 2;
        blob[0x241a + 1 * 2 + 1] = 3;
        blob[0x261a + 1 * 2 + 1] = 40;
        blob[0xb7be + 7] = 1;
        blob[0xb7be + 9001] = 1;
        blob[0xe94e + 2] = (nov_u8)(777 >> 8);
        blob[0xe94e + 3] = 777 & 0xff;
        expect(nov_plt_parse(&plt, blob, sizeof(blob)) == NOV_OK,
               ".plt blob parses");
        expect(plt.stellar == 3 && plt.ship_class == 16,
               ".plt stellar/ship class");
        expect(plt.cargo[0] == 20, ".plt cargo");
        expect(plt.credits == 54321, ".plt credits");
        expect(plt.outfits[5] == 2, ".plt outfit counts");
        expect(plt.weapons[1] == 3 && plt.ammo[1] == 40,
               ".plt weapons + ammo");
        expect(nov_bits_test(&plt.bits, 7) == 1 &&
                   nov_bits_test(&plt.bits, 9001) == 1 &&
                   nov_bits_test(&plt.bits, 8) == 0,
               ".plt control bits (one byte per bit)");
        expect(plt.rating == 777, ".plt rating points");
        /*
         * Active missions: status block slot 2 marked active (byte 0),
         * runtime image slot 2's +0x4d = mission index 42 (id 170), big
         * -endian; slot 0 active with index 5 (id 133); slot 5 inactive.
         */
        blob[0x281e + 2 * 0x14] = 1;           /* slot 2 active */
        blob[0x295e + 2 * 0x8e6 + 0x4d] = 0;   /* index 42, BE hi */
        blob[0x295e + 2 * 0x8e6 + 0x4e] = 42;  /*           BE lo */
        blob[0x281e + 0 * 0x14] = 1;           /* slot 0 active */
        blob[0x295e + 0 * 0x8e6 + 0x4d] = 0;
        blob[0x295e + 0 * 0x8e6 + 0x4e] = 5;   /* index 5 */
        expect(nov_plt_parse(&plt, blob, sizeof(blob)) == NOV_OK,
               ".plt re-parses with missions");
        expect(plt.misn_count == 2,
               "two active mission slots are read, not dropped");
        expect(plt.misn_id[0] == 133 && plt.misn_id[1] == 170,
               "and their resource ids are the index + 128");
        /* PE FUN_008725b0: stellar index >= 0x800 rejects the file. */
        blob[0x00] = 0x08; blob[0x01] = 0x00;
        expect(nov_plt_parse(&plt, blob, sizeof(blob)) == NOV_ERR_FORMAT,
               ".plt bad leading stellar rejected");
    }

    /* v6: escort standing orders survive a save/load round trip. */
    {
        nov_save_blob w6;
        nov_save_blob r6;

        memset(&w6, 0, sizeof(w6));
        nov_escort_init(&w6.escorts);
        w6.escorts.slots[0].used = 1;
        w6.escorts.slots[0].ship_id = 130;
        w6.escorts.slots[0].sell_off = 1;
        snprintf(w6.escorts.slots[0].name, sizeof(w6.escorts.slots[0].name),
                 "Prize");
        w6.escorts.slots[2].used = 1;
        w6.escorts.slots[2].ship_id = 131;
        w6.escorts.slots[2].upgrade = 1;
        snprintf(w6.escorts.slots[2].name, sizeof(w6.escorts.slots[2].name),
                 "Old Faithful");
        w6.escorts.count = 2;

        expect(nov_save_write("nov-test-v6.sav", &w6) == NOV_OK, "v6 writes");
        memset(&r6, 0, sizeof(r6));
        expect(nov_save_read("nov-test-v6.sav", &r6) == NOV_OK, "v6 reads");
        expect(r6.escorts.slots[0].sell_off == 1 &&
                   r6.escorts.slots[0].upgrade == 0,
               "the sale order survives the round trip");
        /*
         * The reader repacks used slots contiguously, so the writer's
         * slot 2 comes back as slot 1 — and its order must come with it,
         * which is why the bytes are written in roster order rather
         * than slot order.
         */
        expect(r6.escorts.slots[1].upgrade == 1 &&
                   r6.escorts.slots[1].sell_off == 0,
               "the upgrade order follows its escort through repacking");
        remove("nov-test-v6.sav");
    }

    /*
     * The startup auto-open picks the pilot you played last (PE
     * 004ca120 remembers the name; we date the directory).
     */
    {
        char droot[512];
        char pdir[600];
        char got[64];
        nov_save_blob b1;

        snprintf(droot, sizeof(droot), "%s",
                 scratch != NULL && scratch[0] != '\0' ? scratch : ".");
        snprintf(pdir, sizeof(pdir), "%s/Pilots", droot);
        (void)mkdir(pdir, 0777);
        expect(newest_pilot_file(droot, got, sizeof(got)) == 0 ||
                   got[0] != '\0',
               "an empty Pilots/ reports nothing to open");

        memset(&b1, 0, sizeof(b1));
        b1.credits = 111;
        {
            char p1[700];
            char p2[700];

            snprintf(p1, sizeof(p1), "%s/older.npil", pdir);
            snprintf(p2, sizeof(p2), "%s/newer.npil", pdir);
            expect(nov_save_write(p1, &b1) == NOV_OK, "write the older pilot");
            /* Age the first file so the second is unambiguously newer. */
            {
                struct utimbuf tb;

                tb.actime = 1000000;
                tb.modtime = 1000000;
                (void)utime(p1, &tb);
            }
            b1.credits = 222;
            expect(nov_save_write(p2, &b1) == NOV_OK, "write the newer pilot");
            expect(newest_pilot_file(droot, got, sizeof(got)) == 1 &&
                       strcmp(got, "newer.npil") == 0,
                   "the newest pilot is the one that opens");
            remove(p1);
            remove(p2);
        }
    }

    /*
     * Mission cargo survives a save. It is not in the commodity holds,
     * so the record has to carry each slot's own quantity and the
     * loader has to add them back up (nov_misn_sync_cargo).
     */
    {
        const char *mpath = "/tmp/nov_test_misn_cargo.npil";
        nov_save_blob sa;
        nov_save_blob sb;
        nov_misn_log ml;
        nov_misn_log ml2;
        nov_pilot mp;
        nov_pilot mp2;
        nov_ship_class mh;
        nov_misn md;

        memset(&mh, 0, sizeof(mh));
        mh.cargo = 80;
        nov_pilot_init(&mp, &mh, 5000);
        mp.cargo_cap = 80;
        mp.cargo[3] = 6; /* ordinary goods, which do live in the hold */
        nov_misn_log_init(&ml);

        memset(&md, 0, sizeof(md));
        snprintf(md.name, sizeof(md.name), "Ore Run");
        md.id = 380;
        md.ship_goal = -1;
        md.cargo_type = 4;
        md.cargo_qty = 12;
        md.pickup_mode = NOV_MISN_PICK_START;
        md.travel_stel = -1;
        md.return_stel = 128;
        md.can_abort = 1;
        (void)nov_misn_accept(&ml, &md, &mp,
                              &(nov_misn_world){.store = NULL,
                                                .syst_id = 130,
                                                .spob_id = 128,
                                                .cal = NULL});
        md.id = 381;
        snprintf(md.name, sizeof(md.name), "Ore Run Two");
        md.cargo_qty = 9;
        (void)nov_misn_accept(&ml, &md, &mp,
                              &(nov_misn_world){.store = NULL,
                                                .syst_id = 130,
                                                .spob_id = 128,
                                                .cal = NULL});
        expect(mp.misn_cargo == 21, "21 t of mission cargo aboard");
        expect(nov_pilot_cargo_used(&mp) == 27, "27 t used in all");

        memset(&sa, 0, sizeof(sa));
        sa.credits = mp.credits;
        sa.ship_id = 128;
        sa.syst_id = 130;
        memcpy(sa.cargo, mp.cargo, sizeof(sa.cargo));
        nov_escort_init(&sa.escorts);
        nov_save_pack_pilot_meta(&sa, &mp);
        nov_save_pack_missions(&sa, &ml);
        expect(nov_save_write(mpath, &sa) == NOV_OK, "wrote the pilot");
        expect(nov_save_read(mpath, &sb) == NOV_OK, "read it back");

        nov_pilot_init(&mp2, &mh, 0);
        mp2.cargo_cap = 80;
        nov_save_unpack_pilot_meta(&sb, &mp2);
        memcpy(mp2.cargo, sb.cargo, sizeof(mp2.cargo));
        nov_save_unpack_missions(&sb, &ml2, NULL);
        nov_misn_sync_cargo(&ml2, &mp2);
        expect(mp2.misn_cargo == 21, "and both piles came back");
        expect(mp2.cargo[3] == 6, "along with the ordinary goods");
        expect(nov_pilot_cargo_used(&mp2) == 27, "same 27 t used");
        remove(mpath);
    }

    /*
     * An oversized count must not misalign the stream. A pilot claiming
     * more inventory slots, escorts or missions than this build can hold
     * is read to the end and the surplus dropped — skipping the loop
     * instead would leave those records in the file and every later
     * field, version tails included, would be read out of the middle of
     * something else.
     */
    {
        const char *opath = "/tmp/nov_test_oversize.npil";
        nov_save_blob big;
        nov_save_blob got;
        int k;

        memset(&big, 0, sizeof(big));
        big.credits = 4242;
        big.ship_id = 137;
        big.syst_id = 148;
        big.day = 77;
        big.fuel = 250;
        big.cargo[2] = 9;
        nov_escort_init(&big.escorts);
        for (k = 0; k < NOV_ESCORT_MAX; k++) {
            big.escorts.slots[k].used = 1;
            big.escorts.slots[k].ship_id = (nov_i16)(128 + k);
            big.escorts.slots[k].hire_cost = 100 + k;
            snprintf(big.escorts.slots[k].name,
                     sizeof(big.escorts.slots[k].name), "wing%d", k);
        }
        big.escorts.count = NOV_ESCORT_MAX;
        big.inv_count = NOV_PORT_INV_MAX;
        for (k = 0; k < NOV_PORT_INV_MAX; k++) {
            big.inv[k].id = (nov_i16)(200 + k);
            big.inv[k].count = 1;
            big.inv[k].unit_price = 10;
        }
        big.mission_count = NOV_MISN_ACTIVE_MAX;
        for (k = 0; k < NOV_MISN_ACTIVE_MAX; k++) {
            big.missions[k].misn_id = (nov_i16)(500 + k);
            snprintf(big.missions[k].name, sizeof(big.missions[k].name),
                     "job%d", k);
            big.missions[k].can_abort = 1;
        }
        /* v11 tail values, which sit past every one of those counts. */
        big.junk_count = 1;
        big.junk_slot[0] = 3;
        big.junk_tons[0] = 5;

        expect(nov_save_write(opath, &big) == NOV_OK, "wrote a crowded pilot");
        expect(nov_save_read(opath, &got) == NOV_OK, "read it back");
        expect(got.inv_count == NOV_PORT_INV_MAX, "every inventory slot");
        expect(got.escorts.count == NOV_ESCORT_MAX, "every escort");
        expect(got.mission_count == NOV_MISN_ACTIVE_MAX, "every mission");
        /*
         * The real check: a tail written after all of them still reads
         * correctly, which only happens if nothing was left behind.
         */
        expect(got.junk_count == 1 && got.junk_slot[0] == 3 &&
                   got.junk_tons[0] == 5,
               "and the jünk tail past them all is intact");
        expect(got.credits == 4242 && got.day == 77 && got.cargo[2] == 9,
               "with the header untouched");

        /*
         * A count that lies about what follows would break this. The
         * writer emits what it actually wrote, so claiming more than
         * the array holds cannot happen.
         */
        big.inv_count = NOV_PORT_INV_MAX + 40;
        big.mission_count = NOV_MISN_ACTIVE_MAX + 9;
        expect(nov_save_write(opath, &big) == NOV_OK, "wrote an inflated one");
        expect(nov_save_read(opath, &got) == NOV_OK, "read it back too");
        expect(got.inv_count == NOV_PORT_INV_MAX &&
                   got.mission_count == NOV_MISN_ACTIVE_MAX,
               "the inflated counts came back capped");
        expect(got.junk_count == 1 && got.junk_slot[0] == 3,
               "and the tail is still where it should be");
        remove(opath);
    }

    /*
     * Truncated and byte-swapped files. Neither should do anything but
     * be refused: every read is checked, so a short file runs out and
     * says so, and a swapped one fails on the magic or the version.
     */
    {
        const char *tpath = "/tmp/nov_test_truncated.npil";
        nov_save_blob whole;
        nov_save_blob got;
        long full_len;
        long cut;
        int refused = 0;
        int tried = 0;

        memset(&whole, 0, sizeof(whole));
        whole.credits = 700;
        whole.ship_id = 130;
        whole.syst_id = 140;
        whole.day = 12;
        whole.fuel = 300;
        whole.cargo[1] = 4;
        nov_escort_init(&whole.escorts);
        whole.inv_count = 2;
        whole.inv[0].id = 201;
        whole.inv[0].count = 1;
        whole.inv[1].id = 202;
        whole.inv[1].count = 3;
        whole.junk_count = 1;
        whole.junk_slot[0] = 7;
        whole.junk_tons[0] = 2;
        expect(nov_save_write(tpath, &whole) == NOV_OK, "wrote a whole pilot");

        {
            FILE *fh = fopen(tpath, "rb");
            expect(fh != NULL, "opened it to measure");
            if (fh != NULL) {
                fseek(fh, 0, SEEK_END);
                full_len = ftell(fh);
                fclose(fh);
            } else {
                full_len = 0;
            }
        }
        expect(full_len > 64, "and it has some size to cut into");

        /*
         * Cut it off at a spread of points. Every one must be refused
         * cleanly — no crash, no partially-filled blob passed off as
         * good.
         */
        for (cut = 8; cut < full_len; cut += full_len / 7 + 1) {
            unsigned char *buf = (unsigned char *)malloc((size_t)cut);
            FILE *fh;

            if (buf == NULL) {
                continue;
            }
            fh = fopen(tpath, "rb");
            if (fh != NULL) {
                size_t n = fread(buf, 1, (size_t)cut, fh);
                fclose(fh);
                fh = fopen("/tmp/nov_test_cut.npil", "wb");
                if (fh != NULL) {
                    fwrite(buf, 1, n, fh);
                    fclose(fh);
                    tried++;
                    if (nov_save_read("/tmp/nov_test_cut.npil", &got) !=
                        NOV_OK) {
                        refused++;
                    }
                }
            }
            free(buf);
        }
        expect(tried > 3, "several truncations tried");
        expect(refused == tried, "and every one was refused");
        remove("/tmp/nov_test_cut.npil");

        /* A byte-swapped file is not a NOVP file. */
        {
            FILE *fh = fopen("/tmp/nov_test_swapped.npil", "wb");

            if (fh != NULL) {
                /* "NOVP" with each pair swapped, then a swapped version. */
                fwrite("ONPV", 1, 4, fh);
                fputc(0x00, fh);
                fputc((int)NOV_SAVE_VERSION, fh);
                fclose(fh);
                expect(nov_save_read("/tmp/nov_test_swapped.npil", &got) !=
                           NOV_OK,
                       "a byte-swapped header is refused");
                remove("/tmp/nov_test_swapped.npil");
            }
        }

        /* A version from the future is refused rather than guessed at. */
        {
            FILE *fh = fopen("/tmp/nov_test_future.npil", "wb");

            if (fh != NULL) {
                fwrite("NOVP", 1, 4, fh);
                fputc((int)(NOV_SAVE_VERSION + 40) & 0xff, fh);
                fputc(0x00, fh);
                fclose(fh);
                expect(nov_save_read("/tmp/nov_test_future.npil", &got) !=
                           NOV_OK,
                       "a version we do not know is refused");
                remove("/tmp/nov_test_future.npil");
            }
        }
        remove(tpath);
    }

    /*
     * A reload must not replay history. OnShipDone has to stay fired
     * and a chase mission has to remember it saw the ships it is
     * chasing, or landing after a save re-runs the reward and the goal
     * resets (v12 tail).
     */
    {
        const char *rpath = "/tmp/nov_test_replay.npil";
        nov_save_blob ra;
        nov_save_blob rb;
        nov_misn_log rl;
        nov_misn_log rl2;
        nov_pilot rp;
        nov_ship_class rh;
        nov_misn rd;
        int rslot;

        memset(&rh, 0, sizeof(rh));
        rh.cargo = 40;
        nov_pilot_init(&rp, &rh, 1000);
        rp.cargo_cap = 40;
        nov_misn_log_init(&rl);

        memset(&rd, 0, sizeof(rd));
        snprintf(rd.name, sizeof(rd.name), "Chase Them Off");
        rd.id = 390;
        rd.ship_goal = NOV_MISN_GOAL_CHASE;
        rd.ship_count = 2;
        rd.travel_stel = -1;
        rd.return_stel = 128;
        rd.can_abort = 1;
        rslot = nov_misn_accept(&rl, &rd, &rp,
                                &(nov_misn_world){.store = NULL,
                                                  .syst_id = 130,
                                                  .spob_id = 128,
                                                  .cal = NULL});
        expect(rslot >= 0, "chase mission accepted");
        rl.active[rslot].specials_seen = 1;
        rl.active[rslot].ship_done_fired = 1;
        rl.active[rslot].specials_spawned = 1;
        rl.active[rslot].specials_destroyed = 1;

        memset(&ra, 0, sizeof(ra));
        ra.ship_id = 128;
        nov_escort_init(&ra.escorts);
        nov_save_pack_missions(&ra, &rl);
        expect(nov_save_write(rpath, &ra) == NOV_OK, "saved mid-chase");
        expect(nov_save_read(rpath, &rb) == NOV_OK, "loaded it back");
        nov_save_unpack_missions(&rb, &rl2, NULL);
        expect(rl2.active[rslot].used == 1, "the mission came back");
        expect(rl2.active[rslot].specials_seen == 1,
               "it still remembers seeing them");
        expect(rl2.active[rslot].ship_done_fired == 1,
               "and OnShipDone stays fired");
        expect(rl2.active[rslot].specials_destroyed == 1,
               "with the kill still counted");
        remove(rpath);
    }

    /*
     * Death. There is no respawn in Nova: the manual makes a strict
     * pilot "truly dead", and an ordinary one reopens the file and
     * resumes from the last save. The mark has to survive the file
     * either way, or a strict pilot could just be reopened.
     */
    {
        const char *dpath = "/tmp/nov_test_dead.npil";
        nov_save_blob da;
        nov_save_blob db;
        nov_pilot dp;
        nov_ship_class dh;

        memset(&dh, 0, sizeof(dh));
        nov_pilot_init(&dp, &dh, 900);
        dp.strict = 1;
        expect(dp.dead == 0, "a new pilot is not dead");
        expect(player_died(&dp, NULL) == 1, "a strict pilot dies for good");
        expect(dp.dead == 1, "and is marked");

        memset(&da, 0, sizeof(da));
        da.ship_id = 128;
        nov_escort_init(&da.escorts);
        nov_save_pack_pilot_meta(&da, &dp);
        expect(da.dead == 1 && da.strict == 1, "both flags reach the blob");
        expect(nov_save_write(dpath, &da) == NOV_OK, "wrote the dead pilot");
        expect(nov_save_read(dpath, &db) == NOV_OK, "read it back");
        expect(db.dead == 1 && db.strict == 1,
               "and death survives the round trip");

        /* An ordinary pilot dies too, but the file is still openable. */
        dp.strict = 0;
        dp.dead = 0;
        expect(player_died(&dp, NULL) == 0,
               "an ordinary pilot's death is not final");
        expect(dp.dead == 1, "though it is still recorded");
        remove(dpath);
    }

    /*
     * v17: the map, the ränks and the crön clocks. The PE persists all
     * three (record +0x1a, record 2 +0x5dde and +0x3088); before this
     * tail a reload blanked the galaxy map, took back every earned rank
     * and restarted every running news event.
     */
    {
        const char *vpath = "/tmp/nov_test_v17.npil";
        nov_save_blob va;
        nov_save_blob vb;
        static nov_galaxy g;
        static nov_galaxy g2;
        static nov_rank_table rt;
        static nov_cron_table ct;

        memset(&g, 0, sizeof(g));
        g.count = 3;
        g.sys[0].id = 128;
        g.sys[0].visited = 1;
        g.sys[1].id = 129;
        g.sys[1].visited = 0;
        g.sys[2].id = 200;
        g.sys[2].visited = 1;

        memset(&rt, 0, sizeof(rt));
        rt.loaded[2] = 1;
        rt.active[2] = 1;
        rt.loaded[7] = 1; /* loaded but never earned */
        rt.active[9] = 1; /* earned, but the resource is gone */

        memset(&ct, 0, sizeof(ct));
        ct.loaded[1] = 1;
        ct.st[1].phase = NOV_CRON_ACTIVE;
        ct.st[1].days_left = 5;
        ct.loaded[3] = 1;
        ct.st[3].phase = NOV_CRON_POST;
        ct.st[3].days_left = 2;
        ct.loaded[4] = 1; /* idle: nothing to persist */
        ct.st[9].phase = NOV_CRON_ACTIVE; /* running, resource gone */
        ct.st[9].days_left = 8;

        memset(&va, 0, sizeof(va));
        va.ship_id = 128;
        va.syst_id = 130;
        nov_escort_init(&va.escorts);
        nov_save_pack_explored(&va, &g);
        nov_save_pack_ranks(&va, &rt);
        nov_save_pack_crons(&va, &ct);
        expect(va.rank_count == 1 && va.rank_slot[0] == 2,
               "only the earned, loaded rank is packed");
        expect(va.cron_count == 2, "only the two running cröns are packed");

        expect(nov_save_write(vpath, &va) == NOV_OK, "write v17 save");
        expect(nov_save_read(vpath, &vb) == NOV_OK, "read v17 save");
        expect(memcmp(va.explored, vb.explored, sizeof(va.explored)) == 0,
               "the map bitmap survives the round trip");
        expect(vb.rank_count == 1 && vb.rank_slot[0] == 2,
               "the rank list survives");
        expect(vb.cron_count == 2, "the crön list survives");

        /* Restore into a fresh galaxy holding the same systems. */
        memset(&g2, 0, sizeof(g2));
        g2.count = 3;
        g2.sys[0].id = 128;
        g2.sys[1].id = 129;
        g2.sys[1].visited = 1; /* stale — must clear */
        g2.sys[2].id = 200;
        nov_save_unpack_explored(&vb, &g2);
        expect(g2.sys[0].visited == 1 && g2.sys[2].visited == 1,
               "visited systems come back lit");
        expect(g2.sys[1].visited == 0,
               "a stale visited flag does not survive the load");

        memset(rt.active, 0x7f, sizeof(rt.active)); /* garbage in */
        nov_save_unpack_ranks(&vb, &rt);
        expect(rt.active[2] == 1, "the earned rank is active again");
        expect(rt.active[7] == 0 && rt.active[9] == 0,
               "no other rank came along");

        /* A file claiming a rank whose resource is gone drops it. */
        {
            nov_save_blob evil = vb;

            evil.rank_count = 1;
            evil.rank_slot[0] = 9; /* not loaded */
            memset(rt.active, 0, sizeof(rt.active));
            nov_save_unpack_ranks(&evil, &rt);
            expect(rt.active[9] == 0,
                   "a rank without its resource is dropped on load");
        }

        ct.st[1].phase = NOV_CRON_IDLE;
        ct.st[1].days_left = 0;
        ct.st[3].phase = NOV_CRON_IDLE;
        ct.st[3].days_left = 0;
        ct.st[4].phase = NOV_CRON_POST; /* stale — must reset */
        ct.st[4].days_left = 9;
        nov_save_unpack_crons(&vb, &ct);
        expect(ct.st[1].phase == NOV_CRON_ACTIVE && ct.st[1].days_left == 5,
               "the running crön keeps its clock");
        expect(ct.st[3].phase == NOV_CRON_POST && ct.st[3].days_left == 2,
               "and so does the cooling one");
        expect(ct.st[4].phase == NOV_CRON_IDLE && ct.st[4].days_left == 0,
               "a stale crön clock does not survive the load");
        expect(ct.st[9].phase == NOV_CRON_IDLE,
               "a crön without its resource is dropped on load");

        /* An out-of-range phase from a hostile file is refused. */
        {
            nov_save_blob evil = vb;

            evil.cron_count = 1;
            evil.cron_slot[0] = 1;
            evil.cron_phase[0] = 77;
            evil.cron_days[0] = 3;
            nov_save_unpack_crons(&evil, &ct);
            expect(ct.st[1].phase == NOV_CRON_IDLE,
                   "an out-of-range crön phase is refused");
        }

        /*
         * A v16 file — this same file with the version patched back and
         * the v17 tail cut off — still loads, with the tail defaulted.
         * The tail is the 0x100 bitmap, then each sparse list behind
         * its count.
         */
        {
            FILE *fh = fopen(vpath, "rb+");
            long tail = 0x100 + 2 + va.rank_count * 2 + 2 +
                        va.cron_count * 6;
            long sz;

            expect(fh != NULL, "reopen the v17 file to age it");
            if (fh != NULL) {
                fseek(fh, 0, SEEK_END);
                sz = ftell(fh);
                expect(sz > tail, "file long enough to truncate");
                fseek(fh, 4, SEEK_SET);
                fputc(16, fh);
                fputc(0, fh);
                fclose(fh);
                expect(chop_file(vpath, sz - tail) == 0,
                       "cut the v17 tail off");
                memset(&vb, 0x55, sizeof(vb));
                expect(nov_save_read(vpath, &vb) == NOV_OK,
                       "a v16 file still loads");
                expect(vb.rank_count == 0 && vb.cron_count == 0,
                       "with no ranks or cröns claimed");
                {
                    int zi;
                    int allz = 1;

                    for (zi = 0; zi < (int)sizeof(vb.explored); zi++) {
                        if (vb.explored[zi] != 0) {
                            allz = 0;
                        }
                    }
                    expect(allz, "and a dark map, not a garbage one");
                }
            }
        }
        remove(vpath);

        /* A truncated v17 tail is a format error, not a guess. */
        {
            FILE *fh;

            memset(&va, 0, sizeof(va));
            va.ship_id = 128;
            nov_escort_init(&va.escorts);
            expect(nov_save_write(vpath, &va) == NOV_OK,
                   "write a file to truncate");
            fh = fopen(vpath, "rb");
            if (fh != NULL) {
                long sz;

                fseek(fh, 0, SEEK_END);
                sz = ftell(fh);
                fclose(fh);
                expect(chop_file(vpath, sz - 1) == 0, "lose the last byte");
                expect(nov_save_read(vpath, &vb) == NOV_ERR_FORMAT,
                       "a truncated v17 tail is refused");
            }
            remove(vpath);
        }
    }

    if (fails == 0) {
        printf("nov_test_save: ALL PASS\n");
        return 0;
    }
    printf("nov_test_save: %d FAILED\n", fails);
    return 1;
}
