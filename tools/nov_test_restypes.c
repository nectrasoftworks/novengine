/*
 * Resource-type census.
 *
 * Two whole game systems — crön (timed story events) and flët (fleets) —
 * sat unimplemented for a long time because every audit keyed on PE
 * functions or on runtime tables, and an entirely unread *resource type*
 * shows up in neither. This test closes that hole: it walks every type
 * present in the scenario and fails when one appears that is not on the
 * list below, so a newly-unread type cannot pass silently.
 */
#include "nov_store.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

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

/* Types the engine parses and acts on. */
static const char *const IMPLEMENTED[] = {
    "desc", "misn", "syst", "pers", "spob", "ship", "shan", "rled", "rle8",
    "outf", "dude", "spin", "flet", "cron", "weap", "govt", "rank", "roid",
    "char", "nebu", "colr", "boom", "intf", "STR#", "snd ",
    "PICT", "DLOG", "DITL", "ebug", NULL
};

/*
 * Scenario types the Bible documents that nothing in the engine reads.
 * They are NOT implemented — they used to sit in IMPLEMENTED above,
 * which made this test pass while the systems were entirely absent.
 * Listing them separately keeps the test green without the list lying;
 * moving one into IMPLEMENTED is the signal that it got built.
 * See docs/re/MISSING-RUNTIME.md.
 */
static const char *const UNIMPLEMENTED[] = { "junk", "oops", NULL };

/*
 * Mac Toolbox UI chrome. The PE does read cicn and ppat (both reach the
 * resource fetch 004ce250 at 004bbb8a / 004bbd5a) for cursors and dialog
 * background patterns, and MENU/CNTL for the Mac menu bar and control
 * templates. None of them appear in the Bible's resource list — they are
 * the application's own furniture, not scenario data — and our engine
 * draws its own equivalents. Listed here so they stay a deliberate
 * omission rather than an unnoticed one.
 */
static const char *const UI_CHROME[] = {
    /*
     * csüm is the stored plug-in checksum (PE 004cd9db reads its first
     * u32 and nothing else depends on it), dsïg and Növä are the Mac
     * creator/owner resources — dsïg and Növä are not referenced anywhere
     * in the PE at all.
     */
    "csum", "dsig", "Nova",
    "cicn", "ppat", "MENU", "CNTL", "ALRT", "TEXT", "vers", "BNDL", "FREF",
    "ICN#", "icl4", "icl8", "ics#", "ics4", "ics8", "CURS", "crsr", "SIZE",
    "code", "dctb", "actb", "mctb", "cctb", "wctb", "finf", "styl", NULL
};

static int in_list(const char *const *list, const nov_type *t)
{
    char name[5];
    int i;
    nov_type want;

    name[0] = t->bytes[0];
    name[1] = t->bytes[1];
    name[2] = t->bytes[2];
    name[3] = t->bytes[3];
    name[4] = '\0';
    for (i = 0; list[i] != NULL; i++) {
        if (nov_type_parse(list[i], &want) == NOV_OK &&
            nov_type_eq(&want, t)) {
            return 1;
        }
        /* Plain ASCII types (STR#, PICT, snd ) compare byte-for-byte. */
        if (strlen(list[i]) == 4 && memcmp(list[i], name, 4) == 0) {
            return 1;
        }
        /* MacRoman singletons the rmap does not carry an alias for. */
        if (strcmp(list[i], "csum") == 0 &&
            memcmp(t->bytes, "\x63\x73\x9f\x6d", 4) == 0) {
            return 1;
        }
        if (strcmp(list[i], "dsig") == 0 &&
            memcmp(t->bytes, "\x64\x73\x95\x67", 4) == 0) {
            return 1;
        }
        if (strcmp(list[i], "Nova") == 0 &&
            memcmp(t->bytes, "\x4e\x9a\x76\x8a", 4) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    static nov_store st;
    nov_type seen[96];
    int counts[96];
    int ns = 0;
    size_t i;
    int j;
    int unknown = 0;

    if (access("EV Nova/Nova Files", R_OK) != 0) {
        printf("skip: no EV Nova data\n");
        return 0;
    }
    memset(&st, 0, sizeof(st));
    if (nov_store_load_game_dir(&st, "EV Nova") != NOV_OK) {
        printf("FAIL: cannot load game data\n");
        return 1;
    }

    for (i = 0; i < st.ref_count; i++) {
        for (j = 0; j < ns; j++) {
            if (nov_type_eq(&seen[j], &st.refs[i].type)) {
                break;
            }
        }
        if (j == ns) {
            if (ns >= 96) {
                continue;
            }
            seen[ns] = st.refs[i].type;
            counts[ns] = 0;
            ns++;
        }
        counts[j]++;
    }
    printf("scenario carries %d resource types\n", ns);

    for (j = 0; j < ns; j++) {
        char name[5];

        name[0] = seen[j].bytes[0];
        name[1] = seen[j].bytes[1];
        name[2] = seen[j].bytes[2];
        name[3] = seen[j].bytes[3];
        name[4] = '\0';
        if (in_list(IMPLEMENTED, &seen[j])) {
            continue;
        }
        if (in_list(UNIMPLEMENTED, &seen[j])) {
            printf("  (known-unimplemented, MISSING-RUNTIME.md) %s x%d\n",
                   name, counts[j]);
            continue;
        }
        if (in_list(UI_CHROME, &seen[j])) {
            printf("  (ui chrome, not scenario data) %s x%d\n", name,
                   counts[j]);
            continue;
        }
        printf("  UNCLASSIFIED %s x%d — neither implemented nor known "
               "chrome\n",
               name, counts[j]);
        unknown++;
    }

    expect(ns > 20, "the scenario carries a plausible spread of types");
    expect(unknown == 0,
           "every resource type is implemented or a known Mac UI resource");

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
