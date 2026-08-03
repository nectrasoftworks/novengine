#ifndef NOV_PD_H
#define NOV_PD_H

#include "nov_combat.h"
#include "nov_ship.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Point defence.
 *
 * PE FUN_0043a310 is one ship's whole point-defence pass, run each frame.
 * It picks the first mounted weapon of Guidance 9 (turret) or 10 (beam)
 * that is off cooldown and allowed to fire, works out its reach, and
 * looks for something to shoot: first at the incoming guided shots, and
 * only if none of those qualifies, at ships whose class carries shïp
 * Flags2 0x0008, "ship can be fired on by point defense systems".
 *
 * CE mounts exactly two of these, the Quad Light Blaster Turret (wëap
 * 133) and the Storm Chaingun (161), and both are Guidance 9.
 */

/*
 * How far a point-defence weapon reaches, in pixels.
 *
 * A turret gets its own range — speed times lifespan — multiplied by
 * 1.5 (the PE rounds the range to a whole pixel first, then scales by
 * the double at 0x00575340). A beam gets its BeamLength.
 *
 * PE: FUN_0043a310 — match.
 */
float nov_pd_range(const nov_weap *w);

/*
 * May point defence shoot this shot down?
 *
 * The PE wants a live shot whose weapon is Guidance 1 — only homing
 * weapons can be intercepted, which is what makes the Bible's wording of
 * Flags 0x0080 ("works only for homing weapons") literal rather than
 * advisory — that does not carry Flags 0x0080, and that is aimed at the
 * defender or at the ship the defender is escorting.
 *
 * PE: FUN_0043a310 — close: the PE's last test is that the missile's own
 * target index is the defender or its leader, and our shots do not carry
 * a target index. Any incoming missile of the opposing side qualifies
 * here, so a ship will help shoot down a missile meant for someone else
 * on the same side.
 */
int nov_pd_shot_targetable(const nov_shot *s, int defender_team);

/*
 * The mounted weapon this ship would use for point defence, or -1.
 *
 * The first one in slot order that is a PD guidance, has rounds, is off
 * cooldown, and is not refused by the cloak rule — Flags2 0x4000 lets a
 * weapon fire while cloaked and nothing else may.
 *
 * PE: FUN_0043a310 — subset, its weapon scan; the PE also runs the full
 * fire predicate FUN_00468990, which covers the KeyCarried and AI-only
 * flags we do not have.
 */
int nov_pd_pick_weapon(const nov_combat *c, int cloaked);

/*
 * Run one ship's point-defence pass. `pools` are the shot pools that can
 * hold something worth shooting at — every combatant's but the
 * defender's own. Returns 1 if a shot was engaged.
 *
 * PE: FUN_0043a310 — close. The selection, the reach, the blind-spot
 * refusal and the reload are the PE's. What happens to the missile is
 * modelled on the PD beam's rule from FUN_0042f270 — MassDamage plus
 * half the EnergyDamage off the shot's health, destroyed at or below
 * zero — because the PD turret's own projectile is spawned by the PE and
 * resolved somewhere this reading has not found. A shot with no
 * durability of its own dies to one hit, which is what CE's two point
 * defence weapons do to every missile in the game.
 */
int nov_pd_run(nov_combat *defender,
               const nov_ship_class *hull,
               int team,
               float x,
               float y,
               float heading_deg,
               int cloaked,
               nov_combat **pools,
               int pool_count);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PD_H */
