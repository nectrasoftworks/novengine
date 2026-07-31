/*
 * The engine's random source.
 *
 * Most of novcore takes an `int (*rnd)(int)` as an argument, which is the
 * right shape and is what the asteroid, flët and stellar tests use. The
 * simulation tick cannot: it makes a dozen draws across as many call sites,
 * several of them inside helpers that would need the source threaded
 * through for no other reason.
 *
 * So the tick draws from here instead. The default is rand(), so behaviour
 * is unchanged; a harness calls nov_rnd_set to pin the sequence and get a
 * reproducible tick.
 */
#ifndef NOV_RND_H
#define NOV_RND_H

#ifdef __cplusplus
extern "C" {
#endif

/* Uniform in [0, n). Returns 0 for n <= 0, so callers need no guard. */
int nov_rnd(int n);

/* Install a source, or NULL to go back to rand(). */
void nov_rnd_set(int (*fn)(int));

#ifdef __cplusplus
}
#endif

#endif /* NOV_RND_H */
