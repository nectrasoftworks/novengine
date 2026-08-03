/*
 * novengine rendering: the space-scene draw passes, texture helpers and
 * landscape/strip loaders that were carved out of main.c. App layer —
 * links only into novengine, never into novcore.
 */
#include "nov_app.h"
#include "nov_cicn.h"

/*
 * Debug: NOV_SHOT="ms:file.bmp" dumps the framebuffer at ms, then quits.
 *
 * PE: none — test seam for the screenshot harness.
 */
void debug_shot(SDL_Renderer *ren, int win_w, int win_h, int *running)
{
    const char *shot = getenv("NOV_SHOT");
    const char *path;
    SDL_Surface *sf;
    if (shot == NULL) {
        return;
    }
    path = strchr(shot, ':');
    if (path == NULL || SDL_GetTicks() < (Uint32)atoi(shot)) {
        return;
    }
    sf = SDL_CreateRGBSurfaceWithFormat(0, win_w, win_h, 32,
                                        SDL_PIXELFORMAT_ARGB8888);
    if (sf != NULL) {
        if (SDL_RenderReadPixels(ren, NULL, sf->format->format, sf->pixels,
                                 sf->pitch) == 0) {
            SDL_SaveBMP(sf, path + 1);
            printf("  NOV_SHOT saved %s\n", path + 1);
        }
        SDL_FreeSurface(sf);
    }
    *running = 0;
}

/*
 * Finish a frame: prefs "Brightness" dim (PE gamma ramp), optional debug
 * capture, then present. Every draw path ends here so the setting is global.
 *
 * PE: none — SDL present. The dim stands in for the PE's screen gamma set
 * (FUN_00467d60), which changes the display's ramp rather than the frame.
 */
void present_frame(SDL_Renderer *ren, int win_w, int win_h,
                          int *running)
{
    if (g_prefs_bright < 0.999f) {
        SDL_Rect all;
        all.x = 0;
        all.y = 0;
        all.w = win_w;
        all.h = win_h;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0,
                               (Uint8)((1.0f - g_prefs_bright) * 255.0f));
        SDL_RenderFillRect(ren, &all);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    }
    debug_shot(ren, win_w, win_h, running);
    SDL_RenderPresent(ren);
    /* PE ends the GameLoop slot once the frame is on screen. */
    nov_profile_end(0);
}

/*
 * Captain Hector's hull: PE reads përs slot 0x3ff ShipType (+0xa). The
 * registered CE data ships without that përs (max id 643), so fall back
 * to NOV_HECTOR_SHIP, then to an evil twin of the player's own class.
 */

SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img);

/*
 * Every visible sprite used to build a GPU texture, upload a frame's worth
 * of pixels and destroy it again, once per object per frame — a dozen ships
 * at up to four layers each, plus shots, explosions, stellars, asteroids
 * and the starfield. That is on the order of a hundred texture
 * allocate/upload/free cycles per frame, and it scales with how busy the
 * fight is.
 *
 * Sprite pixels never change after nov_rle_decode, so the per-frame draw
 * path takes its textures from frame_texture_cached instead and the cache
 * owns them. Callers that build a texture once and keep it — menu art, the
 * player hull in main's own slot — still use frame_texture and still own
 * what they get.
 *
 * Direct-mapped, keyed by the sprite's decode serial and frame index; a
 * collision evicts. The serial is what makes the key safe: a freed
 * sprite's pixel block can be handed straight back to the next decode, so
 * the address alone would not tell the two apart.
 */
enum { FRAME_TEX_CACHE = 512 };

static struct {
    SDL_Texture *tex;
    unsigned     serial;
    int          frame;
} g_frame_tex[FRAME_TEX_CACHE];

/*
 * Drop every cached texture. Called when the renderer goes away.
 *
 * PE: none — the cache exists only because we upload pixels to a GPU; the
 * PE blits rlëD tokens straight to the port every frame.
 */
void nov_draw_texcache_clear(void)
{
    int i;

    for (i = 0; i < FRAME_TEX_CACHE; i++) {
        if (g_frame_tex[i].tex != NULL) {
            SDL_DestroyTexture(g_frame_tex[i].tex);
        }
        g_frame_tex[i].tex = NULL;
        g_frame_tex[i].serial = 0u;
        g_frame_tex[i].frame = 0;
    }
}

/*
 * Borrowed, not owned: valid until the same cache slot is reused, which
 * cannot happen before the next call. Never destroy the result.
 *
 * PE: none — SDL texture cache.
 */
SDL_Texture *frame_texture_cached(SDL_Renderer *ren,
                                  const nov_sprite *sp,
                                  int frame)
{
    unsigned slot;

    if (sp == NULL || sp->serial == 0u) {
        return NULL; /* not a decoded sheet — nothing stable to key on */
    }
    slot = (sp->serial * 2654435761u + (unsigned)frame * 40503u) %
           (unsigned)FRAME_TEX_CACHE;
    if (g_frame_tex[slot].tex != NULL &&
        g_frame_tex[slot].serial == sp->serial &&
        g_frame_tex[slot].frame == frame) {
        return g_frame_tex[slot].tex;
    }
    if (g_frame_tex[slot].tex != NULL) {
        SDL_DestroyTexture(g_frame_tex[slot].tex);
        g_frame_tex[slot].tex = NULL;
    }
    g_frame_tex[slot].tex = frame_texture(ren, sp, frame);
    g_frame_tex[slot].serial = sp->serial;
    g_frame_tex[slot].frame = frame;
    return g_frame_tex[slot].tex;
}

/*
 * One decoded sprite frame -> a texture the caller owns.
 *
 * PE: none — SDL upload.
 */
SDL_Texture *frame_texture(SDL_Renderer *ren,
                           const nov_sprite *sp,
                           int frame)
{
    const nov_u8 *px = nov_sprite_frame(sp, frame);
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (px == NULL) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)px, sp->width, sp->height, 32, sp->width * 4,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF
#else
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
#endif
    );
    if (surf == NULL) {
        return NULL;
    }
    tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

/*
 * A decoded PICT / cicn -> a texture the caller owns.
 *
 * PE: none — SDL upload.
 */
SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img)
{
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (img == NULL || img->pixels == NULL || img->width <= 0 ||
        img->height <= 0) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)img->pixels, img->width, img->height, 32,
        img->width * 4,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF
#else
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
#endif
    );
    if (surf == NULL) {
        return NULL;
    }
    tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

/*
 * Full-screen nebula PICT with slow parallax; transparent holes show stars.
 *
 * PE: none — an invention. The Bible calls nëbu a star-map decoration and
 * the binary has no in-flight nebula bitmap at all; the only per-system
 * backdrop cues are BkgndColor and Murk (docs/re/starfield.md §7.1).
 */
void draw_nebula(SDL_Renderer *ren,
                        SDL_Texture *nebu_tex,
                        int img_w,
                        int img_h,
                        int win_w,
                        int win_h,
                        float cam_x,
                        float cam_y)
{
    SDL_Rect dst;
    float depth = 0.22f;
    int ox;
    int oy;
    int tile_w;
    int tile_h;
    int x0;
    int y0;
    int x;
    int y;

    if (nebu_tex == NULL || win_w <= 0 || win_h <= 0) {
        return;
    }
    /* Cover viewport: scale so the PICT is at least as large as the window. */
    tile_w = img_w;
    tile_h = img_h;
    if (tile_w < win_w || tile_h < win_h) {
        float sx = (float)win_w / (float)(tile_w > 0 ? tile_w : 1);
        float sy = (float)win_h / (float)(tile_h > 0 ? tile_h : 1);
        float sc = sx > sy ? sx : sy;
        tile_w = (int)((float)tile_w * sc + 0.5f);
        tile_h = (int)((float)tile_h * sc + 0.5f);
    }
    /* Slight extra enlarge so parallax never exposes seams on one side only. */
    if (tile_w < win_w + 64) {
        tile_w = win_w + 64;
    }
    if (tile_h < win_h + 64) {
        tile_h = win_h + 64;
    }

    ox = (int)(-cam_x * depth);
    oy = (int)(-cam_y * depth);
    if (tile_w > 0) {
        ox %= tile_w;
        if (ox > 0) {
            ox -= tile_w;
        }
    }
    if (tile_h > 0) {
        oy %= tile_h;
        if (oy > 0) {
            oy -= tile_h;
        }
    }

    x0 = ox;
    y0 = oy;
    for (y = y0; y < win_h; y += tile_h) {
        for (x = x0; x < win_w; x += tile_w) {
            dst.x = x;
            dst.y = y;
            dst.w = tile_w;
            dst.h = tile_h;
            SDL_RenderCopy(ren, nebu_tex, NULL, &dst);
        }
    }
}

/*
 * Engine glow under the hull when thrusting (forward or reverse). The art
 * is the shän GlowImageID sheet, one frame per heading like the hull.
 *
 * PE: none — blit only. The PE keeps the glow as its own sprite in the
 * ship's sprite list, made visible by the display pass (FUN_00428340) and
 * drawn by BlitPixie (FUN_00470ee0).
 */
void draw_engine_glow(SDL_Renderer *ren,
                             const nov_sprite *glow,
                             int glow_w,
                             int glow_h,
                             int frame,
                             float screen_x,
                             float screen_y,
                             int scale)
{
    SDL_Texture *tex;
    SDL_Rect dst;
    int fr;

    if (glow == NULL || glow->pixels == NULL || glow->frame_count <= 0) {
        return;
    }
    fr = frame;
    if (fr < 0) {
        fr = 0;
    }
    fr %= glow->frame_count;
    tex = frame_texture_cached(ren, glow, fr);
    if (tex == NULL) {
        return;
    }
    dst.w = (glow_w > 0 ? glow_w : glow->width) * scale;
    dst.h = (glow_h > 0 ? glow_h : glow->height) * scale;
    dst.x = (int)screen_x - dst.w / 2;
    dst.y = (int)screen_y - dst.h / 2;
    /* Additive-ish: brighten over dark space / nebula. */
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(tex, 230);
    SDL_RenderCopy(ren, tex, NULL, &dst);
}

/*
 * Animation frame for one NPC: heading to frame, plus the shän banking /
 * sequence / state row. Factored out so the display pass can compute it
 * inside the frame and the blit can just read the result.
 *
 * PE: FUN_00428340 [HandleShipDisplay] — subset, the frame-selection half
 * only; the PE's slot also drives cloak fade, sprite visibility and the
 * per-ship sprite-list bookkeeping (docs/re/frame-order.md slot 3).
 */
int npc_display_frame(const nov_npc *n)
{
    int frame;
    int frames_per;

        frames_per = n->shan.frames_per > 0 ? n->shan.frames_per : 36;
    /* shän 0x0100 remaps heading→frame for off-axis art. */
    frame = (n->shan.flags & NOV_SHAN_SKEW_FIX) != 0u
                ? nov_shan_skew_frame(&n->shan, n->body.heading_deg)
                : nov_body_frame(&n->body, frames_per);
    /*
     * Bible shän Flags: 0x0001 banking sets (level/left/right),
     * 0x0008 sequenced animation paced by AnimDelay. Disabled
     * ships stop animating when 0x0010 is set.
     */
    {
        int set = nov_shan_bank_row(&n->shan, n->body.bank);
        if (set == 0 &&
            !(n->disabled &&
              (n->shan.flags & NOV_SHAN_STOP_DISAB) != 0u)) {
            set = nov_shan_seq_set(&n->shan,
                                   (float)SDL_GetTicks() / 1000.0f);
        }
        if (set == 0) {
            /*
             * Bible 0x0004 (no KeyCarried ship aboard) / 0x0080
             * (unfold while firing). Carrying = any bay with
             * fighters left; firing = a weapon just fired.
             */
            int carrying = 0;
            int firing = 0;
            int wi;
            for (wi = 0; wi < NOV_SHIP_MAX_WEAPONS; wi++) {
                const nov_weapon_runtime *wr = &n->combat.weapons[wi];
                if (!wr->loaded) {
                    continue;
                }
                if (wr->def.guidance == 99 && wr->ammo != 0) {
                    carrying = 1;
                }
                if (wr->cooldown > 0.0f) {
                    firing = 1;
                }
            }
            set = nov_shan_state_set(&n->shan, carrying, firing);
        }
        if (set > 0 &&
            n->sprite.frame_count >= (set + 1) * frames_per) {
            frame += set * frames_per;
        }
    }

    return frame;
}

/*
 * Blit only: visibility, position and frame were computed by the display
 * pass (PE FUN_00428340) inside the frame. The remaining per-ship art —
 * engine glow, running lights, alt sprites — hangs off that position,
 * which is the same grouping PE's updater uses.
 *
 * PE: none — the PE has no per-ship blit function; its sprite list is
 * walked once for the whole scene and each sprite draws through
 * BlitPixie (FUN_00470ee0 / FUN_004711e0).
 */
void draw_npcs(SDL_Renderer *ren,
                      const nov_traffic *traffic,
                      float cam_x,
                      float cam_y,
                      int scale,
                      const nov_disp *disp)
{
    int i;
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *n = &traffic->npcs[i];
        int frame;
        SDL_Texture *tex;
        SDL_Rect dst;
        float sx;
        float sy;

        if (!n->alive || (disp != NULL && !disp[i].visible)) {
            continue;
        }
        frame = (disp != NULL) ? disp[i].frame : npc_display_frame(n);
        if (n->sprite.frame_count > 0) {
            frame %= n->sprite.frame_count;
        }
        sx = n->body.x - cam_x;
        sy = n->body.y - cam_y;

        /* Glow under hull while thrusters active (prefs "Engine Glows"). */
        if (n->has_glow && g_prefs_glows &&
            (n->body.thrust != 0 ||
             (n->body.turn != 0 && nov_shan_glow_on_turn(&n->shan)))) {
            draw_engine_glow(ren, &n->glow, n->glow_w, n->glow_h, frame, sx, sy,
                             scale);
        }

        /*
         * Bible running lights: blink per BlinkMode; flag 0x0040 hides
         * them while the ship is disabled.
         */
        if (g_prefs_running_lights && n->has_lights && !(n->disabled &&
                               (n->shan.flags & NOV_SHAN_HIDE_LIGHTS_DIS) !=
                                   0u)) {
            float lv = nov_shan_light_level(
                &n->shan, (float)SDL_GetTicks() / 1000.0f,
                (unsigned)(n - traffic->npcs + 1));
            if (lv > 0.01f) {
                SDL_Texture *ltex = frame_texture_cached(ren, &n->lights, frame);
                if (ltex != NULL) {
                    SDL_Rect ldst;
                    ldst.w = n->lights.width * scale;
                    ldst.h = n->lights.height * scale;
                    ldst.x = (int)sx - ldst.w / 2;
                    ldst.y = (int)sy - ldst.h / 2;
                    SDL_SetTextureBlendMode(ltex, SDL_BLENDMODE_ADD);
                    SDL_SetTextureAlphaMod(ltex, (Uint8)(lv * 255.0f));
                    SDL_RenderCopy(ren, ltex, NULL, &ldst);
                }
            }
        }

        tex = frame_texture_cached(ren, &n->sprite, frame);
        if (tex == NULL) {
            continue;
        }
        /*
         * Bible BaseTransp: "the inherent transparency of the basic
         * sprite images, from 0 (no transparency) to 32 (fully
         * transparent)" — a property of the hull, distinct from the
         * cloak fade applied through the display pass.
         */
        if (n->shan.base_transp > 0) {
            int a = 255 - (int)n->shan.base_transp * 255 / 32;

            if (a < 0) {
                a = 0;
            }
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureAlphaMod(tex, (Uint8)a);
        }
        dst.w = n->sprite.width * scale;
        dst.h = n->sprite.height * scale;
        dst.x = (int)sx - dst.w / 2;
        dst.y = (int)sy - dst.h / 2;
        /*
         * Bible alt sprites: drawn on top of the hull, cycling sets at
         * AnimDelay; flag 0x0020 hides them while disabled.
         */
        if (n->has_alt &&
            !(n->disabled &&
              (n->shan.flags & NOV_SHAN_HIDE_ALT_DIS) != 0u)) {
            int aset = nov_shan_alt_set(&n->shan,
                                        (float)SDL_GetTicks() / 1000.0f);
            int frames_per = n->shan.frames_per > 0 ? n->shan.frames_per : 36;

            if (aset >= 0) {
                int aframe = frame % frames_per + aset * frames_per;
                if (aframe < n->alt.frame_count) {
                    SDL_Texture *atex = frame_texture_cached(ren, &n->alt, aframe);
                    if (atex != NULL) {
                        SDL_Rect adst;
                        adst.w = n->alt.width * scale;
                        adst.h = n->alt.height * scale;
                        adst.x = (int)sx - adst.w / 2;
                        adst.y = (int)sy - adst.h / 2;
                        SDL_SetTextureBlendMode(atex, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, atex, NULL, &adst);
                    }
                }
            }
        }
        /* PE cloak: hull fades with the level (0..32 → invisible). */
        if (n->has_cloak && n->cloak > 0.0f) {
            float a = 1.0f - n->cloak / 32.0f;
            if (a < 0.0f) {
                a = 0.0f;
            }
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureAlphaMod(tex, (Uint8)(a * 255.0f));
        }
        SDL_RenderCopy(ren, tex, NULL, &dst);

        /* Tiny shield/armor pip */
        {
            SDL_Rect pip;
            pip.x = dst.x;
            pip.y = dst.y - 4;
            pip.h = 2;
            pip.w = dst.w;
            SDL_SetRenderDrawColor(ren, 40, 40, 60, 255);
            SDL_RenderFillRect(ren, &pip);
            if (n->cls.shields > 0) {
                pip.w = (int)((float)dst.w * (n->shields / (float)n->cls.shields));
                SDL_SetRenderDrawColor(ren, 80, 160, 255, 255);
                SDL_RenderFillRect(ren, &pip);
            }
        }
    }
}

/*
 * Explosion sprites: age -> frame at FrameAdvance, falling back to an
 * expanding wire box when the bööm has no art.
 *
 * PE: none — blit only; the PE's explosion updater FUN_0042e160 sets the
 * frame and the fade alpha and the sprite list draws it
 * (docs/re/frame-order.md slot 19).
 */
void draw_fx(SDL_Renderer *ren,
                    const nov_traffic *traffic,
                    float cam_x,
                    float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_FX; i++) {
        const nov_fx *f = &traffic->fx[i];
        int fr;
        SDL_Texture *tex;
        SDL_Rect dst;

        if (!f->alive) {
            continue;
        }
        /* A scattered boom with a start delay has not gone off yet. */
        if (f->age < 0.0f) {
            continue;
        }
        if (f->has_sprite && f->sprite.frame_count > 0) {
            /* FrameAdvance 100 → one sprite frame per 1/30 s. */
            float adv = f->frame_adv > 0.0f ? f->frame_adv : 100.0f;
            fr = (int)(f->age * 30.0f * (adv / 100.0f));
            if (fr >= f->sprite.frame_count) {
                fr = f->sprite.frame_count - 1;
            }
            if (fr < 0) {
                fr = 0;
            }
            tex = frame_texture_cached(ren, &f->sprite, fr);
            if (tex != NULL) {
                dst.w = f->sprite.width;
                dst.h = f->sprite.height;
                dst.x = (int)(f->x - cam_x) - dst.w / 2;
                dst.y = (int)(f->y - cam_y) - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
            }
        } else {
            SDL_Rect r;
            int s = 6 + (int)(f->age * 40.0f);
            r.w = s * 2;
            r.h = s * 2;
            r.x = (int)(f->x - cam_x) - s;
            r.y = (int)(f->y - cam_y) - s;
            SDL_SetRenderDrawColor(ren, 255, 180, 60, 255);
            SDL_RenderDrawRect(ren, &r);
        }
    }
}

/*
 * Draw a beam weapon's shot — Bible: a beam runs from the firing ship
 * along its heading for BeamLength pixels. A straight beam gets a core of
 * CoreWidth in BeamColor with a corona around it in CoronaColor, faded by
 * Falloff; a lightning beam (LiDensity > 0) zig-zags LiDensity times per
 * 100 pixels with an amplitude of LiAmplitude, and "can't have a beam
 * corona, and so will only use the CoreColor and CoreWidth fields".
 */
/*
 * Play a weapon's own firing sound. Bible wëap Sound: "which sound to
 * play when the weapon fires" — a snd resource id. Every weapon used to
 * share one generic cue, so a blaster and a torpedo sounded alike.
 * Falls back to that cue when the weapon names no sound.
 *
 * PE: Bible wëap "Sound" — match, including the -1 "silent but deadly" case.
 */
void play_weapon_sound(const nov_combat *c, int slot)
{
    char tag[32];
    nov_i16 id;

    if (c == NULL || slot < 0 || slot >= 4 || !c->weapons[slot].loaded) {
        (void)nov_sound_play("weap");
        return;
    }
    id = nov_weap_sound_id(&c->weapons[slot].def);
    if (id < 0) {
        return; /* Bible: "-1 silent but deadly" */
    }
    snprintf(tag, sizeof(tag), "snd-%d", (int)id);
    (void)nov_sound_play(tag);
}

/*
 * Draw one beam shot, per the wëap fields described above.
 *
 * PE: Bible wëap BeamLength / CoreWidth / BeamColor / CoronaColor /
 * Falloff / LiDensity / LiAmplitude — close, the corona is four alpha
 * steps rather than the PE's per-pixel falloff curve.
 */
void draw_beam(SDL_Renderer *ren, const nov_shot *s, float cam_x,
                      float cam_y)
{
    float rad = s->heading_deg * (float)(3.14159265358979 / 180.0);
    float dx = sinf(rad);
    float dy = -cosf(rad);
    float x0 = s->x - cam_x;
    float y0 = s->y - cam_y;
    int segs;
    int i;
    Uint8 cr = (Uint8)((s->beam_rgb >> 16) & 0xffu);
    Uint8 cg = (Uint8)((s->beam_rgb >> 8) & 0xffu);
    Uint8 cb = (Uint8)(s->beam_rgb & 0xffu);

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Corona first, so the core sits on top of it. Lightning has none. */
    if (s->li_density <= 0 && s->falloff > 0) {
        Uint8 rr = (Uint8)((s->corona_rgb >> 16) & 0xffu);
        Uint8 rg = (Uint8)((s->corona_rgb >> 8) & 0xffu);
        Uint8 rb = (Uint8)(s->corona_rgb & 0xffu);
        int halo;

        /* Falloff is how fast it fades: higher means a tighter corona. */
        for (halo = s->beam_w + 3; halo > s->beam_w; halo--) {
            int a = 200 / (s->falloff > 0 ? s->falloff : 1) *
                    (halo - s->beam_w);

            if (a > 160) {
                a = 160;
            }
            SDL_SetRenderDrawColor(ren, rr, rg, rb, (Uint8)a);
            for (i = -halo; i <= halo; i++) {
                SDL_RenderDrawLine(
                    ren, (int)(x0 - dy * (float)i), (int)(y0 + dx * (float)i),
                    (int)(x0 + dx * (float)s->beam_len - dy * (float)i),
                    (int)(y0 + dy * (float)s->beam_len + dx * (float)i));
            }
        }
    }

    SDL_SetRenderDrawColor(ren, cr, cg, cb, 255);
    if (s->li_density > 0) {
        /* Zig-zag: LiDensity kinks per 100 px, LiAmplitude pixels each. */
        float px = x0;
        float py = y0;

        segs = (s->beam_len * s->li_density) / 100;
        if (segs < 2) {
            segs = 2;
        }
        for (i = 1; i <= segs; i++) {
            float t = (float)i / (float)segs;
            float ox = x0 + dx * (float)s->beam_len * t;
            float oy = y0 + dy * (float)s->beam_len * t;
            float off = (i == segs) ? 0.0f
                                    : (float)((i & 1) ? s->li_amplitude
                                                      : -s->li_amplitude);

            ox -= dy * off;
            oy += dx * off;
            SDL_RenderDrawLine(ren, (int)px, (int)py, (int)ox, (int)oy);
            px = ox;
            py = oy;
        }
    } else {
        for (i = -s->beam_w; i <= s->beam_w; i++) {
            SDL_RenderDrawLine(
                ren, (int)(x0 - dy * (float)i), (int)(y0 + dx * (float)i),
                (int)(x0 + dx * (float)s->beam_len - dy * (float)i),
                (int)(y0 + dy * (float)s->beam_len + dx * (float)i));
        }
    }
}

/*
 * Projectiles: the weapon's own sprite rotated to the shot heading, or a
 * bare pip when the wëap has no art. Beams go through draw_beam.
 *
 * PE: none — blit only; the PE's shot display updater FUN_0042c660 walks
 * the shot pool and the sprite list draws it
 * (docs/re/frame-order.md slot 21).
 */
void draw_shots(SDL_Renderer *ren,
                       const nov_combat *combat,
                       float cam_x,
                       float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        const nov_shot *s = &combat->shots[i];
        const nov_weapon_runtime *wr = NULL;
        int sx;
        int sy;
        int w;

        if (!s->alive) {
            continue;
        }
        if (s->beam_len > 0) {
            draw_beam(ren, s, cam_x, cam_y);
            continue;
        }
        sx = (int)(s->x - cam_x);
        sy = (int)(s->y - cam_y);

        /* Find weapon runtime for sprite (match by id). */
        for (w = 0; w < 4; w++) {
            if (combat->weapons[w].loaded &&
                combat->weapons[w].def.id == s->weap_id) {
                wr = &combat->weapons[w];
                break;
            }
        }

        if (wr != NULL && wr->has_sprite && wr->sprite.pixels != NULL) {
            int fr = 0;
            SDL_Texture *tex;
            if (wr->sprite.frame_count > 0) {
                /* Rotate sprite with shot heading if multi-frame sheet. */
                fr = (int)(s->heading_deg / 360.0f *
                           (float)wr->sprite.frame_count +
                           0.5f) %
                     wr->sprite.frame_count;
                if (fr < 0) {
                    fr = 0;
                }
            }
            tex = frame_texture_cached(ren, &wr->sprite, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = wr->sprite.width;
                dst.h = wr->sprite.height;
                if (dst.w < 4) {
                    dst.w = 8;
                    dst.h = 8;
                }
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
            }
        } else {
            SDL_Rect r;
            r.w = 4;
            r.h = 4;
            r.x = sx - 2;
            r.y = sy - 2;
            SDL_SetRenderDrawColor(ren, 255, 220, 80, 255);
            SDL_RenderFillRect(ren, &r);
        }
    }
}


/*
 * PE starfield (docs/re/starfield.md): 20 slots of the 5x5 spïn 700 sprite,
 * tinted by the system's Murk. Positions come from nov_starfield, which
 * ports the seed/scroll/wrap arithmetic verbatim.
 *
 * PE: FUN_0042e590 [StarfieldDisplay] — subset, the blit half only; the
 * wrap and the murk shading are nov_starfield_wrap and the display pass.
 */

void draw_stars(SDL_Renderer *ren,
                       const nov_starfield *sf,
                       const nov_disp *disp)
{
    int i;

    if (sf == NULL || !sf->has_sprite || disp == NULL) {
        return;
    }
    /*
     * Blit only. Visibility, position, frame and the murk shade were all
     * computed by the display pass inside the frame, exactly as PE's
     * 0042e590 fills the sprite before the blit walks it.
     */
    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        SDL_Texture *tex;
        SDL_Rect dst;
        int fr;

        if (!disp[i].visible) {
            continue;
        }
        fr = disp[i].frame;
        if (fr < 0 || fr >= sf->sprite.frame_count) {
            fr = 0;
        }
        tex = frame_texture_cached(ren, (nov_sprite *)&sf->sprite, fr);
        if (tex == NULL) {
            continue;
        }
        SDL_SetTextureColorMod(tex,
                               (Uint8)(disp[i].r * 255 / NOV_DISP_FULL),
                               (Uint8)(disp[i].g * 255 / NOV_DISP_FULL),
                               (Uint8)(disp[i].b * 255 / NOV_DISP_FULL));
        dst.w = sf->sprite.width;
        dst.h = sf->sprite.height;
        dst.x = disp[i].x;
        dst.y = disp[i].y;
        SDL_RenderCopy(ren, tex, NULL, &dst);
    }
}

/*
 * Flat colour for a stellar with no art, hashed off its graphics index so
 * two planets in a system do not come out the same shade.
 *
 * PE: none — an invention. A stellar with no loadable sprite is a load
 * error in the PE (FUN_004b0a30 logs it), never a coloured disc.
 */
void stellar_color(const nov_spob *s, Uint8 *r, Uint8 *g, Uint8 *b)
{
    unsigned h = (unsigned)s->graphics * 37u + (unsigned)s->id * 17u;
    if (s->flags1 & NOV_SPOB_STATION) {
        *r = 160;
        *g = 170;
        *b = 190;
        return;
    }
    if (s->flags1 & NOV_SPOB_UNINHABITED) {
        *r = (Uint8)(80 + (h % 40));
        *g = (Uint8)(100 + (h % 50));
        *b = (Uint8)(140 + (h % 60));
        return;
    }
    /* Earth-like default palette variation */
    *r = (Uint8)(40 + (h % 80));
    *g = (Uint8)(90 + (h % 100));
    *b = (Uint8)(50 + (h % 70));
    if (strcmp(s->name, "Earth") == 0) {
        *r = 50;
        *g = 110;
        *b = 180;
    } else if (strcmp(s->name, "Mars") == 0) {
        *r = 180;
        *g = 90;
        *b = 50;
    } else if (strcmp(s->name, "Jupiter") == 0) {
        *r = 200;
        *g = 150;
        *b = 90;
    }
}

/*
 * Ring / disc of `radius` about (cx, cy), a point at a time.
 *
 * PE: none — stands in for QuickDraw FrameOval and PaintOval.
 */
void draw_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            int d2 = x * x + y * y;
            if (d2 <= r2 && d2 >= (radius - 1) * (radius - 1)) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

/* PE: none — stands in for QuickDraw PaintOval. */
void fill_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            if (x * x + y * y <= r2) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

/*
 * A set of four corner-bracket icons, indexed band*4 + corner. Both the
 * ship brackets (PE 0042ede0) and the stellar ones (0042eac0) are this
 * same blit over different cicn families, so they share it.
 */
typedef struct corner_set {
    SDL_Texture *tex[16];
    int          w[16];
    int          h[16];
    int          loaded;
} corner_set;

/*
 * Load one bracket family into a cache, once, on the first draw.
 *
 * PE: FUN_004ad960 [LoadUISprites] — subset, it loads the whole UI cicn
 * and spïn set at startup; we load just the bracket families, lazily.
 */
static void corner_set_load(SDL_Renderer *ren,
                            const nov_store *st,
                            corner_set *cs,
                            int first_id,
                            int count)
{
    int k;

    if (cs->loaded || st == NULL) {
        return;
    }
    cs->loaded = 1;
    for (k = 0; k < count && k < 16; k++) {
        nov_image img;

        if (nov_cicn_load(&img, st, (nov_i16)(first_id + k)) == NOV_OK) {
            cs->tex[k] = image_texture(ren, &img);
            cs->w[k] = img.width;
            cs->h[k] = img.height;
            nov_image_free(&img);
        }
    }
}

/*
 * Corners run TL, TR, BR, BL, each sitting just outside `half` of the
 * subject's centre so the four together read as a box around it.
 *
 * PE: none — the shared blit both bracket drawers (FUN_0042ede0 ships,
 * FUN_0042eac0 stellars) inline for themselves.
 */
static void draw_corner_brackets(SDL_Renderer *ren,
                                 const corner_set *cs,
                                 int band,
                                 int cx,
                                 int cy,
                                 int half)
{
    int k;

    if (cs == NULL) {
        return;
    }
    for (k = 0; k < 4; k++) {
        SDL_Texture *tex = cs->tex[band * 4 + k];
        SDL_Rect d;

        if (tex == NULL) {
            continue;
        }
        d.w = cs->w[band * 4 + k];
        d.h = cs->h[band * 4 + k];
        d.x = (k == 1 || k == 2) ? cx + half : cx - half - d.w;
        d.y = (k == 2 || k == 3) ? cy + half : cy - half - d.h;
        SDL_RenderCopy(ren, tex, NULL, &d);
    }
}

/*
 * The stellar bracket art — PE 0042eac0, cicn 10000-10007: band 0 blue
 * for an inhabited stellar, band 1 green for an uninhabited one. Wider
 * corners than the ship set, and a different resource family, so it is
 * a separate cache. Loaded on the first draw; NULL until a store has
 * been seen.
 */
static corner_set g_stellar_corners;

/*
 * Warm the stellar bracket cache before the first frame that needs it.
 *
 * PE: FUN_004ad960 [LoadUISprites] — subset, cicn 10000-10007 only.
 */
void nov_draw_load_brackets(SDL_Renderer *ren, const nov_store *st)
{
    corner_set_load(ren, st, &g_stellar_corners, 10000, 8);
}

/*
 * The system's stellars, plus the selection's corner brackets. Type or
 * DeadType art is picked by nov_stellar_current_sprite.
 *
 * PE: none — blit only. The stellar display updater FUN_0042cd10 chooses
 * the sprite and its position, and FUN_0042eac0 draws the brackets
 * (docs/re/frame-order.md slot 16).
 */
void draw_stellars(SDL_Renderer *ren,
                          const nov_world *world,
                          float cam_x,
                          float cam_y,
                          int win_w,
                          int win_h,
                          const nov_stellar *selected,
                          const nov_disp *disp)
{
    int i;
    for (i = 0; i < world->stellar_count; i++) {
        const nov_stellar *st = &world->stellars[i];
        int sx;
        int sy;
        int rad;
        int half_w;
        int half_h;
        Uint8 r, g, b;

        if (!st->valid) {
            continue;
        }
        /* Position and frame came from the display pass (PE 0042cd10). */
        if (disp != NULL && !disp[i].visible) {
            continue;
        }
        sx = (disp != NULL) ? disp[i].x + (st->disp_w > 0 ? st->disp_w : 32) / 2
                            : (int)(st->wx - cam_x);
        sy = (disp != NULL) ? disp[i].y + (st->disp_h > 0 ? st->disp_h : 32) / 2
                            : (int)(st->wy - cam_y);
        rad = (int)(st->radius);
        if (rad < 6) {
            rad = 6;
        }
        half_w = st->disp_w > 0 ? st->disp_w / 2 : rad;
        half_h = st->disp_h > 0 ? st->disp_h / 2 : rad;
        /* Cull if far off-screen */
        if (sx + half_w < -80 || sy + half_h < -80 || sx - half_w > win_w + 80 ||
            sy - half_h > win_h + 80) {
            continue;
        }

        /*
         * PE 0042cd10 picks Type or DeadType by the destroyed state; a
         * stellar whose DeadType differs really does change shape while
         * it is rubble.
         */
        {
        int cur_w = 0;
        int cur_h = 0;
        const nov_sprite *cur =
            nov_stellar_current_sprite(st, &cur_w, &cur_h);

        if (cur != NULL && cur->pixels != NULL) {
            int fr = (disp != NULL) ? disp[i].frame : st->frame;
            SDL_Texture *tex;
            if (fr < 0 || fr >= cur->frame_count) {
                fr = 0;
            }
            tex = frame_texture_cached(ren, (nov_sprite *)cur, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = cur_w > 0 ? cur_w : cur->width;
                dst.h = cur_h > 0 ? cur_h : cur->height;
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, tex, NULL, &dst);
            }
        } else {
            /* Fallback if art missing */
            stellar_color(&st->spob, &r, &g, &b);
            SDL_SetRenderDrawColor(ren, r, g, b, 255);
            {
                int body_r = rad / 2;
                if (body_r < 12) {
                    body_r = 12;
                }
                if (body_r > 48) {
                    body_r = 48;
                }
                fill_circle(ren, sx, sy, body_r);
                draw_circle(ren, sx, sy, body_r);
            }
        }
        }

        /*
         * The selected stellar gets the same corner brackets a target
         * ship does — PE 0042eac0, cicn 10000-10007. Blue for an
         * inhabited stellar, green for an uninhabited one (spöb runtime
         * +0x46, which FUN_004b4220 derives from Flags 0x0020).
         *
         * Only the selection is bracketed, as in the original: with
         * nothing selected no stellar is marked at all.
         */
        if (st == selected) {
            int band = (st->spob.flags1 & NOV_SPOB_UNINHABITED) != 0u ? 1 : 0;
            int half = (half_w > half_h ? half_w : half_h) +
                       (int)g_disp.stellar_flash;

            draw_corner_brackets(ren, &g_stellar_corners, band, sx, sy, half);
        }
    }
}



/*
 * Decode one PICT into a texture the caller owns, replacing whatever was
 * in *out_tex. Used for the landing view and other single-image art.
 *
 * PE: FUN_004b9050 [PICT load] — close, the PE keeps a PicHandle and
 * re-draws it through QuickDraw; we decode once to an SDL texture.
 */
int load_landscape_tex(SDL_Renderer *ren,
                              const nov_store *store,
                              nov_i16 pict_id,
                              SDL_Texture **out_tex)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;

    if (out_tex == NULL) {
        return NOV_ERR_ARG;
    }
    if (*out_tex != NULL) {
        SDL_DestroyTexture(*out_tex);
        *out_tex = NULL;
    }
    if (pict_id < 128 || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("pict", &t);
    ref = nov_store_find(store, &t, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    *out_tex = image_texture(ren, &img);
    nov_image_free(&img);
    return *out_tex != NULL ? NOV_OK : NOV_ERR_FORMAT;
}

/*
 * PE main-menu logo/slides: spïn points at a PICT vertical strip
 * (x_tiles=1, y_tiles=N, y_size=frame height). Build one texture per frame.
 *
 * PE: FUN_00474ab0 [sprite-from-PICT loader, Sprite.c:0x2cf] — subset, we
 * cut a 1xN vertical strip; the PE tiles an arbitrary xTiles x yTiles grid
 * and pairs it with a mask PICT.
 */
int load_pict_strip_frames(SDL_Renderer *ren,
                                  const nov_store *store,
                                  nov_i16 pict_id,
                                  int frame_h,
                                  int max_frames,
                                  SDL_Texture **out_tex,
                                  int *out_n,
                                  int *out_fw,
                                  int *out_fh)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;
    int n;
    int i;

    if (out_tex == NULL || out_n == NULL || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    *out_n = 0;
    if (out_fw) {
        *out_fw = 0;
    }
    if (out_fh) {
        *out_fh = 0;
    }
    if (pict_id < 128 || frame_h <= 0 || max_frames <= 0) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("pict", &t);
    ref = nov_store_find(store, &t, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    n = img.height / frame_h;
    if (n < 1) {
        n = 1;
        frame_h = img.height;
    }
    if (n > max_frames) {
        n = max_frames;
    }
    for (i = 0; i < n; i++) {
        nov_image fr;
        int y0 = i * frame_h;
        int row;
        memset(&fr, 0, sizeof(fr));
        fr.width = img.width;
        fr.height = frame_h;
        fr.pixels_size = (size_t)img.width * (size_t)frame_h * 4u;
        fr.pixels = (nov_u8 *)malloc(fr.pixels_size);
        if (fr.pixels == NULL) {
            nov_image_free(&img);
            return NOV_ERR_NOMEM;
        }
        for (row = 0; row < frame_h; row++) {
            memcpy(fr.pixels + (size_t)row * (size_t)img.width * 4u,
                   img.pixels + (size_t)(y0 + row) * (size_t)img.width * 4u,
                   (size_t)img.width * 4u);
        }
        out_tex[i] = image_texture(ren, &fr);
        nov_image_free(&fr);
        if (out_tex[i] == NULL) {
            nov_image_free(&img);
            return NOV_ERR_FORMAT;
        }
    }
    *out_n = n;
    if (out_fw) {
        *out_fw = img.width;
    }
    if (out_fh) {
        *out_fh = frame_h;
    }
    nov_image_free(&img);
    return NOV_OK;
}


/*
 * Pick the nëbu whose map rect contains the current system and upload its
 * art, for draw_nebula's flight backdrop.
 *
 * PE: none — follows draw_nebula: the PE has no in-flight nebula, so it
 * never asks which nebula a system sits in.
 */
void refresh_nebula_tex(SDL_Renderer *ren,
                               const nov_nebu_set *nebulae,
                               const nov_syst *syst,
                               const nov_nebu **active_nebu,
                               SDL_Texture **nebu_tex,
                               int *nebu_w,
                               int *nebu_h)
{
    if (nebu_tex != NULL && *nebu_tex != NULL) {
        SDL_DestroyTexture(*nebu_tex);
        *nebu_tex = NULL;
    }
    if (nebu_w) {
        *nebu_w = 0;
    }
    if (nebu_h) {
        *nebu_h = 0;
    }
    if (active_nebu == NULL || nebulae == NULL || syst == NULL) {
        return;
    }
    *active_nebu = nov_nebu_at(nebulae, syst->galaxy_x, syst->galaxy_y);
    if (*active_nebu != NULL && (*active_nebu)->has_image && ren != NULL) {
        *nebu_tex = image_texture(ren, &(*active_nebu)->image);
        if (*nebu_tex != NULL) {
            if (nebu_w) {
                *nebu_w = (*active_nebu)->image.width;
            }
            if (nebu_h) {
                *nebu_h = (*active_nebu)->image.height;
            }
            printf("System in nebula %d \"%s\" (%dx%d art)\n",
                   (int)(*active_nebu)->id, (*active_nebu)->name,
                   (*active_nebu)->image.width, (*active_nebu)->image.height);
        }
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
}


/*
 * Hollow ring, the PE's system marker (FrameOval over a filled disc).
 *
 * PE: none — stands in for QuickDraw FrameOval; the map's own ring is
 * drawn inline by FUN_004a8100 (docs/re/map.md §3.3).
 */
void draw_ring(SDL_Renderer *ren, int cx, int cy, int r)
{
    int i;

    for (i = 0; i < 720; i++) {
        float a = (float)i * (float)(M_PI / 360.0);
        SDL_RenderDrawPoint(ren, cx + (int)(cosf(a) * (float)r),
                            cy + (int)(sinf(a) * (float)r));
    }
}

/*
 * Target brackets — PE 0042ede0. The art is cicn 10008 + band*4 +
 * corner, and the band is the target's state: 0 attacking you (red),
 * 1 anything else (yellow), 2 your own escorts and their fighters
 * (green), 3 disabled (grey). Colours measured from the shipped art,
 * not from the manual, which calls band 1 blue. Each corner sits just
 * outside the target's bound box, pushed a further `target_flash` px
 * out — the flash starts at 256 when an off-screen target is selected
 * and decays at 60 px/sec, so the brackets converge onto the new lock.
 *
 * PE: FUN_0042ede0 [ship target brackets] — match.
 */
void draw_target_brackets(SDL_Renderer *ren,
                          const nov_store *st,
                          const nov_traffic *traffic,
                          int target,
                          float cam_x,
                          float cam_y,
                          int scale)
{
    static corner_set ship_corners;
    const nov_npc *n;
    int band;
    int half;
    int cx;
    int cy;

    if (ren == NULL || traffic == NULL || target < 0 ||
        target >= NOV_MAX_NPCS) {
        return;
    }
    n = &traffic->npcs[target];
    if (!n->alive) {
        return;
    }
    corner_set_load(ren, st, &ship_corners, 10008, 16);

    if (n->disabled) {
        band = 3;
    } else if (n->role == 1 ||
               (n->parent >= 0 && n->parent < NOV_MAX_NPCS &&
                traffic->npcs[n->parent].role == 1)) {
        band = 2;
    } else if (n->fof == NOV_FOF_HOSTILE &&
               n->ai_order == NOV_AIO_FIGHTSH) {
        /*
         * The PE's red test is 0040f6d0 — the ship is CURRENTLY coming
         * for you or an escort, timers run and AI state permitting —
         * not mere government hostility. Our per-ship model has no
         * live target links, so "hostile and in the fight order"
         * stands in: a hostile ship minding its own business brackets
         * yellow.
         */
        band = 0;
    } else {
        band = 1;
    }

    cx = (int)(n->body.x - cam_x);
    cy = (int)(n->body.y - cam_y);
    {
        int w = n->sprite.width * scale;
        int h = n->sprite.height * scale;

        /* PE half-extent: max(w,h) >> 1, no rounding up. */
        half = ((w > h ? w : h) >> 1) + (int)g_disp.target_flash;
    }
    draw_corner_brackets(ren, &ship_corners, band, cx, cy, half);
}
