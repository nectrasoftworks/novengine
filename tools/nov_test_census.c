/*
 * Validates docs/re/functions-census.tsv — the shipped PE function census.
 * Drives the real on-disk TSV (not a reimplementation of Ghidra).
 *
 * Usage (from build tree or repo root):
 *   nov-test-census [path/to/functions-census.tsv]
 * Default path: docs/re/functions-census.tsv relative to CWD or repo-ish parents.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 2048
#define MAX_ROWS 8192
#define EXPECTED_TOTAL 3281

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
    char address[16];
    char name[96];
    char status[32];
} CensusRow;

static int is_hex8(const char *s)
{
    size_t i;
    if (!s || strlen(s) != 8)
        return 0;
    for (i = 0; i < 8; i++) {
        if (!isxdigit((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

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

static int load_census(const char *path, CensusRow *rows, int max_rows, int *out_n)
{
    FILE *f = fopen(path, "rb");
    char line[MAX_LINE];
    int n = 0;
    int line_no = 0;

    if (!f) {
        printf("FAIL: cannot open census TSV: %s\n", path);
        fails++;
        return -1;
    }

    if (!fgets(line, (int)sizeof line, f)) {
        printf("FAIL: empty census TSV\n");
        fails++;
        fclose(f);
        return -1;
    }
    line_no++;
    /* strip CR */
    {
        char *cr = strchr(line, '\r');
        if (cr)
            *cr = '\0';
        char *nl = strchr(line, '\n');
        if (nl)
            *nl = '\0';
    }
    if (strncmp(line, "address\tname\tstatus", 18) != 0) {
        printf("FAIL: bad header: %s\n", line);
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
        if (nf < 3) {
            printf("FAIL: line %d has %d fields\n", line_no, nf);
            fails++;
            continue;
        }
        if (n >= max_rows) {
            printf("FAIL: too many rows (>%d)\n", max_rows);
            fails++;
            break;
        }
        strncpy(rows[n].address, fields[0], sizeof rows[n].address - 1);
        rows[n].address[sizeof rows[n].address - 1] = '\0';
        strncpy(rows[n].name, fields[1], sizeof rows[n].name - 1);
        rows[n].name[sizeof rows[n].name - 1] = '\0';
        strncpy(rows[n].status, fields[2], sizeof rows[n].status - 1);
        rows[n].status[sizeof rows[n].status - 1] = '\0';
        n++;
    }
    fclose(f);
    *out_n = n;
    return 0;
}

static const CensusRow *find_addr(const CensusRow *rows, int n, const char *addr)
{
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(rows[i].address, addr) == 0)
            return &rows[i];
    }
    return NULL;
}

static int try_open_paths(char *out, size_t outsz, const char *arg)
{
    static const char *cands[] = {
        "docs/re/functions-census.tsv",
        "../docs/re/functions-census.tsv",
        "../../docs/re/functions-census.tsv",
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

int main(int argc, char **argv)
{
    CensusRow rows[MAX_ROWS];
    int n = 0;
    char path[512];
    int i;
    const CensusRow *r;
    int undoc = 0, raw = 0, doc = 0, sketch = 0, skip_thunk = 0, skip_rt = 0, other = 0;

    static const struct {
        const char *addr;
        const char *name;
    } roots[] = {
        {"00417600", "GameLoop"},
        {"004186b0", "FrameSimUpdate"},
        {"00433050", "HandleShip"},
        {"0044aa70", "UpdatePlayer"},
        {"00457580", "TryLandOrDock"},
        {"004ce4d0", "LoadResourceMap"},
    };

    fails = 0;

    if (try_open_paths(path, sizeof path, argc > 1 ? argv[1] : NULL) != 0) {
        printf("FAIL: could not find functions-census.tsv (pass path as argv[1])\n");
        return 1;
    }
    printf("census path: %s\n", path);

    if (load_census(path, rows, MAX_ROWS, &n) != 0)
        return 1;

    expect_i(n == EXPECTED_TOTAL, "row count equals expected Ghidra total", n, EXPECTED_TOTAL);

    /* Unique addresses + hex form */
    {
        int dup = 0;
        for (i = 0; i < n; i++) {
            int j;
            if (!is_hex8(rows[i].address)) {
                printf("FAIL: bad address at row %d: %s\n", i, rows[i].address);
                fails++;
            }
            if (rows[i].name[0] == '\0') {
                printf("FAIL: empty name at %s\n", rows[i].address);
                fails++;
            }
            if (rows[i].status[0] == '\0') {
                printf("FAIL: empty status at %s\n", rows[i].address);
                fails++;
            }
            for (j = i + 1; j < n && j < i + 50; j++) {
                /* full O(n^2) is heavy; sample nearby + full map via sort check */
                (void)j;
            }
            if (i > 0 && strcmp(rows[i].address, rows[i - 1].address) == 0)
                dup++;
            if (i > 0 && strcmp(rows[i].address, rows[i - 1].address) < 0) {
                printf("FAIL: address order not sorted at %s before %s\n",
                       rows[i - 1].address, rows[i].address);
                fails++;
            }
        }
        expect(dup == 0, "no adjacent duplicate addresses (sorted unique)");
    }

    for (i = 0; i < n; i++) {
        const char *s = rows[i].status;
        if (strcmp(s, "undoc") == 0)
            undoc++;
        else if (strcmp(s, "raw") == 0)
            raw++;
        else if (strcmp(s, "doc") == 0)
            doc++;
        else if (strcmp(s, "sketch") == 0)
            sketch++;
        else if (strcmp(s, "skip:thunk") == 0)
            skip_thunk++;
        else if (strcmp(s, "skip:runtime") == 0)
            skip_rt++;
        else if (strcmp(s, "impl") == 0 || strcmp(s, "blocked") == 0)
            other++;
        else {
            printf("FAIL: unknown status '%s' at %s\n", s, rows[i].address);
            fails++;
        }
    }
    expect(undoc + raw + doc + sketch + skip_thunk + skip_rt + other == n,
           "status partition sums to total");
    expect(doc >= 6, "at least six doc-status roots");
    /* Terminal documentation pass: no intermediate statuses remain. */
    expect_i(undoc == 0, "undoc cleared (terminal doc pass)", undoc, 0);
    expect_i(raw == 0, "raw cleared (terminal doc pass)", raw, 0);
    expect_i(sketch == 0, "sketch cleared (terminal doc pass)", sketch, 0);
    expect(doc + skip_thunk + skip_rt == n, "only doc|skip:thunk|skip:runtime remain");
    expect(skip_thunk >= 50, "thunk skips present");
    expect(skip_rt >= 4, "runtime skips present");

    for (i = 0; i < (int)(sizeof roots / sizeof roots[0]); i++) {
        char msg[128];
        r = find_addr(rows, n, roots[i].addr);
        snprintf(msg, sizeof msg, "root %s present", roots[i].addr);
        expect(r != NULL, msg);
        if (r) {
            snprintf(msg, sizeof msg, "root %s name is %s", roots[i].addr, roots[i].name);
            expect(strcmp(r->name, roots[i].name) == 0, msg);
            snprintf(msg, sizeof msg, "root %s status is doc", roots[i].addr);
            expect(r->status[0] && strcmp(r->status, "doc") == 0, msg);
        }
    }

    printf("\nstatus: undoc=%d raw=%d doc=%d sketch=%d skip:thunk=%d skip:runtime=%d other=%d\n",
           undoc, raw, doc, sketch, skip_thunk, skip_rt, other);
    printf("total rows: %d  fails: %d\n", n, fails);
    return fails ? 1 : 0;
}
