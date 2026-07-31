/*
 * Engine diagnostics.
 *
 * The engine narrates itself to stdout — every kill, dock, mission beat and
 * fleet arrival. That is genuinely useful when playing headless, and it is
 * how much of this engine has been verified. It is less useful inside a
 * test, where a tick's worth of narration buries the assertion that failed.
 *
 * nov_log is printf with a volume knob. Nothing is filtered by default, so
 * a normal run reads exactly as it did; a harness turns it down.
 */
#ifndef NOV_LOG_H
#define NOV_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NOV_LOG_QUIET = 0, /* say nothing */
    NOV_LOG_NORMAL = 1 /* the running commentary; the default */
};

/* Print at NOV_LOG_NORMAL. Same arguments as printf. */
void nov_log(const char *fmt, ...);

/* Current level, and the setter. Out-of-range values clamp. */
int nov_log_level(void);
void nov_log_set_level(int level);

#ifdef __cplusplus
}
#endif

#endif /* NOV_LOG_H */
