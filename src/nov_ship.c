#include "nov_ship.h"

#include "nov_bits.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * shïp binary prefix (EVNEW CShipResource::Load), big-endian:
 *  0  cargo … 16 shield_rech
 * 18  WeapType[4], WeapCount[4], AmmoLoad[4]  (first four stock mounts)
 * 42  MaxGun, MaxTur, TechLevel
 * 48  Cost (i32)
 */

/*
 * Parse a shïp resource. Offsets are the disk layout; the comments
 * against each block name the PE runtime field it lands in.
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad], shïp pass — subset. Every field
 * read here matches the PE loader, including the ArmorRech and FuelRegen
 * offsets, the SkillVar clamp to [1, 50], the BuyRandom/HireRandom clamp
 * to 0..100, the Deionize default of 100 and the three InherentGovt
 * ranges. The PE loads a good deal more of the 1860-byte blob than this
 * carries — weapon exit points, the shän linkage, the escape-pod and
 * upgrade chains — and those are absent, not approximated.
 */
int nov_ship_parse(nov_ship_class *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 18u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->cargo = nov_read_be16s(data + 0);
    out->shields = nov_read_be16s(data + 2);
    out->accel = nov_read_be16s(data + 4);
    out->speed = nov_read_be16s(data + 6);
    out->turn = nov_read_be16s(data + 8);
    out->fuel = nov_read_be16s(data + 10);
    out->free_mass = nov_read_be16s(data + 12);
    out->armor = nov_read_be16s(data + 14);
    out->shield_rech = nov_read_be16s(data + 16);
    /*
     * PE loader (004bd3c0): mem +0x54 ← disk +0x36 ArmorRech and
     * mem +0x34 ← disk +0x5e FuelRegen (frames per unit; regen rate =
     * 1/FuelRegen units per 30 Hz frame — GetFuelRegen 00463b30).
     */
    out->armor_rech = 0;
    out->fuel_regen = 0;
    if (size >= 0x38u) {
        out->armor_rech = nov_read_be16s(data + 0x36);
        if (out->armor_rech < 0) {
            out->armor_rech = 0;
        }
    }
    if (size >= 0x60u) {
        out->fuel_regen = nov_read_be16s(data + 0x5e);
        if (out->fuel_regen < 0) {
            out->fuel_regen = 0;
        }
    }
    /* PE loader: flags2 mem +0x9ea ← disk +0x62. */
    out->flags2 = 0;
    if (size >= 0x64u) {
        out->flags2 = (nov_u16)nov_read_be16(data + 0x62);
    }
    /*
     * PE loader: a negative disk Cargo marks a fixed hold — stored
     * positive with type byte +0xa40 cleared (004c19f9/004c4300). The
     * struct keeps the signed value (callers take the magnitude); the
     * flag carries the expandability.
     */
    out->cargo_expandable = out->cargo >= 0;
    /* PE loader: shipyard DispWeight mem +0xa0e ← disk +0x3c. */
    if (size >= 0x3eu) {
        out->disp_weight = nov_read_be16s(data + 0x3c);
    }
    /*
     * PE loader (004c15dd): UpgradeTo ← disk +0x728, rebased below 128
     * to -1; EscUpgrdCost ← +0x72a; EscSellValue ← +0x72e.
     */
    out->upgrade_to = -1;
    if (size >= 0x732u) {
        nov_i16 up = nov_read_be16s(data + 0x728);

        out->upgrade_to = up >= 128 ? up : (nov_i16)-1;
        out->upgrade_cost = (nov_i32)nov_read_be32(data + 0x72a);
        out->sell_value = (nov_i32)nov_read_be32(data + 0x72e);
    }
    /* PE loader: the +0x9ec flag word ← disk +0x726. */
    if (size >= 0x728u) {
        out->shop_flags = nov_read_be16(data + 0x726);
    }
    /* PE loader: Contribute mem +0xa30/+0xa34 ← disk +0x64/+0x68. */
    if (size >= 0x6cu) {
        out->contribute[0] = nov_read_be32(data + 0x64);
        out->contribute[1] = nov_read_be32(data + 0x68);
    }
    /* PE loader: Require mem +0xa38/+0xa3c ← disk +0x380/+0x384. */
    if (size >= 0x388u) {
        out->require[0] = nov_read_be32(data + 0x380);
        out->require[1] = nov_read_be32(data + 0x384);
    }
    /* Default outfits: ids 1–4 @+0x4e, counts @+0x56; 5–8 @+0x370/+0x378. */
    {
        int i;
        for (i = 0; i < 8; i++) {
            out->default_outf_id[i] = -1;
            out->default_outf_count[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            if (size >= (size_t)(0x4e + i * 2 + 2)) {
                out->default_outf_id[i] = nov_read_be16s(data + 0x4e + i * 2);
            }
            if (size >= (size_t)(0x56 + i * 2 + 2)) {
                out->default_outf_count[i] =
                    nov_read_be16s(data + 0x56 + i * 2);
            }
            if (size >= (size_t)(0x370 + i * 2 + 2)) {
                out->default_outf_id[4 + i] =
                    nov_read_be16s(data + 0x370 + i * 2);
            }
            if (size >= (size_t)(0x378 + i * 2 + 2)) {
                out->default_outf_count[4 + i] =
                    nov_read_be16s(data + 0x378 + i * 2);
            }
        }
    }

    /*
     * Stock weapons. There are EIGHT slots, not four. The first four sit
     * immediately after shield_rech — WeapType[4], WeapCount[4],
     * AmmoLoad[4], 24 bytes of BE shorts — and the second four live far
     * down the record at +0x6ce / +0x6d6 / +0x6de. The loader reads both
     * halves in one i = 0..3 loop (004c1a83 and 004c1abc) into a single
     * eight-entry array, and the Bible says "WeapType (x8)".
     *
     * Fifty-two of the 288 shipped classes populate the second half, and
     * every one of them has all four of the first slots already full —
     * the Pirate Carrier's second half is four more weapon types, the
     * Fed Carrier's is three plus ammunition. Reading only the first
     * four launched every carrier in the game, and the Federation
     * Destroyer, with part of its armament missing.
     */
    out->weapon_count = 0;
    if (size >= 42u) {
        int i;
        for (i = 0; i < 4; i++) {
            nov_ship_weapon_slot *slot = &out->weapons[i];
            slot->weap_id = nov_read_be16s(data + 18 + (size_t)i * 2u);
            slot->count = nov_read_be16s(data + 26 + (size_t)i * 2u);
            slot->ammo = nov_read_be16s(data + 34 + (size_t)i * 2u);
            if (slot->weap_id > 0 && slot->count > 0) {
                out->weapon_count++;
            }
        }
    }
    if (size >= 0x6e6u) {
        int i;
        for (i = 0; i < 4; i++) {
            nov_ship_weapon_slot *slot = &out->weapons[4 + i];
            slot->weap_id = nov_read_be16s(data + 0x6ce + (size_t)i * 2u);
            slot->count = nov_read_be16s(data + 0x6d6 + (size_t)i * 2u);
            slot->ammo = nov_read_be16s(data + 0x6de + (size_t)i * 2u);
            if (slot->weap_id > 0 && slot->count > 0) {
                out->weapon_count++;
            }
        }
    }
    if (size >= 48u) {
        out->max_gun = nov_read_be16s(data + 42);
        out->max_tur = nov_read_be16s(data + 44);
        out->tech_level = nov_read_be16s(data + 46);
    }
    if (size >= 52u) {
        out->cost = (nov_i32)nov_read_be32(data + 48);
    }
    /* Mass field used by proportional outfits (PE loads disk +0x3e → +0x9ee). */
    if (size >= 0x40u) {
        out->mass = nov_read_be16s(data + 0x3e);
    }
    if (out->mass < 0) {
        out->mass = 0;
    }
    /*
     * CE scan / Bible order after Cost@48:
     *  68 Crew, 70 Strength, 74 Flags (0x0010 = disable @10% armor, else 33%).
     */
    out->crew = 1;
    out->strength = 1;
    out->flags = 0;
    /* PE ship loader: disk +0x60 → mem +0x9f8, clamp [1, 50]. */
    out->skill_var = 1;
    if (size >= 0x62u) {
        out->skill_var = nov_read_be16s(data + 0x60);
        if (out->skill_var < 1) {
            out->skill_var = 1;
        }
        if (out->skill_var > 50) {
            out->skill_var = 50;
        }
    }
    out->buy_random = 100;
    out->hire_random = 100;
    if (size >= 0x38cu) {
        nov_i16 br = nov_read_be16s(data + 0x388);
        nov_i16 hr = nov_read_be16s(data + 0x38a);

        out->buy_random = (br > 100) ? (nov_i16)100 : (br < 0 ? 0 : br);
        out->hire_random = (hr > 100) ? (nov_i16)100 : (hr < 0 ? 0 : hr);
    }
    out->availability[0] = '\0';
    if (size >= 76u) {
        out->inherent_ai = nov_read_be16s(data + 0x42);
        out->crew = nov_read_be16s(data + 68);
        out->strength = nov_read_be16s(data + 70);
        out->flags = nov_read_be16(data + 74);
        if (out->crew < 0) {
            out->crew = 0;
        }
        if (out->strength < 0) {
            out->strength = 0;
        }
    }
    /*
     * Ionization. PE ship loader: Deionize is scaled by 0.01 at load and
     * defaults to 1.0 (i.e. 100) when the field is zero or negative;
     * IonizeMax below 1 means the hull cannot be ionized at all.
     */
    out->deionize = 100;
    out->ionize_max = 0;
    if (size >= 0x36eu) {
        nov_i16 dz = nov_read_be16s(data + 0x36a);

        out->deionize = (dz > 0) ? dz : (nov_i16)100;
        out->ionize_max = nov_read_be16s(data + 0x36c);
        if (out->ionize_max < 1) {
            out->ionize_max = 0;
        }
    }
    /*
     * CE scan (Nova Data ship 1860-byte blobs): Availability C-string at +108.
     * Fed Destroyer "b78 & P30", Mod Starbridge "!b424 & P30", Shuttle blank.
     * See docs/re/PLAY-GAPS-INVENTORY.md R21.
     */
    if (size > 108u) {
        size_t rem = size - 108u;
        size_t i;
        if (rem > 255u) {
            rem = 255u;
        }
        for (i = 0; i < rem; i++) {
            if (data[108u + i] == 0) {
                break;
            }
            out->availability[i] = (char)data[108u + i];
        }
        out->availability[i] = '\0';
    }
    /* AppearOn @ +0x16b — the spawn gate, not the shop gate. */
    out->appear_on[0] = '\0';
    if (size > 0x16bu) {
        size_t rem = size - 0x16bu;
        size_t i;

        if (rem > 255u) {
            rem = 255u;
        }
        for (i = 0; i < rem; i++) {
            if (data[0x16bu + i] == 0) {
                break;
            }
            out->appear_on[i] = (char)data[0x16bu + i];
        }
        out->appear_on[i] = '\0';
    }
    /*
     * InherentGovt @ +0x48, split into the two govt slots the PE keeps
     * at class +0x9f4 (combat) and +0x9f6 (attributes). The Bible pins
     * the bands: 128 fills both, 1128-1383 is "an inherent ATTRIBUTES
     * govt but no inherent combat govt" (the loader writes -1 into
     * +0x9f4 there), and 2128-2383 the reverse. 192 of the 288 shipped
     * hulls sit in the 1128 band, so getting these two crossed
     * mislabels three quarters of the table.
     */
    out->inherent_govt = -1;
    out->inherent_combat_govt = -1;
    if (size >= 0x4au) {
        nov_i16 v = nov_read_be16s(data + 0x48);

        if (v >= 128 && v <= 383) {
            out->inherent_govt = (nov_i16)(v - 128);
            out->inherent_combat_govt = out->inherent_govt;
        } else if (v >= 1128 && v <= 1383) {
            out->inherent_govt = (nov_i16)(v - 1128);
        } else if (v >= 2128 && v <= 2383) {
            out->inherent_combat_govt = (nov_i16)(v - 2128);
        }
    }
    /*
     * SubTitle: C-string field at disk +0x6e6 (PE loader 004bd3c0 copies
     * it to type record +0xac, where the target display draws it under
     * the name).
     */
    out->subtitle[0] = '\0';
    if (size > 0x6e6u) {
        size_t rem = size - 0x6e6u;
        size_t i;

        if (rem > sizeof(out->subtitle) - 1u) {
            rem = sizeof(out->subtitle) - 1u;
        }
        for (i = 0; i < rem; i++) {
            if (data[0x6e6u + i] == 0) {
                break;
            }
            out->subtitle[i] = (char)data[0x6e6u + i];
        }
        out->subtitle[i] = '\0';
    }
    /*
     * BuyRandom candidate: i16 @+86 observed 0/1 on CE hulls; Bible: 0 = never
     * for sale. Shuttle has 0 yet is for sale — only treat explicit 0 as block
     * when paired with non-empty Availability or cost-gated capital ships is
     * too heuristic. Leave buy_random=-1 (ignore) until PE field locked.
     */
    (void)0;

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "ship %d", (int)id);
    }
    return NOV_OK;
}

/*
 * PE: FUN_0046df70 [IsInertialess] — match.
 *
 * The hull flag is tested first and settles it for anyone. Only after it
 * fails does the PE ask whether this is the player, and only the player
 * gets to be inertialess by outfit: FUN_0046df70 returns 0 outright for a
 * ship with a non-zero owner field. So an NPC that somehow mounted a
 * dampener still carries its inertia.
 *
 * One arm precedes even the flag (0046df77): a non-player ship WITH a
 * parent whose escort substate (+0xc8ca) is 12 answers 0 outright. Our
 * escorts never enter that substate, so the arm has nothing to test
 * against yet; recorded here so its adopter knows where it goes.
 */
int nov_ship_inertialess(const nov_ship_class *cls,
                         int is_player,
                         int has_inertial_damp)
{
    if (cls != NULL && (cls->flags2 & NOV_SHIP_FLAG2_INERTIALESS) != 0u) {
        return 1;
    }
    return (is_player && has_inertial_damp) ? 1 : 0;
}

/*
 * PE: FUN_004229d0 [SettleEscortOrders] — match; see nov_ship.h.
 */
nov_i32 nov_ship_escort_sell_value(const nov_ship_class *cls)
{
    if (cls == NULL) {
        return 0;
    }
    if (cls->sell_value > 0) {
        return cls->sell_value;
    }
    return cls->cost / 10; /* Bible: a tenth of the original cost */
}

/*
 * PE: Bible shïp Flags 0x0010 — match, disable at 10% of armor instead
 * of the usual 33%.
 */
float nov_ship_disable_armor_frac(const nov_ship_class *cls)
{
    /* Nova Bible ship Flags 0x0010: disable at 10% instead of 33%. */
    if (cls != NULL && (cls->flags & NOV_SHIP_FLAG_DISAB_10) != 0) {
        return 0.10f;
    }
    /* The PE's default is a third exactly (0x00575808 = 1/3), not 0.33. */
    return 1.0f / 3.0f;
}

/*
 * Convert the resource's per-frame units into the continuous units the
 * body integrator uses.
 *
 * PE: FUN_004642e0 [GetMaxSpeed] with GetAccel FUN_004640a0 and
 * GetTurnRate FUN_00463e70 — close. Speed/100 and Accel/10000 per 30 Hz
 * frame and Maneuver x 3 degrees per second are the PE's own constants
 * (DAT_00575e48, DAT_00575e68). Missing is the NPC multiplier chain the
 * PE applies on top — per-ship SkillVar, the government's SkillMult and
 * the strict-play player bonus (docs/re/audit-pe-fidelity.md A1).
 */
void nov_ship_motion_params(const nov_ship_class *cls,
                            float *out_max_speed,
                            float *out_accel,
                            float *out_turn_rate)
{
    float speed;
    float accel;
    float turn;
    float hz = NOV_TICK_HZ;

    /* Verified against EV Nova.exe land-velocity units + Nova Bible. */
    speed = (float)(cls != NULL ? cls->speed : 300);
    accel = (float)(cls != NULL ? cls->accel : 300);
    turn = (float)(cls != NULL ? cls->turn : 10);

    if (speed < 1.0f) {
        speed = 1.0f;
    }
    if (accel < 1.0f) {
        accel = 1.0f;
    }
    if (turn < 0.0f) {
        turn = 0.0f;
    }

    if (out_max_speed != NULL) {
        /* per-frame speed/100 → px/s (PE DAT_00575e48) */
        *out_max_speed = (speed / 100.0f) * hz;
    }
    if (out_accel != NULL) {
        /* per-frame accel/10000 → px/s² (PE DAT_00575e68; not /1000) */
        *out_accel = (accel / 10000.0f) * hz * hz;
    }
    if (out_turn_rate != NULL) {
        /* Maneuver 10 = 30°/s */
        *out_turn_rate = turn * 3.0f;
    }
}

/*
 * PE: Bible dësc 13000-13767 "Ship class descriptions, shown in the
 * shipyard" — match; the index is the 0-based ship number.
 */
nov_i16 nov_ship_desc_id(nov_i16 ship_id)
{
    return (nov_i16)(13000 + ((int)ship_id - 128));
}

/*
 * PE: Bible shïp Mass — match: 1-99 is one day per jump, 100-199 two,
 * 200 and up three, adjusted by the ModType hyperspeed modifier and
 * floored at one day ("still can't go below 1 day/jump").
 */
int nov_ship_jump_days(int mass, int hyper_speed_mod)
{
    int days;

    if (mass >= 200) {
        days = 3;
    } else if (mass >= 100) {
        days = 2;
    } else {
        days = 1;
    }
    days += hyper_speed_mod;
    /* Bible: "still can't go below 1 day/jump". */
    return days < 1 ? 1 : days;
}

/*
 * PE: FUN_00448090 @00448514 — subset; see nov_ship.h.
 */
int nov_ship_appears(const nov_ship_class *cls, const struct nov_bits *bits)
{
    if (cls == NULL) {
        return 0;
    }
    if (cls->appear_on[0] == '\0') {
        return 1; /* blank is always true */
    }
    return nov_bits_eval((const nov_bits *)bits, cls->appear_on) ? 1 : 0;
}
