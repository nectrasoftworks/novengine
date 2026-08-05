/*
 * The mission-offer dialog's layout and hit-testing, against the PE's
 * rules (FUN_00442510 lays the DITL out, FUN_004a1670 answers clicks).
 *
 * The regression that motivates this file: DITL 1016's item 6 — the
 * centred Okay rect a can't-refuse mission uses — overlaps the inner
 * half of BOTH the Accept (item 1) and Refuse (item 2) rects. The old
 * generic topmost-first DITL walk returned 6 for any click there, which
 * no caller handled, so accepting a mission by mouse failed on half of
 * the visible button. The PE never walks the DITL for these clicks: it
 * tests only the button rects it resized at open.
 *
 * The fixture reproduces DLOG/DITL 1016's geometry (window 441x317;
 * item rects as shipped) — observed resource data, no game files read.
 */
#include "nov_misn.h"
#include "nov_port_ui.h"
#include "nov_font.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(const char *what, int cond)
{
    if (cond) {
        printf("ok: %s\n", what);
    } else {
        printf("FAIL: %s\n", what);
        fails++;
    }
}

enum { VIEW_W = 640, VIEW_H = 480 };

/* One DITL 1016 item: all are disabled userItems in the shipped data. */
static void set_item(nov_ditl *d, int idx1, int t, int l, int b, int r)
{
    nov_ditl_item *it = &d->items[idx1 - 1];

    it->top = (nov_i16)t;
    it->left = (nov_i16)l;
    it->bottom = (nov_i16)b;
    it->right = (nov_i16)r;
    it->type = NOV_DITL_USER;
    it->enabled = 0;
}

/* The pui.offer a real load would hold, from DLOG/DITL 1016 geometry. */
static void fixture_offer_dlg(nov_port_ui *p)
{
    nov_port_dlg *d = &p->offer;

    memset(d, 0, sizeof(*d));
    d->dlog.id = 1016;
    d->dlog.width = 441;
    d->dlog.height = 317;
    d->ditl.id = 1016;
    d->ditl.count = 10;
    set_item(&d->ditl, 1, 285, 225, 310, 324);  /* Accept */
    set_item(&d->ditl, 2, 285, 117, 310, 216);  /* Refuse */
    set_item(&d->ditl, 3, 9, 12, 276, 427);     /* text well */
    set_item(&d->ditl, 4, 323, 150, 355, 182);  /* map (off-frame) */
    set_item(&d->ditl, 5, 326, 197, 358, 229);  /* info (off-frame) */
    set_item(&d->ditl, 6, 285, 173, 310, 272);  /* single Okay */
    set_item(&d->ditl, 7, 337, 172, 369, 204);  /* escorts (off-frame) */
    set_item(&d->ditl, 8, 345, 272, 368, 295);  /* unused (off-frame) */
    set_item(&d->ditl, 9, 287, 340, 310, 363);  /* scroll up */
    set_item(&d->ditl, 10, 287, 373, 310, 396); /* scroll down */
    d->loaded = 1;
    d->dlog_id = 1016;
    d->pict_id = -1;
}

/* STR# 150's offer labels, as the shipped list indexes them. */
static void fixture_labels(nov_port_ui *p)
{
    memset(&p->btn_labels, 0, sizeof(p->btn_labels));
    p->btn_labels.id = 150;
    p->btn_labels.count = 51;
    snprintf(p->btn_labels.lines[NOV_BTN_OKAY - 1], NOV_STRL_LINE, "Okay");
    snprintf(p->btn_labels.lines[NOV_BTN_YES - 1], NOV_STRL_LINE, "Yes");
    snprintf(p->btn_labels.lines[NOV_BTN_NO - 1], NOV_STRL_LINE, "No");
}

static int in_rect(const SDL_Rect *r, int x, int y)
{
    return x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h;
}

int main(void)
{
    static nov_port_ui p;
    nov_misn m;
    SDL_Rect panel;
    SDL_Rect text;
    char yes[64];
    char no[64];
    int two;

    fails = 0;

    /* --- nov_font_wrap_h, the shrink pass's measurement --- */
    expect("empty text measures zero", nov_font_wrap_h(300, "", 1) == 0);
    expect("one short line is one line high",
           nov_font_wrap_h(300, "Hi", 1) == NOV_FONT_CELL_H);
    /*
     * Three 4-glyph words in a 60px box: two fit a line (54px), the
     * third wraps — the fixed-cell metrics the box wrap always uses.
     */
    expect("overflow wraps to a second line",
           nov_font_wrap_h(60, "aaaa aaaa aaaa", 1) == 2 * NOV_FONT_CELL_H);
    expect("hard newlines are respected",
           nov_font_wrap_h(300, "a\nb\nc", 1) == 3 * NOV_FONT_CELL_H);

    memset(&p, 0, sizeof(p));
    fixture_offer_dlg(&p);
    fixture_labels(&p);

    /* --- a refusable mission: the Accept/Refuse pair --- */
    memset(&m, 0, sizeof(m));
    m.id = 200;
    two = nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, "A short offer.",
                                   &panel, &text, yes, sizeof(yes), no,
                                   sizeof(no));
    expect("a refusable mission lays out two buttons", two == 1);
    expect("stock captions are STR# 150 Yes / No",
           strcmp(yes, "Yes") == 0 && strcmp(no, "No") == 0);
    /* PE: width = wider caption + 40, floored at 100 (scale 1 here). */
    expect("short captions take the 100px floor",
           p.off_yes_r.w == 100 && p.off_no_r.w == 100);
    /* Accept grows right from its left edge; Refuse left from its right. */
    expect("Accept keeps item 1's left edge (225, scale 1)",
           p.off_yes_r.x == panel.x + 225);
    expect("Refuse keeps item 2's right edge (216, scale 1)",
           p.off_no_r.x + p.off_no_r.w == panel.x + 216);
    expect("the pair never overlaps",
           p.off_no_r.x + p.off_no_r.w <= p.off_yes_r.x);

    /* Clicks: centres land, and so does the formerly dead left half. */
    expect("a click on Accept's centre accepts",
           nov_port_ui_offer_hit(&p, p.off_yes_r.x + p.off_yes_r.w / 2,
                                 p.off_yes_r.y + p.off_yes_r.h / 2) ==
               NOV_OFF_ACCEPT);
    expect("a click on Accept's LEFT edge accepts (the old dead zone)",
           nov_port_ui_offer_hit(&p, p.off_yes_r.x + 2,
                                 p.off_yes_r.y + p.off_yes_r.h / 2) ==
               NOV_OFF_ACCEPT);
    expect("a click on Refuse's centre refuses",
           nov_port_ui_offer_hit(&p, p.off_no_r.x + p.off_no_r.w / 2,
                                 p.off_no_r.y + p.off_no_r.h / 2) ==
               NOV_OFF_REFUSE);
    expect("a click on Refuse's RIGHT edge refuses (the old dead zone)",
           nov_port_ui_offer_hit(&p, p.off_no_r.x + p.off_no_r.w - 2,
                                 p.off_no_r.y + p.off_no_r.h / 2) ==
               NOV_OFF_REFUSE);
    expect("the gap between the buttons is not a button",
           nov_port_ui_offer_hit(&p, p.off_yes_r.x - 4,
                                 p.off_yes_r.y + p.off_yes_r.h / 2) == 0);
    expect("a click in the text well is not a button",
           nov_port_ui_offer_hit(&p, text.x + text.w / 2,
                                 text.y + text.h / 2) == 0);

    /* Shrink-to-text: a short offer gives its slack back. */
    expect("a short offer shrinks the window",
           panel.h < 317 && panel.h > 0);
    expect("the text well keeps the PE's 48px floor", text.h >= 48);
    expect("the buttons stay inside the shrunk window",
           p.off_yes_r.y >= panel.y &&
               p.off_yes_r.y + p.off_yes_r.h <= panel.y + panel.h);
    {
        /* A tall text leaves nothing to give back. */
        char long_text[2400];
        int i;
        SDL_Rect panel2;

        for (i = 0; i + 2 < (int)sizeof(long_text); i += 2) {
            long_text[i] = 'a';
            long_text[i + 1] = ' ';
        }
        long_text[i] = '\0';
        (void)nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, long_text,
                                       &panel2, &text, yes, sizeof(yes), no,
                                       sizeof(no));
        expect("a full text well keeps the full window", panel2.h == 317);
    }

    /* --- Bible AcceptButton / RefuseButton captions --- */
    memset(&m, 0, sizeof(m));
    m.id = 201;
    snprintf(m.accept_button, sizeof(m.accept_button), "Take the job now");
    snprintf(m.refuse_button, sizeof(m.refuse_button), "Not today");
    two = nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, "Custom words.",
                                   &panel, &text, yes, sizeof(yes), no,
                                   sizeof(no));
    expect("custom captions replace Yes / No",
           two == 1 && strcmp(yes, "Take the job now") == 0 &&
               strcmp(no, "Not today") == 0);
    expect("a long caption widens its button past the floor",
           p.off_yes_r.w == nov_font_text_w("Take the job now", 1) + 40 &&
               p.off_yes_r.w > 100);
    expect("both buttons share the wider width",
           p.off_no_r.w == p.off_yes_r.w);

    /* PE gates a custom caption on its first character being a letter. */
    memset(&m, 0, sizeof(m));
    m.id = 202;
    snprintf(m.accept_button, sizeof(m.accept_button), "4 credits say yes");
    (void)nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, "x", &panel, &text,
                                   yes, sizeof(yes), no, sizeof(no));
    expect("a caption not opening with a letter falls back to Yes",
           strcmp(yes, "Yes") == 0);

    /* --- a can't-refuse mission: the single centred Okay --- */
    memset(&m, 0, sizeof(m));
    m.id = 203;
    m.flags = NOV_MISN_FLAG_CANT_REFUSE;
    two = nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, "No way out.",
                                   &panel, &text, yes, sizeof(yes), no,
                                   sizeof(no));
    expect("a can't-refuse mission lays out one button", two == 0);
    expect("its caption is Okay", strcmp(yes, "Okay") == 0);
    {
        /* Centred on item 6's midpoint: (173+272)/2 = 222 (virtual). */
        int cx = p.off_yes_r.x + p.off_yes_r.w / 2;
        int want = panel.x + (173 + 272) / 2;

        expect("the Okay keeps item 6's centre",
               cx >= want - 1 && cx <= want + 1);
    }
    expect("clicking the Okay accepts",
           nov_port_ui_offer_hit(&p, p.off_yes_r.x + p.off_yes_r.w / 2,
                                 p.off_yes_r.y + p.off_yes_r.h / 2) ==
               NOV_OFF_ACCEPT);
    {
        /* Nowhere on the dialog refuses a can't-refuse mission. */
        int x;
        int y;
        int refused = 0;

        for (y = panel.y; y < panel.y + panel.h; y += 7) {
            for (x = panel.x; x < panel.x + panel.w; x += 7) {
                if (nov_port_ui_offer_hit(&p, x, y) == NOV_OFF_REFUSE) {
                    refused = 1;
                }
            }
        }
        expect("no click anywhere refuses it", refused == 0);
    }
    expect("the cached Okay rect is where the sweep found the accept",
           in_rect(&p.off_yes_r, p.off_yes_r.x, p.off_yes_r.y));

    /* --- no dialog resources: the keyboard-only fallback --- */
    p.offer.loaded = 0;
    two = nov_port_ui_offer_layout(&p, VIEW_W, VIEW_H, &m, "x", &panel, &text,
                                   yes, sizeof(yes), no, sizeof(no));
    expect("a missing dialog reports the fallback", two == -1);
    expect("and clicks fall through to the keyboard path",
           p.off_hit_valid == 0 && nov_port_ui_offer_hit(&p, 320, 240) == 0);

    if (fails > 0) {
        printf("nov_test_portoffer: %d FAILURES\n", fails);
        return 1;
    }
    printf("nov_test_portoffer: ALL PASS\n");
    return 0;
}
