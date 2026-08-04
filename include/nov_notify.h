#ifndef NOV_NOTIFY_H
#define NOV_NOTIFY_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The player-facing message channel. Core rules have things to say that
 * belong on screen — a mission completed, a goal met, cargo confiscated
 * — and they cannot reach the app layer's message queue directly. The
 * app installs its queue here at start-up; with nothing installed the
 * calls go nowhere, which is what the test binaries want.
 *
 * Distinct from nov_log, which is the debuglog.txt seam and is not for
 * the player.
 *
 * PE: none — the PE's rules and its message list live in one binary.
 */
typedef void (*nov_notify_fn)(const char *text);

void nov_notify_set(nov_notify_fn fn);

/* printf-style; the composed line goes to the installed sink. */
void nov_notify(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* NOV_NOTIFY_H */
