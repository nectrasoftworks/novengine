#include "nov_save.h"

#include <stdio.h>
#include <string.h>

static void wr_u16(FILE *f, unsigned v)
{
    unsigned char b[2];
    b[0] = (unsigned char)(v & 0xff);
    b[1] = (unsigned char)((v >> 8) & 0xff);
    fwrite(b, 1, 2, f);
}

static void wr_i32(FILE *f, int v)
{
    unsigned char b[4];
    unsigned u = (unsigned)v;
    b[0] = (unsigned char)(u & 0xff);
    b[1] = (unsigned char)((u >> 8) & 0xff);
    b[2] = (unsigned char)((u >> 16) & 0xff);
    b[3] = (unsigned char)((u >> 24) & 0xff);
    fwrite(b, 1, 4, f);
}

static int rd_u16(FILE *f, unsigned *out)
{
    unsigned char b[2];
    if (fread(b, 1, 2, f) != 2) {
        return 0;
    }
    *out = (unsigned)b[0] | ((unsigned)b[1] << 8);
    return 1;
}

static int rd_i32(FILE *f, int *out)
{
    unsigned char b[4];
    unsigned u;
    if (fread(b, 1, 4, f) != 4) {
        return 0;
    }
    u = (unsigned)b[0] | ((unsigned)b[1] << 8) | ((unsigned)b[2] << 16) |
        ((unsigned)b[3] << 24);
    *out = (int)u;
    return 1;
}

int nov_save_write(const char *path, const nov_save_blob *s)
{
    FILE *f;
    int i;
    if (path == NULL || s == NULL) {
        return NOV_ERR_ARG;
    }
    f = fopen(path, "wb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    fwrite("NOVP", 1, 4, f);
    wr_u16(f, 1);
    wr_i32(f, s->credits);
    wr_u16(f, (unsigned)s->ship_id);
    wr_u16(f, (unsigned)s->syst_id);
    wr_i32(f, s->fuel);
    wr_i32(f, s->day);
    for (i = 0; i < 6; i++) {
        wr_i32(f, s->cargo[i]);
    }
    fwrite(s->bits.bytes, 1, sizeof(s->bits.bytes), f);
    wr_u16(f, (unsigned)s->inv_count);
    for (i = 0; i < s->inv_count && i < NOV_PORT_INV_MAX; i++) {
        wr_u16(f, (unsigned)s->inv[i].id);
        wr_u16(f, (unsigned)s->inv[i].count);
        wr_i32(f, (int)s->inv[i].unit_price);
    }
    wr_u16(f, (unsigned)s->escorts.count);
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        if (!s->escorts.slots[i].used) {
            continue;
        }
        wr_u16(f, (unsigned)s->escorts.slots[i].ship_id);
        wr_i32(f, s->escorts.slots[i].hire_cost);
        fwrite(s->escorts.slots[i].name, 1, 32, f);
    }
    fclose(f);
    return NOV_OK;
}

int nov_save_read(const char *path, nov_save_blob *s)
{
    FILE *f;
    char magic[4];
    unsigned ver = 0;
    unsigned u;
    int i;
    int nesc;
    if (path == NULL || s == NULL) {
        return NOV_ERR_ARG;
    }
    memset(s, 0, sizeof(*s));
    f = fopen(path, "rb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "NOVP", 4) != 0) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &ver) || ver != 1) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_i32(f, &s->credits)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    s->ship_id = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    s->syst_id = (nov_i16)u;
    if (!rd_i32(f, &s->fuel) || !rd_i32(f, &s->day)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    for (i = 0; i < 6; i++) {
        if (!rd_i32(f, &s->cargo[i])) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (fread(s->bits.bytes, 1, sizeof(s->bits.bytes), f) !=
        sizeof(s->bits.bytes)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    s->inv_count = (int)u;
    if (s->inv_count > NOV_PORT_INV_MAX) {
        s->inv_count = NOV_PORT_INV_MAX;
    }
    for (i = 0; i < s->inv_count; i++) {
        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->inv[i].id = (nov_i16)u;
        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->inv[i].count = (nov_i16)u;
        {
            int pr = 0;
            if (!rd_i32(f, &pr)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->inv[i].unit_price = pr;
        }
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    nesc = (int)u;
    nov_escort_init(&s->escorts);
    for (i = 0; i < nesc && i < NOV_ESCORT_MAX; i++) {
        int cost = 0;
        if (!rd_u16(f, &u) || !rd_i32(f, &cost)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->escorts.slots[i].used = 1;
        s->escorts.slots[i].ship_id = (nov_i16)u;
        s->escorts.slots[i].hire_cost = cost;
        if (fread(s->escorts.slots[i].name, 1, 32, f) != 32) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->escorts.slots[i].name[31] = '\0';
        s->escorts.count++;
    }
    fclose(f);
    return NOV_OK;
}
