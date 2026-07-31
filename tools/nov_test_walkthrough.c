/*
 * Walkthrough conformance sweep: check every CE mïsn record against the
 * expectations distilled from Slagblah's EVN 1.0.3 walkthroughs
 * (walkthrough/data/conformance.tsv, built by gen_conformance.py).
 *
 * Known, understood divergences between the 1.0.3 walkthroughs and CE
 * data live in walkthrough/data/conformance-allow.tsv (resid, field,
 * reason) and are reported but do not fail the sweep.
 */
#include "nov_misn.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRINT 100000

static int misn_loaded[2048];
static nov_misn defs[2048];

static const nov_misn *load_def(const nov_store *store, int resid)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (resid < 128 || resid >= 2048 + 128) {
        return NULL;
    }
    if (misn_loaded[resid - 128] == 1) {
        return &defs[resid - 128];
    }
    if (misn_loaded[resid - 128] == -1) {
        return NULL;
    }
    (void)nov_type_parse("misn", &t);
    ref = nov_store_find(store, &t, (nov_i16)resid);
    blob = ref != NULL ? nov_store_data(store, ref, &len) : NULL;
    if (blob == NULL ||
        nov_misn_parse(&defs[resid - 128], (nov_i16)resid, ref->name, blob,
                       (size_t)len) != NOV_OK) {
        misn_loaded[resid - 128] = -1;
        return NULL;
    }
    misn_loaded[resid - 128] = 1;
    return &defs[resid - 128];
}

/* Strip every whitespace character; the TSV side is already stripped. */
static void squash(char *dst, size_t dst_sz, const char *src)
{
    size_t j = 0;

    while (*src != '\0' && j + 1 < dst_sz) {
        if (*src != ' ' && *src != '\t') {
            dst[j++] = *src;
        }
        src++;
    }
    dst[j] = '\0';
}

/* The Bible's "specific govt's stellar" code for govt g. */
static int govt_stel_code_ok(int value, int g)
{
    return value == 9999 + (g - 128) || value == 10000 + (g - 128);
}

typedef struct allow_row {
    int  resid;
    char field[32];
} allow_row;

static allow_row allows[512];
static int allow_count;

static int is_allowed(int resid, const char *field)
{
    int i;

    for (i = 0; i < allow_count; i++) {
        if (allows[i].resid == resid &&
            strcmp(allows[i].field, field) == 0) {
            return 1;
        }
    }
    return 0;
}

static void load_allows(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[512];

    if (fp == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL &&
           allow_count < (int)(sizeof(allows) / sizeof(allows[0]))) {
        allow_row *a = &allows[allow_count];

        if (line[0] == '#' ||
            sscanf(line, "%d\t%31s", &a->resid, a->field) != 2) {
            continue;
        }
        allow_count++;
    }
    fclose(fp);
}

int main(void)
{
    nov_store store;
    FILE *fp;
    char line[1024];
    int checked = 0;
    int mismatches = 0;
    int allowed = 0;
    int missing = 0;
    int printed = 0;

    nov_store_init(&store);
    if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
        fprintf(stderr, "skip: no EV Nova data\n");
        return 0;
    }
    fp = fopen("walkthrough/data/conformance.tsv", "r");
    if (fp == NULL) {
        fprintf(stderr, "skip: walkthrough/data/conformance.tsv missing\n");
        nov_store_free(&store);
        return 0;
    }
    load_allows("walkthrough/data/conformance-allow.tsv");

    while (fgets(line, sizeof(line), fp) != NULL) {
        int resid;
        char field[32];
        char expected[512];
        char node[128];
        const nov_misn *m;
        const char *actual_str = NULL;
        long actual = 0;
        int ok;

        /*
         * Split on tabs by hand: sscanf's %[^\t] cannot match an empty
         * expected field, and "this string must be blank" is a real
         * expectation the sweep has to be able to fail on.
         */
        {
            char *save = line;
            char *tok[4];
            int nt = 0;

            while (nt < 4 && save != NULL) {
                tok[nt++] = save;
                save = strchr(save, '\t');
                if (save != NULL) {
                    *save++ = '\0';
                }
            }
            if (line[0] == '#' || nt != 4 || tok[0][0] == '\0') {
                continue;
            }
            resid = atoi(tok[0]);
            snprintf(field, sizeof(field), "%s", tok[1]);
            snprintf(expected, sizeof(expected), "%s", tok[2]);
            snprintf(node, sizeof(node), "%s", tok[3]);
            node[strcspn(node, "\r\n")] = '\0';
        }
        m = load_def(&store, resid);
        if (m == NULL) {
            missing++;
            continue;
        }

        if (strcmp(field, "availbits") == 0) {
            actual_str = m->avail_bits;
        } else if (strcmp(field, "onaccept") == 0) {
            actual_str = m->on_accept;
        } else if (strcmp(field, "onrefuse") == 0) {
            actual_str = m->on_refuse;
        } else if (strcmp(field, "onsuccess") == 0) {
            actual_str = m->on_success;
        } else if (strcmp(field, "onfailure") == 0) {
            actual_str = m->on_failure;
        } else if (strcmp(field, "onabort") == 0) {
            actual_str = m->on_abort;
        } else if (strcmp(field, "onshipdone") == 0) {
            actual_str = m->on_ship_done;
        } else if (strcmp(field, "availrandom") == 0) {
            actual = m->avail_random;
        } else if (strcmp(field, "availrecord") == 0) {
            actual = m->avail_record;
        } else if (strcmp(field, "availrating") == 0) {
            /* "0" in the walkthrough means no requirement; CE encodes
             * that as -1. Fold both into 0. */
            actual = m->avail_rating <= 0 && strtol(expected, NULL, 10) == 0
                         ? 0
                         : m->avail_rating;
        } else if (strcmp(field, "pay") == 0) {
            actual = m->pay_val;
        } else if (strcmp(field, "compgovt") == 0) {
            actual = m->comp_govt;
        } else if (strcmp(field, "compreward") == 0) {
            actual = m->comp_reward;
        } else if (strcmp(field, "timelimit") == 0) {
            actual = m->time_limit;
        } else if (strcmp(field, "cargoqty") == 0) {
            actual = m->cargo_qty;
        } else if (strcmp(field, "cargotype") == 0) {
            actual = m->cargo_type;
        } else if (strcmp(field, "availloc") == 0) {
            actual = m->avail_loc;
        } else if (strcmp(field, "availstel") == 0) {
            actual = m->avail_stel;
        } else if (strcmp(field, "travelstel") == 0) {
            actual = m->travel_stel;
        } else if (strcmp(field, "returnstel") == 0) {
            actual = m->return_stel;
        } else if (strcmp(field, "availgovt") == 0 ||
                   strcmp(field, "travelgovt") == 0 ||
                   strcmp(field, "returngovt") == 0) {
            int g = atoi(expected);
            int v = field[0] == 'a' ? m->avail_stel
                  : field[0] == 't' ? m->travel_stel
                                    : m->return_stel;
            checked++;
            if (!govt_stel_code_ok(v, g)) {
                if (is_allowed(resid, field)) {
                    allowed++;
                } else {
                    mismatches++;
                    if (printed++ < MAX_PRINT) {
                        printf("MISMATCH misn %d %s: expected govt %d "
                               "stellar code, got %d  (%s)\n",
                               resid, field, g, v, node);
                    }
                }
            }
            continue;
        } else {
            continue; /* unknown field name: generator is newer */
        }

        checked++;
        if (actual_str != NULL) {
            char got[512];

            squash(got, sizeof(got), actual_str);
            ok = strcmp(got, expected) == 0;
            if (!ok && is_allowed(resid, field)) {
                allowed++;
            } else if (!ok) {
                mismatches++;
                if (printed++ < MAX_PRINT) {
                    printf("MISMATCH misn %d %s:\n  walkthrough [%s]\n"
                           "  CE data     [%s]  (%s)\n",
                           resid, field, expected, got, node);
                }
            }
        } else {
            ok = actual == strtol(expected, NULL, 10);
            if (!ok && is_allowed(resid, field)) {
                allowed++;
            } else if (!ok) {
                mismatches++;
                if (printed++ < MAX_PRINT) {
                    printf("MISMATCH misn %d %s: walkthrough %s, "
                           "CE data %ld  (%s)\n",
                           resid, field, expected, actual, node);
                }
            }
        }
    }
    fclose(fp);
    nov_store_free(&store);

    printf("walkthrough conformance: %d checked, %d mismatches, "
           "%d allowed (known 1.0.3 drift), %d missions missing from CE\n",
           checked, mismatches, allowed, missing);
    if (mismatches > 0) {
        printf("nov_test_walkthrough: FAIL\n");
        return 1;
    }
    printf("nov_test_walkthrough: ALL PASS\n");
    return 0;
}
