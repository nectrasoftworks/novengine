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
        out->num_ships = nov_read_be16s(data + 100);
        out->government = nov_read_be16s(data + 102);
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "system %d", (int)id);
    }
    return NOV_OK;
}

int nov_syst_stellar_count(const nov_syst *s)
{
    int i;
    int n = 0;
    if (s == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_SYST_MAX_STELLARS; i++) {
        if (s->stellars[i] > 0) {
            n++;
        }
    }
    return n;
}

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
