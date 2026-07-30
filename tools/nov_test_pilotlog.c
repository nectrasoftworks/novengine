/*
 * pilotlog.txt (PE FUN_004ca2c0): the field order, labels and column
 * alignment are taken from that function's format strings.
 */
#include "nov_pilotlog.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static int has(const char *buf, const char *needle)
{
    return strstr(buf, needle) != NULL;
}

int main(void)
{
    static nov_pilot p;
    static nov_player_vitals v;
    static nov_ship_class sc;
    static nov_syst sy;
    static nov_calendar cal;
    static nov_misn_log log;
    char buf[8192];
    const char *path = "/tmp/nov_pilotlog_test.txt";
    FILE *f;
    size_t n;

    memset(&p, 0, sizeof(p));
    memset(&v, 0, sizeof(v));
    memset(&sc, 0, sizeof(sc));
    memset(&sy, 0, sizeof(sy));
    memset(&log, 0, sizeof(log));
    nov_calendar_set_start(&cal, 23, 6, 1177, "", " NC");

    snprintf(p.name, sizeof(p.name), "%s", "Cade Connelly");
    snprintf(p.ship_name, sizeof(p.ship_name), "%s", "Hunter");
    p.gender = 1;
    p.strict = 0;
    p.credits = 25000;
    p.combat_rating = 7;
    p.legal = -12;
    p.cargo[2] = 5;
    p.inv_count = 1;
    p.inv[0].id = 160;
    p.inv[0].count = 2;
    v.fuel = 400;
    sc.id = 128;
    snprintf(sc.name, sizeof(sc.name), "%s", "Shuttle");
    sy.id = 130;
    snprintf(sy.name, sizeof(sy.name), "%s", "Sol");

    expect(nov_pilotlog_write(path, &p, &v, &sc, &sy, &cal, &log, NULL) ==
               NOV_OK,
           "pilot log writes");

    f = fopen(path, "rb");
    expect(f != NULL, "and can be read back");
    if (f == NULL) {
        printf("FAILED (%d)\n", fails ? fails : 1);
        return 1;
    }
    n = fread(buf, 1, sizeof(buf) - 1, f);
    buf[n] = '\0';
    fclose(f);

    expect(has(buf, "EV Nova pilot data dump"), "header line");
    expect(has(buf, "Pilot name:        Cade Connelly"),
           "pilot name at PE's column");
    expect(has(buf, "Pilot gender:      male"), "gender");
    expect(has(buf, "Strict play:       no"), "strict play");
    expect(has(buf, "Ship type:         Shuttle (128)"), "ship type and id");
    expect(has(buf, "Current system:    Sol (130)"), "system and id");
    expect(has(buf, "Legal status:      -12 (in system 130)"),
           "legal status carries its system");
    /* PE prints month/day/year, not day/month/year. */
    expect(has(buf, "Game date:         6/23/1177"),
           "date is month/day/year");
    expect(has(buf, "Fuel:              400.00"), "fuel to two decimals");
    expect(has(buf, "Cash:              25000"), "cash");
    expect(has(buf, "Kills:             7"), "kills");
    expect(has(buf, "  commodity 2: 5"), "cargo listed by commodity index");
    expect(has(buf, "  outfit 160: 2"), "outfits listed");
    expect(has(buf, "Active missions:"), "mission section present");

    /* Empty sections say "none", as the PE does. */
    {
        static nov_pilot q;
        char b2[4096];

        memset(&q, 0, sizeof(q));
        snprintf(q.name, sizeof(q.name), "%s", "Nobody");
        expect(nov_pilotlog_write(path, &q, &v, &sc, &sy, &cal, &log, NULL) ==
                   NOV_OK,
               "empty pilot log writes");
        f = fopen(path, "rb");
        if (f != NULL) {
            n = fread(b2, 1, sizeof(b2) - 1, f);
            b2[n] = '\0';
            fclose(f);
            expect(has(b2, "Current cargo:\n  none"), "empty cargo says none");
            expect(has(b2, "Current outfits:\n  none"),
                   "empty outfits says none");
            expect(has(b2, "Active missions:\n  none"),
                   "empty missions says none");
        }
    }

    remove(path);
    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
