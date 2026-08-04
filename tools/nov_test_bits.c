#include "nov_bits.h"

#include <stdio.h>
#include <string.h>

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

/* Force R() arm: 0 first, 1 second. */
static int g_force_arm;
static int force_rand(void *user)
{
    (void)user;
    return g_force_arm & 1;
}

static int g_has_outf_id;
static int has_outfit_cb(void *user, int id)
{
    (void)user;
    return id == g_has_outf_id;
}

static int g_explored_id;
static int explored_cb(void *user, int id)
{
    (void)user;
    return id == g_explored_id;
}

int main(void)
{
    nov_bits b;
    nov_bits_ctx ctx;
    fails = 0;
    nov_bits_clear_all(&b);

    /*
     * The PE refuses any expression whose FIRST character is not one of
     * b B ( ! P p G g O o E e (FUN_00447f20), before parsing anything.
     * A bare digit run is not on that list, so the convenience syntax
     * these tests used — "7", "3&5" — is false in the original however
     * the bits are set. All 830 expressions in the shipped data start
     * with '!', 'b', '(' or 'P', so nothing real is affected.
     */
    expect(nov_bits_eval(&b, "") == 1, "empty true");
    expect(nov_bits_eval(&b, "7") == 0,
           "a bare digit is not a legal leading token");
    nov_bits_set(&b, 7);
    expect(nov_bits_test(&b, 7) == 1, "bit7 set");
    expect(nov_bits_eval(&b, "7") == 0, "and stays false with the bit set");
    expect(nov_bits_eval(&b, "b7") == 1, "the b-prefixed form is the real one");
    expect(nov_bits_eval(&b, "!b7") == 0, "not b7 false when set");
    nov_bits_clear(&b, 7);
    expect(nov_bits_eval(&b, "!b7") == 1, "not b7 true when clear");
    nov_bits_set(&b, 3);
    nov_bits_set(&b, 5);
    expect(nov_bits_eval(&b, "b3&b5") == 1, "and both");
    expect(nov_bits_eval(&b, "b3&b9") == 0, "and missing");
    expect(nov_bits_eval(&b, "b9|b3") == 1, "or one");
    /* A leading space is not a legal token either. */
    expect(nov_bits_eval(&b, " b3") == 0, "a leading space refuses outright");

    /* Bible PE-style test expressions (real CE AvailBits shapes) */
    nov_bits_clear_all(&b);
    expect(nov_bits_eval(&b, "!(b511 | b515) & !b350") == 1,
           "vellos1-style avail when clear");
    nov_bits_set(&b, 350);
    expect(nov_bits_eval(&b, "!(b511 | b515) & !b350") == 0,
           "avail false when b350 set");
    nov_bits_clear_all(&b);
    nov_bits_set(&b, 350);
    expect(nov_bits_eval(&b, "b350 & !b6666") == 1, "b350 & !b6666");
    expect(nov_bits_eval(&b, "!(b511 | b515) & ((b350 & !b6666) & !(b351 | b4444))") == 1,
           "vellos2 avail with b350");
    nov_bits_set(&b, 351);
    expect(nov_bits_eval(&b, "!(b511 | b515) & ((b350 & !b6666) & !(b351 | b4444))") == 0,
           "vellos2 blocked by b351");

    /* Nested parens + or */
    nov_bits_clear_all(&b);
    nov_bits_set(&b, 13);
    expect(nov_bits_eval(&b, "b13 & (b15 | !b72)") == 1, "bible example b13&(b15|!b72)");
    nov_bits_set(&b, 72);
    expect(nov_bits_eval(&b, "b13 & (b15 | !b72)") == 0, "false when b72 set no b15");

    /* O / E / G / P test ops */
    nov_bits_clear_all(&b);
    nov_bits_ctx_init(&ctx);
    ctx.has_outfit = has_outfit_cb;
    ctx.explored = explored_cb;
    g_has_outf_id = 200;
    g_explored_id = 130;
    expect(nov_bits_eval_ctx(&b, "O200", &ctx) == 1, "O200 true when owned");
    expect(nov_bits_eval_ctx(&b, "O201", &ctx) == 0, "O201 false when missing");
    expect(nov_bits_eval_ctx(&b, "E130", &ctx) == 1, "E130 explored");
    expect(nov_bits_eval_ctx(&b, "E131", &ctx) == 0, "E131 not explored");
    ctx.gender = 0;
    expect(nov_bits_eval_ctx(&b, "G", &ctx) == 0, "G female");
    ctx.gender = 1;
    expect(nov_bits_eval_ctx(&b, "G", &ctx) == 1, "G male");
    ctx.paid = 0;
    expect(nov_bits_eval_ctx(&b, "P30", &ctx) == 0, "P unregistered");
    ctx.paid = 1;
    expect(nov_bits_eval_ctx(&b, "P30", &ctx) == 1, "P registered");
    /* With a real progress counter the argument decides. */
    ctx.paid = 0;
    ctx.paid_count = 20;
    expect(nov_bits_eval_ctx(&b, "P30", &ctx) == 1,
           "P30 passes past a counter of 20");
    expect(nov_bits_eval_ctx(&b, "P10", &ctx) == 0,
           "P10 fails within a counter of 20");
    ctx.paid_count = 0;
    ctx.paid = 1;

    /*
     * The parser must not short-circuit past the unread operand: the
     * "and not" half of a gate stays live even when the first disjunct
     * is already true.
     */
    nov_bits_clear_all(&b);
    nov_bits_set(&b, 217); /* first disjunct true */
    nov_bits_set(&b, 324);
    expect(nov_bits_eval_ctx(&b, "(b217 | b316) & b324", &ctx) == 1,
           "the AND after a settled OR is still evaluated (true)");
    nov_bits_clear(&b, 324);
    expect(nov_bits_eval_ctx(&b, "(b217 | b316) & b324", &ctx) == 0,
           "and gates the whole expression false when it fails");
    nov_bits_set(&b, 1301); /* first disjunct true */
    nov_bits_set(&b, 1302); /* the negated bit is set → !b1302 is false */
    expect(nov_bits_eval_ctx(&b, "(b1301 | b319) & !b1302", &ctx) == 0,
           "an 'and not' after a true OR is not skipped");
    nov_bits_clear_all(&b);
    ctx.paid = 1;
    /* CE outf Availability shape */
    expect(nov_bits_eval_ctx(&b, "b78 & P30", &ctx) == 0, "b78&P30 need b78");
    nov_bits_set(&b, 78);
    expect(nov_bits_eval_ctx(&b, "b78 & P30", &ctx) == 1, "b78&P30 ok");

    /* Set expressions bits */
    nov_bits_clear_all(&b);
    expect(nov_bits_apply(&b, "b1 b2 !b3 ^b4") == 4, "set apply count");
    expect(nov_bits_test(&b, 1) && nov_bits_test(&b, 2), "b1 b2 set");
    expect(!nov_bits_test(&b, 3), "b3 cleared");
    expect(nov_bits_test(&b, 4) == 1, "b4 toggled on from 0");
    expect(nov_bits_apply(&b, "^b4") == 1, "toggle again");
    expect(nov_bits_test(&b, 4) == 0, "b4 toggled off");
    nov_bits_clear_all(&b);
    expect(nov_bits_apply(&b, "350 b6666") >= 2, "bare+b set");
    expect(nov_bits_test(&b, 350) && nov_bits_test(&b, 6666), "bits 350 and 6666");
    expect(nov_bits_apply(&b, "b9999") == 1, "b9999 set");
    expect(nov_bits_test(&b, 9999) == 1, "b9999 test");

    /*
     * Bible R(op1 op2): exactly one arm.
     * b1 R(b2 !b3) — always set b1; then either set b2 or clear b3.
     */
    nov_bits_clear_all(&b);
    nov_bits_ctx_init(&ctx);
    ctx.rand_bit = force_rand;
    g_force_arm = 0; /* first arm b2 */
    expect(nov_bits_apply_ctx(&b, "b1 R(b2 !b3)", &ctx) >= 2, "R arm0 mutations");
    expect(nov_bits_test(&b, 1) == 1, "R always b1");
    expect(nov_bits_test(&b, 2) == 1, "R arm0 sets b2");
    expect(nov_bits_test(&b, 3) == 0, "R arm0 leaves b3 alone (was 0)");

    nov_bits_clear_all(&b);
    nov_bits_set(&b, 3); /* so clear is observable */
    nov_bits_ctx_init(&ctx);
    ctx.rand_bit = force_rand;
    g_force_arm = 1; /* second arm !b3 */
    expect(nov_bits_apply_ctx(&b, "b1 R(b2 !b3)", &ctx) >= 2, "R arm1 mutations");
    expect(nov_bits_test(&b, 1) == 1, "R arm1 still b1");
    expect(nov_bits_test(&b, 2) == 0, "R arm1 does NOT set b2");
    expect(nov_bits_test(&b, 3) == 0, "R arm1 clears b3");

    /* S/G/K/D/X side-effect ops (CE OnSuccess shape) */
    nov_bits_clear_all(&b);
    nov_bits_ctx_init(&ctx);
    expect(nov_bits_apply_ctx(&b, "b351 S797 b512 b515 b518", &ctx) == 4,
           "vellos2 OnSuccess bit sets");
    expect(nov_bits_test(&b, 351) && nov_bits_test(&b, 512), "bits from OnSuccess");
    expect(ctx.n_start_misn == 1 && ctx.start_misn[0] == 797, "S797 start mission");

    nov_bits_clear_all(&b);
    nov_bits_ctx_init(&ctx);
    (void)nov_bits_apply_ctx(&b, "G251 G205 S818", &ctx);
    expect(ctx.n_grant_outf == 2 && ctx.grant_outf[0] == 251 &&
               ctx.grant_outf[1] == 205,
           "G grant outfits");
    expect(ctx.n_start_misn == 1 && ctx.start_misn[0] == 818, "S818");

    nov_bits_ctx_init(&ctx);
    (void)nov_bits_apply_ctx(&b, "K146 D265 X130 A300 F301", &ctx);
    expect(ctx.n_rank_on == 1 && ctx.rank_on[0] == 146, "K rank");
    expect(ctx.n_delete_outf == 1 && ctx.delete_outf[0] == 265, "D delete");
    expect(ctx.n_explore == 1 && ctx.explore_syst[0] == 130, "X explore");
    expect(ctx.n_abort_misn == 1 && ctx.abort_misn[0] == 300, "A abort");
    expect(ctx.n_fail_misn == 1 && ctx.fail_misn[0] == 301, "F fail");
    /* PE bracket-count operator (evaluator 00449020, not in the Bible). */
    {
        nov_bits cb;
        nov_bits_clear_all(&cb);
        nov_bits_set(&cb, 10);
        nov_bits_set(&cb, 11);
        /* Two of the three bits are set. */
        expect(nov_bits_eval(&cb, "([b10 b11 b12] =#2)") == 1,
               "bracket count equals two");
        expect(nov_bits_eval(&cb, "([b10 b11 b12] =#3)") == 0,
               "bracket count is not three");
        expect(nov_bits_eval(&cb, "([b10 b11 b12] >#1)") == 1,
               "bracket count exceeds one");
        expect(nov_bits_eval(&cb, "([b10 b11 b12] >#2)") == 0,
               "bracket count does not exceed two");
        expect(nov_bits_eval(&cb, "([b10 b11 b12] <#3)") == 1,
               "bracket count is below three");
        expect(nov_bits_eval(&cb, "([b10 b11 b12] <#2)") == 0,
               "bracket count is not below two");
        /* Negation inside a group still counts terms. */
        expect(nov_bits_eval(&cb, "([b10 !b12] =#2)") == 1,
               "negated terms count when true");
        /* A bare group is true when anything matched. */
        expect(nov_bits_eval(&cb, "([b10 b12])") == 1,
               "a bare bracket group is true when a term matches");
        expect(nov_bits_eval(&cb, "([b12 b13])") == 0,
               "a bare bracket group with no matches is false");
        /* Groups compose with the documented operators. */
        expect(nov_bits_eval(&cb, "b10 & [b10 b11] =#2") == 1,
               "a count group combines with &");
    }


    /* Qnnn and the mission slot it expands against (PE FUN_00448050). */
    {
        nov_bits qb;
        nov_bits_ctx qctx;

        nov_bits_clear_all(&qb);
        nov_bits_ctx_init(&qctx);
        expect(qctx.misn_slot == -1, "a fresh context has no mission in scope");
        expect(!nov_bits_msg_expands(&qctx),
               "so a Q message does not expand its tags");

        (void)nov_bits_apply_ctx(&qb, "Q200", &qctx);
        expect(qctx.n_show_msg == 1 && qctx.show_msg[0] == 200,
               "Q collects the message string index");

        /*
         * FUN_00448050's second argument is the slot. Only 0..15 counts,
         * which is what separates a mission's own OnAccept from the same
         * string reached by a crön.
         */
        qctx.misn_slot = 0;
        expect(nov_bits_msg_expands(&qctx), "slot 0 is in scope");
        qctx.misn_slot = NOV_BITS_MISN_SLOTS - 1;
        expect(nov_bits_msg_expands(&qctx), "and so is the last slot");
        qctx.misn_slot = NOV_BITS_MISN_SLOTS;
        expect(!nov_bits_msg_expands(&qctx), "one past the last is not");
        expect(!nov_bits_msg_expands(NULL), "NULL is safe");
    }

    /*
     * The five operators that reach past the pilot. They used to fall
     * into the VM's default arm and vanish, which left the Vell-os and
     * Pirate 009 chains unreachable: those missions grant their hull
     * with H, and AvailShipType then requires it.
     */
    {
        nov_bits fxb;
        nov_bits_ctx c;

        nov_bits_clear_all(&fxb);

        /* H: the shape mission 197 uses to hand over a Vell-os Dart. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "b422 H381 T25040 G207", &c);
        expect(c.ship_change == 381, "H381 asks for hull 381");
        expect(c.ship_change_mode == 'H', "and says which flavour");
        expect(c.rename_str == 25040, "T25040 renames from that STR#");
        expect(c.n_grant_outf == 1 && c.grant_outf[0] == 207,
               "the outfit grant still lands");
        expect(nov_bits_test(&fxb, 422), "and so does the bit");

        /* C and E are the same operator with different rack handling. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "C165", &c);
        expect(c.ship_change == 165 && c.ship_change_mode == 'C',
               "C keeps the rack");
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "e165", &c);
        expect(c.ship_change == 165 && c.ship_change_mode == 'E',
               "E is case-insensitive, as the PE's toupper makes it");

        /* Out of range is dropped, not clamped — the PE just skips it. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "H127 H896", &c);
        expect(c.ship_change == -1, "a hull id outside 128..895 is ignored");

        /* M/N move the player; the mode says how. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "M472", &c);
        expect(c.move_syst == 472 && c.move_syst_mode == 'M',
               "M472 is the endgame teleport");
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "N300", &c);
        expect(c.move_syst == 300 && c.move_syst_mode == 'N',
               "N keeps your coordinates");
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "M127", &c);
        expect(c.move_syst == -1, "and a bad system id is ignored");

        /* Y and U are lists: a script may touch several stellars. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "Y200 Y201 U202", &c);
        expect(c.n_destroy_spob == 2 && c.destroy_spob[0] == 200 &&
                   c.destroy_spob[1] == 201,
               "two stellars destroyed");
        expect(c.n_regen_spob == 1 && c.regen_spob[0] == 202,
               "and one put back");

        /* Nothing set means nothing asked for. */
        nov_bits_ctx_init(&c);
        (void)nov_bits_apply_ctx(&fxb, "b1 b2", &c);
        expect(c.ship_change == -1 && c.move_syst == -1 &&
                   c.rename_str == -1 && c.n_destroy_spob == 0,
               "a plain bit expression asks for none of it");
    }

    if (fails == 0) {
        printf("nov_test_bits: ALL PASS\n");
        return 0;
    }
    printf("nov_test_bits: %d FAILED\n", fails);
    return 1;
}
