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
 * Flags2 0x0008, "ship can be fired on by point defense systems". That
 * second scan matters more than it sounds — 129 CE hulls set the bit,
 * the Shuttle among them — so a point defence turret spends most of a
 * fight shooting at ships.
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
 * PE: FUN_0043a310 — close, its selection, reach, blind-spot refusal and
 * hand-off to the shot spawner; the PE's weapon scan walks all 256
 * weapon TYPES in resource-id order (so a two-PD hull can pick a
 * different gun than our slot-order scan), and the whole pass is gated
 * on ship+0x50 < 0.0. Matches the .c annotation now.
 */
/*
 * A ship point defence might shoot at, as the caller sees it. `hostile`
 * is the caller's answer to the PE's FUN_0040f780 / FUN_004102b0 pair,
 * which ask whether the defender and this ship are actually enemies.
 */
typedef struct nov_pd_ship {
    const nov_ship_class *cls;
    float                 x;
    float                 y;
    int                   alive;
    int                   disabled;
    int                   hostile;
} nov_pd_ship;

/*
 * Is this ship something point defence may shoot at?
 *
 * Bible shïp Flags2 0x0008, and the PE's own conditions around it: alive,
 * not disabled, and an enemy. A disabled hulk is left alone.
 *
 * PE: FUN_0043a310 — subset, its second scan's per-ship tests; the PE
 * also excludes the ship the defender is escorting and runs FUN_00464a90.
 */
int nov_pd_ship_targetable(const nov_pd_ship *s);

/*
 * Run one ship's point-defence pass.
 *
 * Returns 1 when there is something to shoot at, with `*out_slot` and
 * `*out_bearing` saying which weapon to fire and where, and 0 otherwise.
 * A missile and a ship are handled the same way, because the PE handles
 * them the same way: it spawns a real round at whichever it picked and
 * charges the same reload either way. Routing the round back out means
 * the ordinary fire path deals with the shot, the ammunition and the
 * reload, which is where all of that already lives.
 *
 * `pools` are the shot pools that can hold something worth shooting at.
 * `ships` may be NULL, in which case only missiles are considered.
 */
/*
 * How close a point-defence round has to come to a missile to take it.
 *
 * The PE has no such number: a Guidance 9 shot is registered with the
 * collision callback at LAB_00438630 and the sprite layer decides when
 * the two overlap. Sprite collision is a placeholder here, so this
 * stands in for it.
 */
#define NOV_PD_HIT_RADIUS 8.0f

/*
 * Settle the point-defence rounds in flight against the missiles they
 * were fired at. Returns how many missiles were destroyed.
 *
 * This is LAB_00438630, the collision callback a Guidance 9 shot is
 * registered with by the spawner: it fires only against homing shots,
 * takes "100% of mass damage plus 50% of energy damage" off the target's
 * Durability — the Bible's own words under that field — and spends the
 * round. A shot whose Durability is still above zero flies on regardless
 * and is destroyed by the NEXT hit, so a Durability of one is two hits.
 *
 * PE: LAB_00438630 — close; the sprite overlap it is called on is a
 * fixed radius here.
 */
struct nov_traffic;
int nov_pd_resolve(nov_combat **pools, int pool_count,
                   struct nov_traffic *fx_traffic,
                   const nov_store *store);

int nov_pd_run(nov_combat *defender,
               const nov_ship_class *hull,
               int team,
               float x,
               float y,
               float heading_deg,
               int cloaked,
               nov_combat **pools,
               int pool_count,
               const nov_pd_ship *ships,
               int ship_count,
               int *out_slot,
               float *out_bearing);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PD_H */
