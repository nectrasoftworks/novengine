#ifndef NOV_VALIDATE_H
#define NOV_VALIDATE_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Scenario data validation — clean-room port of the warning pass the PE
 * resource loader (FUN_004bd3c0) runs as it builds its tables. The wording
 * of each diagnostic is taken from that function's own strings, because
 * plug-in authors read these to find their mistakes.
 *
 * Every check is advisory: nothing here rejects a scenario.
 */

typedef void (*nov_validate_sink)(void *ctx, const char *line);

/*
 * Run every check, reporting through `sink` (or stdout when NULL).
 * Returns the number of warnings emitted.
 */
int nov_validate_run(const nov_store *store,
                     nov_validate_sink sink,
                     void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* NOV_VALIDATE_H */
