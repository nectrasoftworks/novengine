/* Sensor interference — sÿst Interference and oütf ModType 24. */
#include "nov_interf.h"
#include "nov_store.h"
#include "nov_syst.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static int roll_zero(void) { return 0; }
static int roll_max(void) { return 99; }

int main(void)
{
    /* The Bible's two endpoints. */
    {
        expect(!nov_interf_blank(0, 0, roll_zero),
               "Interference 0 never blanks the scope");
        expect(nov_interf_blank(100, 0, roll_zero) &&
                   nov_interf_blank(100, 0, roll_max),
               "Interference 100 is a complete sensor blackout");
    }

    /* PE: the roll is GameRandom(100) + 1 <= v, so v is the percentage. */
    {
        expect(nov_interf_blank(50, 0, roll_zero),
               "a roll of 0 lands under 50% static");
        expect(!nov_interf_blank(50, 0, roll_max),
               "and a roll of 99 does not");
        expect(nov_interf_blank(1, 0, roll_zero),
               "even 1% blanks on the lowest roll");
    }

    /* ModType 24 subtracts, and can be negative to make things worse. */
    {
        expect(nov_interf_effective(80, 30) == 50,
               "the modifier subtracts from the system's static");
        expect(nov_interf_effective(80, 100) == 0,
               "enough of it clears the scope entirely");
        expect(!nov_interf_blank(80, 100, roll_zero),
               "so the radar never blanks");
        expect(nov_interf_effective(20, -50) == 70,
               "a negative modifier makes the static worse");
        expect(nov_interf_effective(0, -200) == 100,
               "and the modifier itself is clamped to -100");
        expect(nov_interf_mod_clamp(500) == 100 &&
                   nov_interf_mod_clamp(-500) == -100,
               "PE 0046abb0 clamps the accumulated total to +/-100");
    }

    /* Real CE data: interference is authored and stays in range. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type t;
        size_t i;
        int systems = 0;
        int statics = 0;
        int worst = 0;
        int bad = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK &&
            nov_type_parse("syst", &t) == NOV_OK) {
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_syst sy;

                if (!nov_type_eq(&r->type, &t)) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_syst_parse(&sy, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                    continue;
                }
                systems++;
                if (sy.interference < 0 || sy.interference > 100) {
                    bad++;
                }
                if (sy.interference > 0) {
                    statics++;
                }
                if (sy.interference > worst) {
                    worst = sy.interference;
                }
            }
            printf("CE: %d systems, %d with static, worst %d%%\n", systems,
                   statics, worst);
            expect(bad == 0, "every CE system's Interference is 0..100");
            expect(statics > 0, "and some systems really do have static");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
