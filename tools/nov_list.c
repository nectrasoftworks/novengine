#include "nov_path.h"
#include "nov_rez.h"
#include "nov_rmap.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *argv0)
{
    fprintf(stderr,
            "Usage: %s <file.rez|game-dir> [--type TYPE] [--limit N]\n"
            "\n"
            "List resources from a WinNova BRGR .rez archive or a full\n"
            "EV Nova install directory (Nova Files + Plug-ins).\n"
            "\n"
            "  --type TYPE   Filter by Mac type (ship, misn, shan, rled, ...)\n"
            "  --limit N     Print at most N entries (default: all)\n",
            argv0);
}

static int cmp_ref(const void *a, const void *b)
{
    const nov_res_ref *ra = (const nov_res_ref *)a;
    const nov_res_ref *rb = (const nov_res_ref *)b;
    int c = memcmp(ra->type.bytes, rb->type.bytes, 4);
    if (c != 0) {
        return c;
    }
    if (ra->id < rb->id) {
        return -1;
    }
    if (ra->id > rb->id) {
        return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    const char *target = NULL;
    const char *type_filter = NULL;
    size_t limit = 0;
    int i;
    nov_store store;
    nov_type filter_type;
    int have_filter = 0;
    size_t printed = 0;
    size_t t;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--type") == 0 && i + 1 < argc) {
            type_filter = argv[++i];
        } else if (strcmp(argv[i], "--limit") == 0 && i + 1 < argc) {
            limit = (size_t)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "-h") == 0 ||
                   strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        } else if (target == NULL) {
            target = argv[i];
        } else {
            fprintf(stderr, "Unexpected argument: %s\n", argv[i]);
            return 1;
        }
    }

    if (target == NULL) {
        print_usage(argv[0]);
        return 1;
    }

    if (type_filter != NULL) {
        if (nov_type_parse(type_filter, &filter_type) != NOV_OK) {
            fprintf(stderr, "Unrecognized type '%s'\n", type_filter);
            return 1;
        }
        have_filter = 1;
    }

    nov_store_init(&store);

    if (nov_path_is_dir(target)) {
        if (nov_store_load_game_dir(&store, target) != NOV_OK) {
            fprintf(stderr, "Failed to load game directory: %s\n", target);
            nov_store_free(&store);
            return 1;
        }
    } else {
        if (nov_store_add_rez(&store, target) != NOV_OK) {
            /* Fallback: raw rez without requiring store path */
            nov_rez rez;
            if (nov_rez_open(&rez, target) != NOV_OK) {
                fprintf(stderr, "Failed to open: %s\n", target);
                nov_store_free(&store);
                return 1;
            }
            printf("BRGR %s — %zu raw entries", target, rez.entry_count);
            if (rez.map_index != (size_t)-1) {
                printf(" (resource.map @ index %u)\n",
                       (unsigned)rez.entries[rez.map_index].index);
            } else {
                printf(" (no resource.map)\n");
            }
            for (t = 0; t < rez.entry_count; t++) {
                printf("  #%-5u  off=%8u  len=%8u  %s\n",
                       (unsigned)rez.entries[t].index,
                       (unsigned)rez.entries[t].offset,
                       (unsigned)rez.entries[t].length,
                       rez.entries[t].name ? rez.entries[t].name : "");
            }
            nov_rez_close(&rez);
            nov_store_free(&store);
            return 0;
        }
    }

    /* Sort copy of refs for stable output */
    {
        nov_res_ref *sorted;
        size_t n = store.ref_count;

        sorted = (nov_res_ref *)malloc(n * sizeof(*sorted));
        if (sorted == NULL) {
            fprintf(stderr, "Out of memory\n");
            nov_store_free(&store);
            return 1;
        }
        memcpy(sorted, store.refs, n * sizeof(*sorted));
        qsort(sorted, n, sizeof(*sorted), cmp_ref);

        printf("Loaded %zu resources from %zu file(s)\n",
               store.ref_count, store.file_count);

        if (have_filter) {
            char tf[32];
            nov_type_format(&filter_type, tf, sizeof(tf));
            printf("Filter type: %s  count=%zu\n",
                   tf, nov_store_count_type(&store, &filter_type));
        }

        printf("%-8s  %6s  %8s  %s\n", "TYPE", "ID", "BYTES", "NAME");
        for (t = 0; t < n; t++) {
            char tf[32];
            if (have_filter && !nov_type_eq(&sorted[t].type, &filter_type)) {
                continue;
            }
            nov_type_format(&sorted[t].type, tf, sizeof(tf));
            printf("%-8s  %6d  %8u  %s\n",
                   tf,
                   (int)sorted[t].id,
                   (unsigned)sorted[t].length,
                   sorted[t].name);
            printed++;
            if (limit != 0 && printed >= limit) {
                break;
            }
        }

        free(sorted);
    }

    printf("(%zu listed)\n", printed);
    nov_store_free(&store);
    return 0;
}
