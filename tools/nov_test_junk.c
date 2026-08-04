/*
 * jünk — specialised commodities (PE table DAT_005914bc, exchange rows
 * 6/7 in FUN_0048c730, loader pass in 004bd3c0).
 */
#include "nov_junk.h"
#include "nov_port.h"
#include "nov_save.h"
#include "nov_store.h"
#include "nov_trade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (cond) {
        printf("ok: %s\n", msg);
    } else {
        fprintf(stderr, "FAIL %s\n", msg);
        fails++;
    }
}

int main(void)
{
    fails = 0;

    /* Parse a synthetic record with the CE layout. */
    {
        nov_u8 blob[0x2a4];
        nov_junk j;

        memset(blob, 0, sizeof(blob));
        blob[0x01] = 0xdb; /* SoldAt1 219 */
        blob[0x02] = 0x01;
        blob[0x03] = 0xc1; /* SoldAt2 449 */
        /* SoldAt3.. left 0: reads as unused. */
        blob[0x11] = 0xa4; /* BoughtAt1 164 */
        blob[0x20] = 0x02;
        blob[0x21] = 0xee; /* BasePrice 750 */
        blob[0x23] = 0x03; /* Flags: tribbles + perishable */
        blob[0x25] = 0x08; /* ScanMask */
        memcpy(blob + 0x26, "ice-lizard pelts", 16);
        memcpy(blob + 0x66, "Pelts", 5);
        memcpy(blob + 0xa6, "b12", 3);
        memcpy(blob + 0x1a5, "!b13", 4);

        expect(nov_junk_parse(&j, 128, "Pelts", blob, sizeof(blob)) == NOV_OK,
               "parse synthetic jünk");
        expect(j.sold_at[0] == 219 && j.sold_at[1] == 449 &&
                   j.sold_at[2] == -1,
               "SoldAt list; zeros read as unused");
        expect(j.bought_at[0] == 164 && j.bought_at[1] == -1,
               "BoughtAt list");
        expect(j.base_price == 750 && j.flags == 3u && j.scan_mask == 8u,
               "BasePrice/Flags/ScanMask at 0x20/0x22/0x24");
        expect(strcmp(j.lc_name, "ice-lizard pelts") == 0 &&
                   strcmp(j.abbrev, "Pelts") == 0,
               "LCName and Abbrev");
        expect(strcmp(j.buy_on, "b12") == 0 && strcmp(j.sell_on, "!b13") == 0,
               "BuyOn at 0xa6, SellOn at 0x1a5");
        expect(nov_junk_parse(&j, 128, NULL, blob, 8) == NOV_ERR_FORMAT,
               "truncated record rejected");
    }

    /* Row seating: lists, ncb gates, and the last-match-wins scan. */
    {
        nov_junk_table t;
        nov_bits bits;

        nov_junk_table_init(&t);
        nov_bits_clear_all(&bits);
        t.loaded[0] = 1;
        t.def[0].sold_at[0] = 219;
        t.def[0].bought_at[0] = 164;
        t.loaded[9] = 1;
        t.def[9].sold_at[0] = 219; /* also sells here */

        expect(nov_junk_sold_here(&t, 219, &bits) == 9,
               "two sellers: the PE's scan keeps the last");
        expect(nov_junk_bought_here(&t, 164, &bits) == 0, "buyer seated");
        expect(nov_junk_bought_here(&t, 219, &bits) == -1,
               "selling stellar seats no buyer row");
        expect(nov_junk_sold_here(&t, 500, &bits) == -1,
               "unlisted stellar seats nothing");

        snprintf(t.def[9].sell_on, sizeof(t.def[9].sell_on), "b40");
        expect(nov_junk_sold_here(&t, 219, &bits) == 0,
               "SellOn false falls back to the earlier seller");
        nov_bits_set(&bits, 40);
        expect(nov_junk_sold_here(&t, 219, &bits) == 9,
               "SellOn true seats it again");
    }

    /* Prices: × spread on the bought row, ÷ on the sold row, truncated. */
    expect(nov_junk_price(750, 1.25f, 1) == 937,
           "pelts sell dear at 937 (937.5 truncated)");
    expect(nov_junk_price(750, 1.25f, 0) == 600, "pelts buy cheap at 600");
    /*
     * 1.1 lives as 1.10000002… in a float, exactly as the PE's double
     * 1.1 narrowed to float, so 750 × 1.1f is 825.00002 and truncates
     * to 825 — while 750 ÷ 1.1f is 681.81 and truncates to 681.
     */
    expect(nov_junk_price(750, 1.10f, 1) == 825,
           "criminal bought-row price 825");
    expect(nov_junk_price(750, 1.10f, 0) == 681,
           "criminal sold-row price truncates to 681");
    expect(nov_junk_price(0, 1.25f, 1) == 0, "no base, no trade");

    /* The hold counts jünk (PE FUN_0046a5d0's second loop). */
    {
        nov_pilot p;

        memset(&p, 0, sizeof(p));
        p.cargo_cap = 50;
        p.cargo[0] = 10;
        p.junk[3] = 15;
        p.junk[7] = 5;
        expect(nov_pilot_cargo_used(&p) == 30, "cargo used counts jünk");
        expect(nov_pilot_cargo_free(&p) == 20, "free hold shrinks with it");
    }

    /* Save round-trip: the v8 tail carries the holdings. */
    {
        nov_pilot p;
        nov_save_blob blob;
        char path_buf[512];
        const char *scratch = getenv("SCRATCH");
        const char *path = "test-junk.npil";
        nov_save_blob rd;

        if (scratch != NULL && scratch[0] != '\0') {
            snprintf(path_buf, sizeof(path_buf), "%s/test-junk.npil",
                     scratch);
            path = path_buf;
        }
        memset(&p, 0, sizeof(p));
        p.junk[2] = 40;
        p.junk[120] = 7;
        memset(&blob, 0, sizeof(blob));
        nov_save_pack_junk(&blob, &p);
        expect(blob.junk_count == 2, "pack keeps only carried types");
        expect(nov_save_write(path, &blob) == NOV_OK, "write v8 save");
        memset(&rd, 0, sizeof(rd));
        expect(nov_save_read(path, &rd) == NOV_OK, "read v8 save");
        memset(&p, 0xff, sizeof(p));
        nov_save_unpack_junk(&rd, &p);
        expect(p.junk[2] == 40 && p.junk[120] == 7 && p.junk[0] == 0,
               "v8 tail round-trips the holdings");
        remove(path);
    }

    /* CE data: the 23 stock records, pinned by the pelts. */
    {
        static nov_store store;

        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            nov_junk_table t;
            int n = nov_junk_table_load(&t, &store);
            nov_bits bits;

            nov_bits_clear_all(&bits);
            expect(n == 23, "CE data has 23 jünk");
            expect(t.loaded[0] &&
                       strcmp(t.def[0].name, "Vrenna Ice Lizard Pelts") == 0,
                   "record 128 is the pelts");
            expect(t.def[0].base_price == 750, "pelts base 750");
            expect(nov_junk_sold_here(&t, 219, &bits) == 0,
                   "pelts sold at spöb 219");
            expect(nov_junk_sold_here(&t, 449, &bits) == 0,
                   "pelts sold at spöb 449");
            expect(nov_junk_bought_here(&t, 164, &bits) == 0,
                   "pelts bought at spöb 164");
            nov_store_free(&store);
        } else {
            printf("skip: CE data for jünk load\n");
        }
    }

    if (fails == 0) {
        printf("nov_test_junk: ALL PASS\n");
        return 0;
    }
    printf("nov_test_junk: %d FAILED\n", fails);
    return 1;
}
