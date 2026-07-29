/*
 * nov_desc_expand: mission tokens + Bible {bN}/{G}/{P} dual-strings.
 * Fixture matches CE outfit license desc (PLAY-GAPS R20).
 */
#include "nov_bits.h"
#include "nov_desc_expand.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect_str(const char *name, const char *got, const char *want)
{
    if (got == NULL) {
        got = "";
    }
    if (want == NULL) {
        want = "";
    }
    if (strcmp(got, want) != 0) {
        fprintf(stderr, "FAIL %s:\n  got  [%s]\n  want [%s]\n", name, got, want);
        fails++;
    } else {
        printf("ok: %s\n", name);
    }
}

static void expect_has(const char *name, const char *got, const char *sub)
{
    if (got == NULL || sub == NULL || strstr(got, sub) == NULL) {
        fprintf(stderr, "FAIL %s: missing [%s] in [%s]\n", name,
                sub ? sub : "", got ? got : "");
        fails++;
    } else {
        printf("ok: %s\n", name);
    }
}

static void expect_not(const char *name, const char *got, const char *sub)
{
    if (got != NULL && sub != NULL && strstr(got, sub) != NULL) {
        fprintf(stderr, "FAIL %s: unexpected [%s] in [%s]\n", name, sub, got);
        fails++;
    } else {
        printf("ok: %s\n", name);
    }
}

int main(void)
{
    char out[2048];
    nov_desc_ctx ctx;
    nov_bits bits;
    const char *ce_fixture =
        "Requires: Missile Weapons License{b424 \"You stare at this item, and "
        "the others around it, for several long, sad moments, knowing that you "
        "may never be able to buy any of them ever again.\" \"\"}";

    fails = 0;
    nov_bits_clear_all(&bits);
    nov_desc_ctx_defaults(&ctx);
    ctx.bits = &bits;

    /* Bit clear → empty second arm; no brace garbage / stare text. */
    (void)nov_desc_expand(out, sizeof(out), ce_fixture, &ctx);
    expect_str("CE license bit424 off", out, "Requires: Missile Weapons License");
    expect_not("no brace remnant off", out, "{");
    expect_not("no stare off", out, "may never");

    nov_bits_set(&bits, 424);
    (void)nov_desc_expand(out, sizeof(out), ce_fixture, &ctx);
    expect_has("CE license bit424 on prefix", out, "Requires: Missile Weapons License");
    expect_has("CE license bit424 on stare", out, "may never be able to buy any of them ever again");
    expect_not("no brace remnant on", out, "{b424");

    /* Gender / paid. */
    ctx.gender = 1;
    (void)nov_desc_expand(out, sizeof(out), "You are {G \"a male\" \"a female\"}.",
                          &ctx);
    expect_str("G male", out, "You are a male.");
    ctx.gender = 0;
    (void)nov_desc_expand(out, sizeof(out), "You are {G \"a male\" \"a female\"}.",
                          &ctx);
    expect_str("G female", out, "You are a female.");

    ctx.paid = 1;
    (void)nov_desc_expand(out, sizeof(out), "You {P \"have paid\" \"haven't paid\"}.",
                          &ctx);
    expect_str("P paid", out, "You have paid.");
    ctx.paid = 0;
    (void)nov_desc_expand(out, sizeof(out), "You {P \"have paid\" \"haven't paid\"}.",
                          &ctx);
    expect_str("P unpaid", out, "You haven't paid.");

    /* Negated bit. */
    nov_bits_clear_all(&bits);
    (void)nov_desc_expand(out, sizeof(out), "X{!b10 \"yes\" \"no\"}Y", &ctx);
    expect_str("!b clear → yes", out, "XyesY");
    nov_bits_set(&bits, 10);
    (void)nov_desc_expand(out, sizeof(out), "X{!b10 \"yes\" \"no\"}Y", &ctx);
    expect_str("!b set → no", out, "XnoY");

    /* Mission token still works. */
    nov_desc_ctx_defaults(&ctx);
    ctx.player_name = "Alex";
    ctx.pay = 5000;
    (void)nov_desc_expand(out, sizeof(out), "Hi <PN>, pay <PAY>.", &ctx);
    expect_str("mission tokens", out, "Hi Alex, pay 5000.");

    if (fails != 0) {
        fprintf(stderr, "nov_test_desc: %d fail(s)\n", fails);
        return 1;
    }
    printf("nov_test_desc: ALL PASS\n");
    return 0;
}
