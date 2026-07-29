#ifndef NOV_PATH_H
#define NOV_PATH_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Join dir + name into out (out_sz). Returns NOV_OK. */
int nov_path_join(char *out, size_t out_sz, const char *dir, const char *name);

/*
 * Call fn(path, user) for each regular file in dir whose name ends with
 * suffix (e.g. ".rez"), sorted by name. Returns NOV_OK or error from fn/IO.
 */
typedef int (*nov_path_walk_fn)(const char *path, void *user);

int nov_path_foreach_suffix(const char *dir,
                            const char *suffix,
                            nov_path_walk_fn fn,
                            void *user);

/* 1 if path is a directory. */
int nov_path_is_dir(const char *path);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PATH_H */
