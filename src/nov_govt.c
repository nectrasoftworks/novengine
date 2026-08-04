#include "nov_govt.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * Parse a gövt resource. Field-by-field notes below record where the
 * Bible's prose and the PE loader disagree; the loader wins.
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad], gövt pass — match on every field
 * read here, including the +0x06/+0x08 ordering, the InhJam clamp to
 * 0..100, the SkillMult x 0.01 scaling and the "Interface below 128 is
 * unset" floor. Fields the PE loads that this does not carry yet are
 * simply absent rather than approximated.
 */
int nov_govt_parse(nov_govt *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    /* Need through NewsPic @+0x32. */
    if (size < 0x34u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }
    out->voice_type = nov_read_be16s(data + 0x00);
    out->flags = (nov_u16)nov_read_be16(data + 0x02);
    out->flags2 = (nov_u16)nov_read_be16(data + 0x04);
    /*
     * The Bible's prose lists CrimeTol before ScanFine, but the PE
     * loader (004bd3c0) maps disk +0x06 → runtime +0x54, which the
     * scanner (00401800) deducts as the fine, and disk +0x08 →
     * runtime +0x46, which the is-hostile tests (0040fd20) compare
     * the legal record against. CE data agrees: +0x06 is 0 across
     * every stock gövt (fine = warning only) while +0x08 spans the
     * 1..60 tolerances.
     */
    out->scan_fine = nov_read_be16s(data + 0x06);
    out->crime_tol = nov_read_be16s(data + 0x08);
    out->smug_penalty = nov_read_be16s(data + 0x0a);
    out->disab_penalty = nov_read_be16s(data + 0x0c);
    out->board_penalty = nov_read_be16s(data + 0x0e);
    out->kill_penalty = nov_read_be16s(data + 0x10);
    out->shoot_penalty = nov_read_be16s(data + 0x12);
    out->initial_rec = nov_read_be16s(data + 0x14);
    out->max_odds = nov_read_be16s(data + 0x16);
    /* PE loader: disk +0x32 → runtime +0x24, read by the scanner
     * (00401800) against the mission ScanMask. */
    if (size >= 0x34u) {
        out->scan_mask = (nov_u16)nov_read_be16(data + 0x32);
    }
    /*
     * The government colour is the 24-bit RGB at disk +0xa4 (Federation
     * = 2c2caf, a blue) — NOT +0x30, which is SkillMult/ScanMask, nor
     * +0x34, which is CommName. The map drew its borders in garbage
     * before. #51.
     */
    if (size >= 0xacu) {
        out->color = nov_read_be32(data + 0xa4) & 0x00ffffffu;
        out->ship_color = nov_read_be32(data + 0xa8) & 0x00ffffffu;
    }
    for (i = 0; i < 4; i++) {
        out->class_id[i] = nov_read_be16s(data + 0x18 + i * 2);
        out->ally[i] = nov_read_be16s(data + 0x20 + i * 2);
        out->enemy[i] = nov_read_be16s(data + 0x28 + i * 2);
    }
    /* InhJam1-4, clamped to 0..100 exactly as the PE loader does. */
    if (size >= 0x64u) {
        for (i = 0; i < 4; i++) {
            nov_i16 v = nov_read_be16s(data + 0x5c + i * 2);

            if (v < 0) {
                v = 0;
            }
            if (v > 100) {
                v = 100;
            }
            out->inh_jam[i] = v;
        }
    }
    /*
     * PE loader 004bd3c0: disk +0x30 → govt+0x64 float speed multiplier
     * (Bible SkillMult): < 1 → 1.0, else value × 0.01 (_DAT_00575e60).
     * GetMaxSpeed multiplies NPC top speed by it (audit A1).
     */
    out->skill_mult = nov_read_be16s(data + 0x30);
    /*
     * +0x34 runs to 0x36, past the 0x34 minimum this function accepts.
     * The color field at the same offset above is gated; this was not.
     */
    out->news_pic = -1;
    if (size >= 0xb0u) {
        out->news_pic = nov_read_be16s(data + 0xae);
    }
    /*
     * Bible Interface @ +0xac, the ïntf this government's ships give the
     * player. The PE floors anything under 128 to "unset" (004bd3c0:
     * `if (id < 0x80) id = -1`), so a scenario cannot point at a
     * non-resource id by accident.
     */
    out->interface_id = -1;
    if (size >= 0xaeu) {
        nov_i16 v = nov_read_be16s(data + 0xac);

        out->interface_id = v >= 128 ? v : (nov_i16)-1;
    }
    if (out->name[0] == '\0') {
        /* Bible: govt name string follows the fields at +0x34. */
        size_t j;
        for (j = 0; j + 0x34 < size && j + 1 < sizeof(out->name); j++) {
            char c = (char)data[0x34 + j];
            if (c == '\0') {
                break;
            }
            out->name[j] = c;
        }
        out->name[j] = '\0';
    }
    out->loaded = 1;
    return NOV_OK;
}

/*
 * PE: FUN_004ce250 — match for the fetch (find the gövt by id, borrow
 * its bytes); the parse that follows is the gövt pass of FUN_004bd3c0.
 */
int nov_govt_load(nov_govt *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("govt", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_govt_parse(out, id, ref->name, blob, (size_t)len);
}

/*
 * PE: FUN_0047d180 [Holovid] — match, its PICT choice: the owning
 * government's NewsPic when it is a real resource id, else 9000.
 */
nov_i16 nov_govt_news_pict(const nov_govt_table *t, nov_i16 govt)
{
    const nov_govt *g = nov_govt_get(t, govt);

    if (g != NULL && g->news_pic >= 128) {
        return g->news_pic;
    }
    return 9000;
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match, disk +0x30 (Bible
 * SkillMult) becomes govt+0x64 as value x 0.01, with anything below 1
 * meaning 1.0. GetMaxSpeed FUN_004642e0 multiplies NPC top speed by it.
 */
float nov_govt_speed_mult(const nov_govt *g)
{
    /* _DAT_00575e60 confirmed = 0.01 by read_bytes (#79). */
    if (g == NULL || g->skill_mult < 1) {
        return 1.0f;
    }
    return (float)g->skill_mult * 0.01f;
}

/* PE: none — table plumbing; the PE's govt array is a static global. */
void nov_govt_table_init(nov_govt_table *t)
{
    if (t != NULL) {
        memset(t, 0, sizeof(*t));
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — close, the PE loads every gövt
 * into its slot array during the one big resource pass; this sweeps the
 * id range on demand and tolerates gaps.
 */
int nov_govt_table_load(nov_govt_table *t, const nov_store *store)
{
    int id;
    if (t == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_govt_table_init(t);
    for (id = NOV_GOVT_FIRST_ID; id < NOV_GOVT_MAX; id++) {
        if (nov_govt_load(&t->g[id], store, (nov_i16)id) == NOV_OK) {
            t->count++;
        }
    }
    return t->count > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * PE: none — bounds-checked accessor. The PE indexes its govt array
 * directly, having already floored every id below 128 to "unset" at
 * load time.
 */
const nov_govt *nov_govt_get(const nov_govt_table *t, nov_i16 id)
{
    if (t == NULL || id < 0 || id >= NOV_GOVT_MAX) {
        return NULL;
    }
    return t->g[id].loaded ? &t->g[id] : NULL;
}

/*
 * Classmates: the same government, or two that name the same class in
 * the same slot.
 *
 * PE: FUN_0046bff0 — match. Note the slot-for-slot compare: the PE
 * walks one index across both class arrays rather than taking a
 * cross-product, so a government naming class 5 in slot 0 is not a
 * classmate of one naming it in slot 2.
 */
int nov_govt_classmate(const nov_govt_table *t, nov_i16 a, nov_i16 b)
{
    const nov_govt *ga;
    const nov_govt *gb;
    int i;

    if (a == b) {
        return 1;
    }
    if (a < 0 || b < 0) {
        return 0;
    }
    ga = nov_govt_get(t, a);
    gb = nov_govt_get(t, b);
    if (ga == NULL || gb == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (ga->class_id[i] >= 0 && ga->class_id[i] == gb->class_id[i]) {
            return 1;
        }
    }
    return 0;
}

/*
 * 1 if any of a's list values matches any class of b.
 *
 * PE: Bible gövt Classes / Allies / Enemies — match; the four ally and
 * enemy slots name *classes*, not governments, so the test is a
 * cross-product against the other side's four class ids.
 */
static int list_hits_class(const nov_i16 list[4], const nov_govt *b)
{
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        if (list[i] < 0) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (b->class_id[j] >= 0 && b->class_id[j] == list[i]) {
                return 1;
            }
        }
    }
    return 0;
}

/*
 * Either side keeping no legal record takes both governments out of the
 * relation graph. The PE tests runtime +0x20 & 0x0800 at the top of both
 * IsAlly and IsEnemy and returns false without looking at a single class,
 * so a bounty-hunter government is not an ally of the government whose
 * class it names, nor an enemy of the one that names its class.
 *
 * PE: FUN_0046bc90 / FUN_0046bdf0 — subset, the shared guard.
 */
static int relations_apply(const nov_govt *ga, const nov_govt *gb)
{
    return ((ga->flags & NOV_GOVT_NO_RECORD) == 0u &&
            (gb->flags & NOV_GOVT_NO_RECORD) == 0u);
}

/*
 * PE: FUN_0046bc90 [IsAlly] — match, including the symmetry: either side
 * naming the other's class makes them allies, and a government is always
 * allied with itself. Independent (id < 0) is neither ally nor enemy.
 * Identity is checked before the no-record guard, exactly as the PE does,
 * so a no-record government is still allied with itself.
 */
int nov_govt_allied(const nov_govt_table *t, nov_i16 a, nov_i16 b)
{
    const nov_govt *ga;
    const nov_govt *gb;
    if (a == b) {
        return 1; /* including independent with independent */
    }
    if (a < 0 || b < 0) {
        return 0;
    }
    ga = nov_govt_get(t, a);
    gb = nov_govt_get(t, b);
    if (ga == NULL || gb == NULL) {
        return 0;
    }
    if (!relations_apply(ga, gb)) {
        return 0;
    }
    return (list_hits_class(ga->ally, gb) || list_hits_class(gb->ally, ga)) ? 1
                                                                           : 0;
}

/*
 * PE: FUN_0046bdf0 [IsEnemy] — match: the Enemies lists both ways, then
 * Flags 0x0001.
 *
 * The control flow is worth stating exactly, because two of its three
 * exits are easy to get backwards. Identity returns false first. A pair
 * that is BOTH in range and neither no-record walks the two Enemies
 * lists and, failing those, falls into the xenophobia test — so the
 * no-record guard really does stop a xenophobic no-record government
 * declaring war on the galaxy. But a pair where either side is OUT OF
 * RANGE does not return false: it skips the lists and lands on the
 * xenophobia test anyway. Independent is id -1, so a xenophobe is an
 * enemy of the unaffiliated, and reading the guard as covering both
 * cases left independent traffic unmolested.
 */
int nov_govt_enemy(const nov_govt_table *t, nov_i16 a, nov_i16 b)
{
    const nov_govt *ga;
    const nov_govt *gb;
    if (a == b) {
        return 0;
    }
    ga = (a >= 0) ? nov_govt_get(t, a) : NULL;
    gb = (b >= 0) ? nov_govt_get(t, b) : NULL;
    if (ga != NULL && gb != NULL) {
        if (!relations_apply(ga, gb)) {
            return 0; /* no-record: the PE returns here, short of xenophobia */
        }
        if (list_hits_class(ga->enemy, gb) || list_hits_class(gb->enemy, ga)) {
            return 1;
        }
    }
    /* Xenophobes treat every non-ally as an enemy (Bible flag 0x0001). */
    if (nov_govt_allied(t, a, b)) {
        return 0;
    }
    if ((ga != NULL && (ga->flags & NOV_GOVT_XENOPHOBIC) != 0u) ||
        (gb != NULL && (gb->flags & NOV_GOVT_XENOPHOBIC) != 0u)) {
        return 1;
    }
    return 0;
}

/*
 * PE: the loader stores MaxOdds x 0.01 at govt+0x60 and FLOORS any
 * result below 0.01 to 0.01 (0x3c23d70a) — so an unset or negative
 * MaxOdds is 0.01, not "even odds". Three shipped govts (Spanner,
 * Hypergate, Cargo Drone Robots) sit at MaxOdds 0, and their ships flee
 * almost any fight in the original where our 1.0 default made them
 * stand to 2:1. #51.
 */
float nov_govt_max_odds_ratio(const nov_govt *g)
{
    float r;

    if (g == NULL) {
        return 0.01f;
    }
    r = (float)g->max_odds / 100.0f;
    return r < 0.01f ? 0.01f : r;
}

/*
 * PE: FUN_0040fd20 — subset (settled from the disassembly, #79). The
 * PE's real hostility test is not a pure per-govt predicate: it keys on
 * the SYSTEM's government (syst+8) and ITS CrimeTol (govt+0x46) against
 * the player's legal record for that system (DAT_00733bc8[syst]),
 * routed through IsAlly(FUN_0046bc90) / IsEnemy(FUN_0046bdf0) between
 * the system govt and the ship's govt (+0x98). Its arms:
 *   - IsAttackingMe first (FUN_0040f780) -> 0
 *   - a player-owned escort (+0x9a == 0) -> 1
 *   - an independent ship (+0x98 == -1) -> 0xff01 (no relation)
 *   - Flags 0x0020 & 1 attacks on sight; & 2 attacks once the record
 *     falls past -CrimeTol; govt+0x83 is a final xenophobe override
 *   - a mission-linked ship (+0xc8d2 != -1) takes its FOF from the
 *     mission's ShipBehav instead.
 * Return polarity: 1 hostile, 0 not, 0xff01 independent. Our function is
 * a per-govt approximation (NEVER -> ALWAYS -> XENO -> CrimeTol against
 * the passed record); a faithful port needs the system govt and the
 * per-system record threaded in, which the callers do not yet supply.
 */
int nov_govt_hostile_to_player(const nov_govt *g, int player_legal_record)
{
    if (g == NULL) {
        return 0;
    }
    if ((g->flags & NOV_GOVT_NEVER_ATTACK) != 0u) {
        return 0;
    }
    if ((g->flags & NOV_GOVT_ALWAYS_ATTACK) != 0u) {
        return 1;
    }
    if ((g->flags & NOV_GOVT_XENOPHOBIC) != 0u) {
        return 1;
    }
    /*
     * Bible CrimeTol: "maximum amount of evilness the player can accumulate
     * before warships of this govt start to beat on him" — record below
     * −CrimeTol is criminal enough to be attacked.
     */
    if (g->crime_tol >= 0 && player_legal_record < -(int)g->crime_tol) {
        return 1;
    }
    return 0;
}
