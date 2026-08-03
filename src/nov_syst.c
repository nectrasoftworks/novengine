#include "nov_syst.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * sÿst binary (EVNEW CSystResource::Load), big-endian:
 *  0  galaxy_x
 *  2  galaxy_y
 *  4  hyperlinks[16]
 * 36  stellars[16]
 * 68  dude types / probs / … (ignored for now)
 */

/*
 * Parse one sÿst record into the engine's system description.
 *
 * PE: FUN_004bd3c0 — subset, the sÿst block of the master resource loader;
 * only the fields the engine reads.
 */
int nov_syst_parse(nov_syst *out,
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
    /* Need through stellars array at least: 4 + 32 + 32 = 68 bytes */
    if (size < 68u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->galaxy_x = nov_read_be16s(data + 0);
    out->galaxy_y = nov_read_be16s(data + 2);
    for (i = 0; i < NOV_SYST_MAX_HYPER; i++) {
        out->hyperlinks[i] = nov_read_be16s(data + 4 + (size_t)i * 2u);
    }
    for (i = 0; i < NOV_SYST_MAX_STELLARS; i++) {
        out->stellars[i] = nov_read_be16s(data + 36 + (size_t)i * 2u);
    }

    /* After hyperlinks(32)+stellars(32)+dudes(16)+probs(16) → offset 100 */
    if (size >= 104u) {
        {
            int k;
            for (k = 0; k < 8; k++) {
                /*
                 * Bible: 128..639 or -1 unused, and "best not to set
                 * this to an out-of-range value". Twenty CE systems set
                 * slot 0 to a NEGATED düde id — -129, -138, -139, -140,
                 * which read as 129, 138, 139 and 140 — and one sets
                 * slot 1 to -146. They look like data-entry slips. We
                 * treat anything below 128 as unused, so those systems
                 * run on their remaining slots; what the PE does with an
                 * out-of-range index has not been read, and the Bible
                 * declines to say.
                 */
                out->dude_types[k] = nov_read_be16s(data + 68 + (size_t)k * 2u);
                out->dude_probs[k] = nov_read_be16s(data + 84 + (size_t)k * 2u);
            }
        }
        out->num_ships = nov_read_be16s(data + 100);
        out->government = nov_read_be16s(data + 102);
    }
    if (size >= 110u) {
        out->asteroids = nov_read_be16s(data + 106);
        out->interference = nov_read_be16s(data + 108);
    }
    out->reinforce_fleet = -1;
    out->reinforce_time = 0;
    out->reinforce_interval = 0;
    if (size >= 0x19cu) {
        nov_i16 f = nov_read_be16s(data + 0x196);

        /* PE rebases; we keep the raw id and only honour "below 0x80". */
        out->reinforce_fleet = (f < 128) ? (nov_i16)-1 : f;
        /*
         * ReinfTime at +0x198 (frames to arrival), ReinfIntrval at
         * +0x19a (days to regenerate) — the CE data settles which is
         * which: 300..900 in the first, 1..9 in the second.
         */
        out->reinforce_time = nov_read_be16s(data + 0x198);
        if (out->reinforce_time < 0) {
            out->reinforce_time = 0;
        }
        out->reinforce_interval = nov_read_be16s(data + 0x19a);
        if (out->reinforce_interval < 0) {
            out->reinforce_interval = 0;
        }
    }
    if (size >= 148u) {
        out->bkgnd_color = nov_read_be32(data + 142) & 0x00ffffffu;
        out->murk = nov_read_be16s(data + 146);
    }
    /* ast_types ends at 150, not 148: its own guard, not murk's. */
    if (size >= 150u) {
        out->ast_types = nov_read_be16(data + 148);
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "system %d", (int)id);
    }
    return NOV_OK;
}

/*
 * How many hyperlink slots are filled.
 *
 * PE: none — a count for our UI; the PE walks the 16 slots in place.
 */
int nov_syst_hyper_count(const nov_syst *s)
{
    int i;
    int n = 0;
    if (s == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_SYST_MAX_HYPER; i++) {
        if (s->hyperlinks[i] > 0) {
            n++;
        }
    }
    return n;
}

/*
 * How many ships to place when the player arrives.
 *
 * PE: Bible sÿst AvgShips — match.
 */
int nov_syst_ship_count(const nov_syst *s, unsigned roll)
{
    int avg;
    int span;
    int n;

    if (s == NULL) {
        return 0;
    }
    avg = (int)s->num_ships;
    if (avg <= 0) {
        return 0; /* Bible: AvgShips 0 means an empty system */
    }
    /* Bible: ±50 % of the average. */
    span = avg; /* avg/2 either way → a span of avg values */
    n = avg - avg / 2 + (int)(roll % (unsigned)(span > 0 ? span + 1 : 1));
    if (n < 1) {
        n = 1;
    }
    return n;
}

/*
 * Weighted DudeTypes pick for one spawn.
 *
 * PE: FUN_0046b600 — close, the same cumulative walk over the eight
 * DudeTypes / Prob pairs; the PE returns the slot, we return the id.
 */
nov_i16 nov_syst_pick_dude(const nov_syst *s, unsigned roll)
{
    int total = 0;
    int acc = 0;
    int i;
    unsigned pick;

    if (s == NULL) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (s->dude_types[i] >= 128 && s->dude_probs[i] > 0) {
            total += (int)s->dude_probs[i];
        }
    }
    if (total <= 0) {
        /* No weights: first listed dude (PE tolerates sparse tables). */
        for (i = 0; i < 8; i++) {
            if (s->dude_types[i] >= 128) {
                return s->dude_types[i];
            }
        }
        return -1;
    }
    pick = roll % (unsigned)total;
    for (i = 0; i < 8; i++) {
        if (s->dude_types[i] < 128 || s->dude_probs[i] <= 0) {
            continue;
        }
        acc += (int)s->dude_probs[i];
        if (pick < (unsigned)acc) {
            return s->dude_types[i];
        }
    }
    return -1;
}
