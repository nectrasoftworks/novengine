#include "nov_path.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

/*
 * Join a directory and a leaf with the platform separator, refusing to
 * truncate.
 *
 * PE: none — the PE builds its paths inline with the Mac ':' separator
 * (FUN_0046f500 appends DAT_0056c89c to the folder name); this is host
 * plumbing.
 */
int nov_path_join(char *out, size_t out_sz, const char *dir, const char *name)
{
    int n;
    size_t dlen;

    if (out == NULL || out_sz == 0 || dir == NULL || name == NULL) {
        return NOV_ERR_ARG;
    }
    dlen = strlen(dir);
    if (dlen > 0 &&
        (dir[dlen - 1u] == '/' || dir[dlen - 1u] == '\\')) {
        n = snprintf(out, out_sz, "%s%s", dir, name);
    } else {
#if defined(_WIN32)
        n = snprintf(out, out_sz, "%s\\%s", dir, name);
#else
        n = snprintf(out, out_sz, "%s/%s", dir, name);
#endif
    }
    if (n < 0 || (size_t)n >= out_sz) {
        return NOV_ERR_ARG;
    }
    return NOV_OK;
}

/*
 * PE: none — host plumbing. The PE tests a folder with the BurgerLib
 * helper FUN_004f1d30 before walking it (FUN_004bd160).
 */
int nov_path_is_dir(const char *path)
{
#if defined(_WIN32)
    DWORD a;
    if (path == NULL) {
        return 0;
    }
    a = GetFileAttributesA(path);
    return (a != INVALID_FILE_ATTRIBUTES &&
            (a & FILE_ATTRIBUTE_DIRECTORY) != 0) ? 1 : 0;
#else
    struct stat st;
    if (path == NULL) {
        return 0;
    }
    if (stat(path, &st) != 0) {
        return 0;
    }
    return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

/*
 * Case-insensitive suffix test, so ".REZ" loads like ".rez".
 *
 * PE: none — the PE passes the extension to its directory iterator
 * (FUN_004f1d70) and lets that do the matching.
 */
static int ends_with_ci(const char *name, const char *suffix)
{
    size_t nl;
    size_t sl;
    size_t i;

    if (name == NULL || suffix == NULL) {
        return 0;
    }
    nl = strlen(name);
    sl = strlen(suffix);
    if (sl > nl) {
        return 0;
    }
    for (i = 0; i < sl; i++) {
        char a = name[nl - sl + i];
        char b = suffix[i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a - 'A' + 'a');
        }
        if (b >= 'A' && b <= 'Z') {
            b = (char)(b - 'A' + 'a');
        }
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

/*
 * PE: none — sort predicate for the plug-in ordering below, which the PE
 * does not do.
 */
static int cmp_strptr(const void *a, const void *b)
{
    const char *const *sa = (const char *const *)a;
    const char *const *sb = (const char *const *)b;
    return strcmp(*sa, *sb);
}

/*
 * Walk one folder, calling fn for every regular file with the given
 * suffix, in name order. Names are collected first so the order does not
 * depend on the filesystem.
 *
 * PE: FUN_0046f500 — close, the PE walks the same way and hands each hit
 * straight to LoadResourceMap, but takes whatever order the directory
 * iterator yields; sorting here makes plug-in precedence reproducible.
 */
int nov_path_foreach_suffix(const char *dir,
                            const char *suffix,
                            nov_path_walk_fn fn,
                            void *user)
{
    char **names = NULL;
    size_t count = 0;
    size_t cap = 0;
    size_t i;
    int rc = NOV_OK;

    if (dir == NULL || suffix == NULL || fn == NULL) {
        return NOV_ERR_ARG;
    }

#if defined(_WIN32)
    {
        char pattern[1024];
        WIN32_FIND_DATAA fd;
        HANDLE h;

        if (nov_path_join(pattern, sizeof(pattern), dir, "*") != NOV_OK) {
            return NOV_ERR_ARG;
        }
        h = FindFirstFileA(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE) {
            return NOV_ERR_IO;
        }
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
                continue;
            }
            if (!ends_with_ci(fd.cFileName, suffix)) {
                continue;
            }
            if (count + 1u > cap) {
                size_t nc = cap ? cap * 2u : 16u;
                char **nn = (char **)realloc(names, nc * sizeof(char *));
                if (nn == NULL) {
                    rc = NOV_ERR_NOMEM;
                    break;
                }
                names = nn;
                cap = nc;
            }
            names[count] = (char *)malloc(strlen(fd.cFileName) + 1u);
            if (names[count] == NULL) {
                rc = NOV_ERR_NOMEM;
                break;
            }
            memcpy(names[count], fd.cFileName, strlen(fd.cFileName) + 1u);
            count++;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
#else
    {
        DIR *d = opendir(dir);
        struct dirent *ent;

        if (d == NULL) {
            return NOV_ERR_IO;
        }
        while ((ent = readdir(d)) != NULL) {
            char full[1024];
            struct stat st;

            if (ent->d_name[0] == '.') {
                continue;
            }
            if (!ends_with_ci(ent->d_name, suffix)) {
                continue;
            }
            if (nov_path_join(full, sizeof(full), dir, ent->d_name) != NOV_OK) {
                continue;
            }
            if (stat(full, &st) != 0 || !S_ISREG(st.st_mode)) {
                continue;
            }
            if (count + 1u > cap) {
                size_t nc = cap ? cap * 2u : 16u;
                char **nn = (char **)realloc(names, nc * sizeof(char *));
                if (nn == NULL) {
                    rc = NOV_ERR_NOMEM;
                    break;
                }
                names = nn;
                cap = nc;
            }
            names[count] = (char *)malloc(strlen(ent->d_name) + 1u);
            if (names[count] == NULL) {
                rc = NOV_ERR_NOMEM;
                break;
            }
            memcpy(names[count], ent->d_name, strlen(ent->d_name) + 1u);
            count++;
        }
        closedir(d);
    }
#endif

    if (rc != NOV_OK) {
        for (i = 0; i < count; i++) {
            free(names[i]);
        }
        free(names);
        return rc;
    }

    if (count > 1u) {
        qsort(names, count, sizeof(char *), cmp_strptr);
    }

    for (i = 0; i < count; i++) {
        char full[1024];
        if (nov_path_join(full, sizeof(full), dir, names[i]) != NOV_OK) {
            rc = NOV_ERR_ARG;
            break;
        }
        rc = fn(full, user);
        if (rc != NOV_OK) {
            break;
        }
    }

    for (i = 0; i < count; i++) {
        free(names[i]);
    }
    free(names);
    return rc;
}
