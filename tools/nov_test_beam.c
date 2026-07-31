/*
 * Beam weapons, proximity fuses and blast radius — wëap BeamLength /
 * BeamWidth / Falloff / BeamColor / CoronaColor / LiDensity /
 * LiAmplitude / ProxRadius / BlastRadius / Sound.
 */
#include "nov_store.h"
#include "nov_weap.h"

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

int main(void)
{
    /* Guidance classification, straight from the Bible's list. */
    {
        nov_weap w;

        memset(&w, 0, sizeof(w));
        w.guidance = 0;
        expect(nov_weap_is_beam(&w), "Guidance 0 is a beam");
        expect(!nov_weap_is_guided(&w), "and a beam does not seek");
        w.guidance = 3;
        expect(nov_weap_is_beam(&w), "Guidance 3 is a turreted beam");
        w.guidance = 10;
        expect(nov_weap_is_beam(&w), "Guidance 10 is a point-defence beam");

        w.guidance = 1;
        expect(nov_weap_is_guided(&w), "only Guidance 1 seeks");
        expect(!nov_weap_is_beam(&w), "and a homing missile is no beam");
        /*
         * The turret and rocket forms are aimed, not guided — the Bible
         * ties the Seeker field to Guidance 1 alone, so JamVuln must not
         * apply to them.
         */
        w.guidance = 4;
        expect(!nov_weap_is_guided(&w), "a turreted projectile is not guided");
        w.guidance = 6;
        expect(!nov_weap_is_guided(&w), "nor is a freeflight rocket");
        w.guidance = 7;
        expect(!nov_weap_is_guided(&w), "nor a front-quadrant turret");
        w.guidance = -1;
        expect(!nov_weap_is_guided(&w) && !nov_weap_is_beam(&w),
               "and an unguided projectile is neither");
    }

    /* Real CE data pins the beam fields and the loader's clamps. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type t;
        size_t i;
        int beams = 0;
        int lightning = 0;
        int prox = 0;
        int blast = 0;
        int sounded = 0;
        int bad = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK &&
            nov_type_parse("weap", &t) == NOV_OK) {
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_weap w;

                if (!nov_type_eq(&r->type, &t)) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_weap_parse(&w, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                    continue;
                }
                if (nov_weap_is_beam(&w)) {
                    beams++;
                    if (w.beam_length <= 0) {
                        bad++;
                    }
                    /* Lightning has no corona and a core of at least 1. */
                    if (w.li_density > 0) {
                        lightning++;
                        if (w.falloff != 0 || w.beam_width < 1 ||
                            w.li_amplitude < 1 || w.li_density < 2) {
                            bad++;
                        }
                    } else if (w.falloff < 2 || w.falloff > 16) {
                        /* Bible: "must be between 2 and 16". */
                        bad++;
                    }
                }
                if (w.prox_radius > 0) {
                    prox++;
                }
                if (w.blast_radius > 0) {
                    blast++;
                }
                if (nov_weap_sound_id(&w) >= 200) {
                    sounded++;
                }
            }
            printf("CE: %d beams (%d lightning), %d prox, %d blast, "
                   "%d with their own sound\n",
                   beams, lightning, prox, blast, sounded);
            expect(beams >= 10, "CE ships a good number of beam weapons");
            expect(bad == 0,
                   "every beam has a length and a legal corona falloff");
            expect(prox > 0, "some weapons carry a proximity fuse");
            expect(blast > 0, "and some have a blast radius");
            expect(sounded > 0, "and most name their own firing sound");
            {
                nov_weap q;

                memset(&q, 0, sizeof(q));
                q.sound = -1;
                expect(nov_weap_sound_id(&q) == -1,
                       "Sound -1 is silent but deadly");
                q.sound = 0;
                expect(nov_weap_sound_id(&q) == 200,
                       "index 0 is snd 200");
                q.sound = 63;
                expect(nov_weap_sound_id(&q) == 263,
                       "and index 63 is snd 263");
                q.sound = 64;
                expect(nov_weap_sound_id(&q) == -1,
                       "anything past the block is silent");
            }
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
