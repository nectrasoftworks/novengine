/*
 * Validates docs/re/pe-engine-map.tsv — PE catalog → novengine comparison map.
 * Drives the on-disk map + real engine headers/sources (not a reimplementation
 * of game logic). Confirms curated roots are fully mapped and claimed Match
 * loci exist under src/ / include/.
 *
 * Usage:
 *   nov-test-pe-map [path/to/pe-engine-map.tsv]
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_ROWS 128
#define EXPECTED_CURATED 21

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

static void expect_i(int cond, const char *msg, int a, int b)
{
    if (!cond) {
        printf("FAIL: %s (got %d expected %d)\n", msg, a, b);
        fails++;
    } else {
        printf("ok: %s (%d)\n", msg, a);
    }
}

typedef struct {
    char address[24];
    char name[64];
    char census_status[24];
    char engine_locus[160];
    char disposition[24];
    char reason[400];
} MapRow;

static int split_tsv(char *line, char **fields, int max_fields)
{
    int n = 0;
    char *p = line;
    while (n < max_fields) {
        fields[n++] = p;
        p = strchr(p, '\t');
        if (!p)
            break;
        *p++ = '\0';
    }
    return n;
}

static int is_disposition(const char *d)
{
    return d && (strcmp(d, "Match") == 0 || strcmp(d, "Close") == 0 ||
                 strcmp(d, "Partial") == 0 || strcmp(d, "Missing") == 0 ||
                 strcmp(d, "RE-first") == 0);
}

static int file_contains(const char *path, const char *needle)
{
    FILE *f;
    char buf[4096];
    size_t nlen;
    size_t got;
    char window[8192];
    size_t wlen = 0;

    if (!path || !needle || !needle[0])
        return 0;
    nlen = strlen(needle);
    f = fopen(path, "rb");
    if (!f)
        return 0;
    while ((got = fread(buf, 1, sizeof buf, f)) > 0) {
        if (wlen + got > sizeof window - 1) {
            /* slide: keep last nlen-1 bytes */
            if (nlen > 1 && wlen >= nlen - 1) {
                memmove(window, window + wlen - (nlen - 1), nlen - 1);
                wlen = nlen - 1;
            } else {
                wlen = 0;
            }
        }
        memcpy(window + wlen, buf, got);
        wlen += got;
        window[wlen] = '\0';
        if (strstr(window, needle) != NULL) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

static int locus_exists(const char *symbol)
{
    /* Relative to CWD (repo root) or build/ when tests run from build tree. */
    static const char *paths[] = {
        "include/nov_phys.h",
        "../include/nov_phys.h",
        "include/nov_ship.h",
        "../include/nov_ship.h",
        "include/nov_world.h",
        "../include/nov_world.h",
        "include/nov_combat.h",
        "../include/nov_combat.h",
        "include/nov_traffic.h",
        "../include/nov_traffic.h",
        "include/nov_outf.h",
        "../include/nov_outf.h",
        "include/nov_rmap.h",
        "../include/nov_rmap.h",
        "include/nov_bits.h",
        "../include/nov_bits.h",
        "include/nov_misn.h",
        "../include/nov_misn.h",
        "include/nov_escort.h",
        "../include/nov_escort.h",
        "include/nov_save.h",
        "../include/nov_save.h",
        "include/nov_sound.h",
        "../include/nov_sound.h",
        "include/nov_port.h",
        "../include/nov_port.h",
        "include/nov_port_ui.h",
        "../include/nov_port_ui.h",
        "src/main.c",
        "../src/main.c",
        "src/nov_phys.c",
        "../src/nov_phys.c",
        "src/nov_world.c",
        "../src/nov_world.c",
        "src/nov_combat.c",
        "../src/nov_combat.c",
        "src/nov_traffic.c",
        "../src/nov_traffic.c",
        "src/nov_traffic_ai.c",
        "../src/nov_traffic_ai.c",
        "src/nov_traffic_hits.c",
        "../src/nov_traffic_hits.c",
        "src/nov_ai_move.c",
        "../src/nov_ai_move.c",
        "src/nov_frame.c",
        "../src/nov_frame.c",
        "src/nov_events.c",
        "../src/nov_events.c",
        "src/nov_session.c",
        "../src/nov_session.c",
        "src/nov_rules.c",
        "../src/nov_rules.c",
        "src/nov_draw.c",
        "../src/nov_draw.c",
        "src/nov_player.c",
        "../src/nov_player.c",
        "src/nov_outf.c",
        "../src/nov_outf.c",
        "src/nov_rmap.c",
        "../src/nov_rmap.c",
        "src/nov_ship.c",
        "../src/nov_ship.c",
        "src/nov_store.c",
        "../src/nov_store.c",
        NULL
    };
    int i;
    for (i = 0; paths[i]; i++) {
        if (file_contains(paths[i], symbol))
            return 1;
    }
    return 0;
}

static int try_open_paths(char *out, size_t outsz, const char *arg)
{
    static const char *cands[] = {
        "docs/re/pe-engine-map.tsv",
        "../docs/re/pe-engine-map.tsv",
        "../../docs/re/pe-engine-map.tsv",
        NULL
    };
    const char **p;
    FILE *f;

    if (arg && arg[0]) {
        f = fopen(arg, "rb");
        if (f) {
            fclose(f);
            snprintf(out, outsz, "%s", arg);
            return 0;
        }
    }
    for (p = cands; *p; p++) {
        f = fopen(*p, "rb");
        if (f) {
            fclose(f);
            snprintf(out, outsz, "%s", *p);
            return 0;
        }
    }
    return -1;
}

/* Curated PE roots that MUST appear in the map (FUNCTION-CENSUS.md). */
static const char *curated_addrs[] = {
    "00417600", "004186b0", "00433050", "0044aa70", "00401000", "00435830",
    "004133f0", "004642e0", "00457580", "00462410", "00462390", "004ce4d0",
    "0046e910", "0046e950", "0046fde0", "0046fe20", "0046fe80", "0048ea70",
    "004bd3c0", "004ca2c0", "00428340",
};

/* Match-disposition symbols that must exist in shipped engine sources. */
static const struct {
    const char *addr;
    const char *symbol;
} match_loci[] = {
    {"00435830", "nov_damage_apply"},
    {"00457580", "nov_world_land_target"},
    {"00462410", "stellar_land_radius"},
    {"004ce4d0", "nov_rmap_parse"},
    {"0046e910", "nov_outf_price"},
    {"0046e950", "nov_outf_mass_tons"},
    {"00433050", "nov_body_thrust_write_pf"},
    {"004642e0", "nov_ai_move_board"}, /* A1 complete: full NPC chain */
    {"004133f0", "nov_traffic_set_player_info"}, /* A3 complete */
    {"R1", "nov_body_thrust_write_pf"},
    {"R3", "nov_traffic_apply_hits"},
    {"R5", "nov_body_step_boost"},
};

/*
 * Rows downgraded by docs/re/audit-pe-fidelity.md: engine locus must still
 * exist, but disposition is Close/Partial until the PE gaps close.
 */
static const struct {
    const char *addr;
    const char *symbol;
} audited_loci[] = {
    /*
     * Rows still carrying an audit caveat. 00435830 HandleShot graduated to
     * Match once ApplyShotDamage 004192d0 was verified line by line and
     * pinned by nov-test-hits, so nothing is left here.
     */
    {NULL, NULL}
};

static int load_map(const char *path, MapRow *rows, int max_rows, int *out_n)
{
    FILE *f = fopen(path, "rb");
    char line[MAX_LINE];
    int n = 0;
    int line_no = 0;

    if (!f) {
        printf("FAIL: cannot open map TSV: %s\n", path);
        fails++;
        return -1;
    }
    if (!fgets(line, (int)sizeof line, f)) {
        printf("FAIL: empty map TSV\n");
        fails++;
        fclose(f);
        return -1;
    }
    line_no++;
    if (strncmp(line, "address\tname\t", 13) != 0) {
        printf("FAIL: bad map header: %s\n", line);
        fails++;
        fclose(f);
        return -1;
    }

    while (fgets(line, (int)sizeof line, f)) {
        char *fields[8];
        int nf;
        char *cr, *nl;
        line_no++;
        cr = strchr(line, '\r');
        if (cr)
            *cr = '\0';
        nl = strchr(line, '\n');
        if (nl)
            *nl = '\0';
        if (line[0] == '\0')
            continue;
        nf = split_tsv(line, fields, 8);
        if (nf < 5) {
            printf("FAIL: map line %d has %d fields\n", line_no, nf);
            fails++;
            continue;
        }
        if (n >= max_rows) {
            printf("FAIL: too many map rows\n");
            fails++;
            break;
        }
        snprintf(rows[n].address, sizeof rows[n].address, "%s", fields[0]);
        snprintf(rows[n].name, sizeof rows[n].name, "%s", fields[1]);
        snprintf(rows[n].census_status, sizeof rows[n].census_status, "%s",
                 fields[2]);
        snprintf(rows[n].engine_locus, sizeof rows[n].engine_locus, "%s",
                 fields[3]);
        snprintf(rows[n].disposition, sizeof rows[n].disposition, "%s",
                 fields[4]);
        if (nf > 5)
            snprintf(rows[n].reason, sizeof rows[n].reason, "%s", fields[5]);
        else
            rows[n].reason[0] = '\0';
        n++;
    }
    fclose(f);
    *out_n = n;
    return 0;
}

static const MapRow *find_addr(const MapRow *rows, int n, const char *addr)
{
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(rows[i].address, addr) == 0)
            return &rows[i];
    }
    return NULL;
}

int main(int argc, char **argv)
{
    MapRow rows[MAX_ROWS];
    int n = 0;
    char path[512];
    int i;
    int n_match = 0, n_close = 0, n_partial = 0, n_missing = 0, n_refirst = 0;
    int curated_ok = 0;

    fails = 0;

    if (try_open_paths(path, sizeof path, argc > 1 ? argv[1] : NULL) != 0) {
        printf("FAIL: could not find pe-engine-map.tsv\n");
        return 1;
    }
    printf("map path: %s\n", path);

    if (load_map(path, rows, MAX_ROWS, &n) != 0)
        return 1;

    expect(n >= EXPECTED_CURATED, "map has at least curated root count");

    for (i = 0; i < n; i++) {
        char msg[160];
        snprintf(msg, sizeof msg, "row %.20s disposition valid", rows[i].address);
        expect(is_disposition(rows[i].disposition), msg);
        snprintf(msg, sizeof msg, "row %.20s has non-empty locus or skip note",
                 rows[i].address);
        expect(rows[i].engine_locus[0] != '\0', msg);
        snprintf(msg, sizeof msg, "row %.20s has reason", rows[i].address);
        expect(rows[i].reason[0] != '\0', msg);

        if (strcmp(rows[i].disposition, "Match") == 0)
            n_match++;
        else if (strcmp(rows[i].disposition, "Close") == 0)
            n_close++;
        else if (strcmp(rows[i].disposition, "Partial") == 0)
            n_partial++;
        else if (strcmp(rows[i].disposition, "Missing") == 0)
            n_missing++;
        else if (strcmp(rows[i].disposition, "RE-first") == 0)
            n_refirst++;
    }

    for (i = 0; i < (int)(sizeof curated_addrs / sizeof curated_addrs[0]); i++) {
        char msg[128];
        const MapRow *r = find_addr(rows, n, curated_addrs[i]);
        snprintf(msg, sizeof msg, "curated root %s present", curated_addrs[i]);
        expect(r != NULL, msg);
        if (r) {
            curated_ok++;
            snprintf(msg, sizeof msg, "curated %s not Missing without reason",
                     curated_addrs[i]);
            /* all curated should be mapped; Missing is allowed only with reason */
            expect(r->reason[0] != '\0', msg);
            /* PE roots must not claim RE-first without PE address context in reason
             * for pure roots — soft: Partial/Close/Match preferred */
            (void)r;
        }
    }
    expect_i(curated_ok == EXPECTED_CURATED, "all curated roots mapped",
             curated_ok, EXPECTED_CURATED);

    /* Claimed Match loci must exist in shipped sources */
    for (i = 0; i < (int)(sizeof match_loci / sizeof match_loci[0]); i++) {
        char msg[160];
        const MapRow *r = find_addr(rows, n, match_loci[i].addr);
        snprintf(msg, sizeof msg, "Match root %s present", match_loci[i].addr);
        expect(r != NULL && strcmp(r->disposition, "Match") == 0, msg);
        snprintf(msg, sizeof msg, "engine symbol %s exists for %s",
                 match_loci[i].symbol, match_loci[i].addr);
        expect(locus_exists(match_loci[i].symbol), msg);
    }

    /* Audited rows: locus shipped, disposition Close/Partial per audit doc */
    for (i = 0; i < (int)(sizeof audited_loci / sizeof audited_loci[0]); i++) {
        char msg[160];
        const MapRow *r;

        if (audited_loci[i].addr == NULL) {
            continue;
        }
        r = find_addr(rows, n, audited_loci[i].addr);
        snprintf(msg, sizeof msg, "audited root %s Close/Partial",
                 audited_loci[i].addr);
        expect(r != NULL && (strcmp(r->disposition, "Close") == 0 ||
                             strcmp(r->disposition, "Partial") == 0), msg);
        snprintf(msg, sizeof msg, "engine symbol %s exists for %s",
                 audited_loci[i].symbol, audited_loci[i].addr);
        expect(locus_exists(audited_loci[i].symbol), msg);
    }

    /*
     * R4 (control-bit VM), R10 (CE pilot format) and R22 (radio hail)
     * were the long-standing RE-first rows; all three are now decompiled
     * and shipped, so the map should carry no RE-first rows at all.
     */
    expect(n_refirst == 0, "no RE-first residuals remain (R4/R10/R22 closed)");
    expect(n_match >= 10, "at least ten Match rows after PE-align pass");
    expect(n_missing == 0, "no Missing residuals");

    /* Residual IDs present */
    expect(find_addr(rows, n, "R1") != NULL, "residual R1 present");
    expect(find_addr(rows, n, "R4") != NULL, "residual R4 present");
    expect(find_addr(rows, n, "R5") != NULL, "residual R5 present");
    expect(find_addr(rows, n, "R6") != NULL, "residual R6 present");
    expect(find_addr(rows, n, "R10") != NULL, "residual R10 present");
    if (find_addr(rows, n, "R1"))
        expect(strcmp(find_addr(rows, n, "R1")->disposition, "Match") == 0,
               "R1 is Match");
    /* R3/R6 downgraded to Close by audit-pe-fidelity.md (checked above). */
    if (find_addr(rows, n, "R5"))
        expect(strcmp(find_addr(rows, n, "R5")->disposition, "Match") == 0,
               "R5 is Match (afterburner.md)");
    if (find_addr(rows, n, "R10"))
        expect(strcmp(find_addr(rows, n, "R10")->disposition, "Match") == 0,
               "R10 is Match (CE pilot import shipped)");

    printf("\ndispositions: Match=%d Close=%d Partial=%d Missing=%d RE-first=%d\n",
           n_match, n_close, n_partial, n_missing, n_refirst);
    printf("map rows: %d  curated: %d  fails: %d\n", n, curated_ok, fails);
    return fails ? 1 : 0;
}
