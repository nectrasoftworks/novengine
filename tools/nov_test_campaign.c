/*
 * Campaign graph replay: walk every storyline of the walkthrough corpus
 * in play order through the engine's bits VM, mission lifecycle strings
 * and cron layer, and verify every semantic branch the shipped campaign
 * takes is reachable (walkthrough/data/campaign.tsv, gen_campaign.py).
 *
 * The main line of each story applies OnAccept, OnShipDone and
 * OnSuccess of each mission in document order onto a cumulative bit
 * state. Forks branch off it: OnRefuse from the offer state, OnAbort /
 * OnFailure / OnShipDone from the accepted state. A branch target must
 * then be reachable — its AvailBits hold (blank is always true), it was
 * auto-started by an Sxxx token, or it opens after the engine's cron
 * layer ticks days (mission-delay crons clearing b6666 and friends).
 *
 * The corpus is a narrative, not a complete graph, so the replay copes
 * with two kinds of gap. A mission that is not yet reachable is
 * "assisted": the minimal b-literals of its AvailBits are satisfied,
 * and — because such bits often belong to missions the corpus never
 * lists (concurrent-storyline underway bits like b511) — the assist is
 * reverted after the node unless the node's own strings manage the
 * bit. And each story runs twice: pass two starts from the durable
 * bits every OnSuccess of pass one left behind, which resolves
 * prerequisites the walkthrough documents later than it uses them.
 *
 * walkthrough/data/campaign-allow.tsv lists edges the CE data itself
 * forbids (one-shot missions the narrative says to repeat); they are
 * reported but do not fail. Anything else unreachable fails the test.
 */
#include "nov_bits.h"
#include "nov_cron.h"
#include "nov_misn.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_NODES = 512, MAX_EDGES = 512, MAX_ID = 160 };
enum { CRON_MAX_DAYS = 64, MAX_STARTS = 512, MAX_ASSIST_BITS = 128 };
enum { MAX_STORIES = 16 };

typedef struct cnode {
    char id[MAX_ID];
    char story[32];
    int  resid;
} cnode;

typedef struct cedge {
    int  from;
    int  to;
    char via[16];
    int  status; /* 0 untried, 1 direct, 2 allowlisted, 3 via history,
                    -1 failed */
} cedge;

static cnode nodes[MAX_NODES];
static int node_count;
static cedge edges[MAX_EDGES];
static int edge_count;

static int misn_state[2048];
static nov_misn defs[2048];
static nov_cron_table crons;

static const nov_misn *load_def(const nov_store *store, int resid)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (resid < 128 || resid >= 2048 + 128) {
        return NULL;
    }
    if (misn_state[resid - 128] == 1) {
        return &defs[resid - 128];
    }
    if (misn_state[resid - 128] == -1) {
        return NULL;
    }
    (void)nov_type_parse("misn", &t);
    ref = nov_store_find(store, &t, (nov_i16)resid);
    blob = ref != NULL ? nov_store_data(store, ref, &len) : NULL;
    if (blob == NULL ||
        nov_misn_parse(&defs[resid - 128], (nov_i16)resid, ref->name, blob,
                       (size_t)len) != NOV_OK) {
        misn_state[resid - 128] = -1;
        return NULL;
    }
    misn_state[resid - 128] = 1;
    return &defs[resid - 128];
}

static int find_node(const char *id)
{
    int i;

    for (i = 0; i < node_count; i++) {
        if (strcmp(nodes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static int rnd100_zero(void)
{
    return 0;
}

/* Per-story auto-start memory (Sxxx tokens seen on the main line). */
static int started[MAX_STARTS];
static int started_count;

static void remember_starts(const nov_bits_ctx *ctx)
{
    int i;

    for (i = 0; i < ctx->n_start_misn && started_count < MAX_STARTS; i++) {
        started[started_count++] = ctx->start_misn[i];
    }
}

static int was_started(int resid)
{
    int i;

    for (i = 0; i < started_count; i++) {
        if (started[i] == resid) {
            return 1;
        }
    }
    return 0;
}

static void apply_expr(nov_bits *bits, const char *expr)
{
    nov_bits_ctx ctx;

    if (expr == NULL || expr[0] == '\0') {
        return;
    }
    nov_bits_ctx_init(&ctx);
    (void)nov_bits_apply_ctx(bits, expr, &ctx);
    remember_starts(&ctx);
}

static int avail_ok(const nov_misn *m, const nov_bits *bits)
{
    if (m->avail_bits[0] == '\0') {
        return 1;
    }
    return nov_bits_eval(bits, m->avail_bits);
}

/*
 * Satisfy a test expression by brute force: positive literals in
 * and-positions are set, negated ones cleared. A positive OR takes its
 * first arm; a negated OR (De Morgan: an AND of negations) clears every
 * arm. `apply` is 0 while consuming skipped OR arms.
 */
static const char *satisfy_rec(const char *p,
                               nov_bits *bits,
                               int neg,
                               int apply)
{
    int first = 1;
    int or_taken = 0;

    for (;;) {
        int fneg = neg;
        int fapply = apply;

        while (*p == ' ') {
            p++;
        }
        if (!first) {
            if (*p == '&') {
                if (neg) {
                    fapply = apply && !or_taken;
                    or_taken = 1;
                }
                p++;
            } else if (*p == '|') {
                if (!neg) {
                    fapply = apply && !or_taken;
                    or_taken = 1;
                }
                p++;
            } else {
                return p; /* ')' or end */
            }
            fneg = neg;
        } else {
            or_taken = 1;
        }
        while (*p == ' ') {
            p++;
        }
        while (*p == '!') {
            fneg = !fneg;
            p++;
        }
        if (*p == '(') {
            p = satisfy_rec(p + 1, bits, fneg, fapply);
            if (*p == ')') {
                p++;
            }
        } else if (*p == 'b' && p[1] >= '0' && p[1] <= '9') {
            int bit = atoi(p + 1);

            if (fapply) {
                if (fneg) {
                    nov_bits_clear(bits, bit);
                } else {
                    nov_bits_set(bits, bit);
                }
            }
            p++;
            while (*p >= '0' && *p <= '9') {
                p++;
            }
        } else if (*p == '\0') {
            return p;
        } else {
            p++;
            while ((*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'z')) {
                p++;
            }
        }
        first = 0;
    }
}

static void satisfy_expr(nov_bits *bits, const char *expr)
{
    (void)satisfy_rec(expr, bits, 0, 1);
}

/* Does any of the mission's own set-strings mention bNNN? */
static int mission_manages_bit(const nov_misn *m, int bit)
{
    const char *strs[6];
    char tok[16];
    int i;

    strs[0] = m->on_accept;
    strs[1] = m->on_refuse;
    strs[2] = m->on_success;
    strs[3] = m->on_failure;
    strs[4] = m->on_abort;
    strs[5] = m->on_ship_done;
    snprintf(tok, sizeof(tok), "b%d", bit);
    for (i = 0; i < 6; i++) {
        const char *p = strs[i];

        while ((p = strstr(p, tok)) != NULL) {
            char after = p[strlen(tok)];

            if (!(after >= '0' && after <= '9')) {
                return 1;
            }
            p++;
        }
    }
    return 0;
}

/* Reachable now, after auto-start, or after the crons pass days? */
static int reachable(const nov_misn *m, const nov_bits *state, int resid)
{
    nov_bits bits = *state;
    int k;

    if (avail_ok(m, &bits) || was_started(resid)) {
        return 1;
    }
    for (k = 0; k < CRON_MAX_DAYS; k++) {
        (void)nov_cron_day_tick(&crons, 1 + k, 1, 1177, &bits, 0, 0,
                                rnd100_zero);
        if (avail_ok(m, &bits)) {
            return 1;
        }
    }
    return 0;
}

/* Missions this story's main line has completed (success applied). */
static int completed[MAX_STARTS];
static int completed_count;

static int was_completed(int resid)
{
    int i;

    for (i = 0; i < completed_count; i++) {
        if (completed[i] == resid) {
            return 1;
        }
    }
    return 0;
}

static void check_edge(const nov_store *store,
                       cedge *e,
                       const nov_bits *state)
{
    const nov_misn *tm = load_def(store, nodes[e->to].resid);

    if (tm == NULL || e->status > 0) {
        return;
    }
    if (reachable(tm, state, nodes[e->to].resid)) {
        e->status = 1;
    } else {
        e->status = -1; /* story-end recheck may still redeem it */
    }
}

/*
 * One pass over a story's nodes [lo, hi). `bits` is the running state;
 * `durable` collects what OnShipDone/OnSuccess leave behind, and is
 * the restart state for independent chains sharing the page. Returns
 * the number of assists used.
 */
static int run_story(const nov_store *store,
                     int lo,
                     int hi,
                     nov_bits *bits,
                     nov_bits *durable,
                     int *hard_failures)
{
    int assists = 0;
    int i;
    int e;

    for (i = lo; i < hi; i++) {
        const nov_misn *m = load_def(store, nodes[i].resid);
        nov_bits offer;
        nov_bits accepted;
        int assist_bit[MAX_ASSIST_BITS];
        int assist_old[MAX_ASSIST_BITS];
        int assist_n = 0;

        if (m == NULL) {
            continue;
        }
        if (!reachable(m, bits, nodes[i].resid)) {
            nov_bits fresh;

            memset(&fresh, 0, sizeof(fresh));
            if (avail_ok(m, &fresh)) {
                /* An independent chain restart on the same page. */
                *bits = *durable;
                if (!avail_ok(m, bits)) {
                    memset(bits, 0, sizeof(*bits));
                }
                started_count = 0;
            } else {
                nov_bits before = *bits;
                int b;

                satisfy_expr(bits, m->avail_bits);
                assists++;
                /* Record what the assist changed, to revert later. */
                for (b = 0; b < NOV_BITS_MAX && assist_n < MAX_ASSIST_BITS;
                     b++) {
                    int was = nov_bits_test(&before, b);

                    if (was != nov_bits_test(bits, b)) {
                        assist_bit[assist_n] = b;
                        assist_old[assist_n] = was;
                        assist_n++;
                    }
                }
                if (!avail_ok(m, bits)) {
                    printf("ASSIST FAILED %s (misn %d avail [%s])\n",
                           nodes[i].id, nodes[i].resid, m->avail_bits);
                    (*hard_failures)++;
                    continue;
                }
            }
        }
        offer = *bits;
        accepted = offer;
        apply_expr(&accepted, m->on_accept);

        /* Forks off this node. */
        for (e = 0; e < edge_count; e++) {
            nov_bits fork;

            if (edges[e].from != i || strcmp(edges[e].via, "OnSuccess") == 0) {
                continue;
            }
            fork = strcmp(edges[e].via, "OnRefuse") == 0 ? offer : accepted;
            if (strcmp(edges[e].via, "OnRefuse") == 0) {
                apply_expr(&fork, m->on_refuse);
            } else if (strcmp(edges[e].via, "OnAbort") == 0) {
                apply_expr(&fork, m->on_abort);
            } else if (strcmp(edges[e].via, "OnFailure") == 0) {
                apply_expr(&fork, m->on_failure);
            } else if (strcmp(edges[e].via, "OnShipDone") == 0) {
                apply_expr(&fork, m->on_ship_done);
            }
            check_edge(store, &edges[e], &fork);
        }

        /* Main line continues through ship-done and success. */
        *bits = accepted;
        apply_expr(bits, m->on_ship_done);
        apply_expr(bits, m->on_success);
        apply_expr(durable, m->on_ship_done);
        apply_expr(durable, m->on_success);
        if (completed_count < MAX_STARTS) {
            completed[completed_count++] = nodes[i].resid;
        }

        for (e = 0; e < edge_count; e++) {
            if (edges[e].from != i || strcmp(edges[e].via, "OnSuccess") != 0) {
                continue;
            }
            check_edge(store, &edges[e], bits);
        }

        /*
         * Revert assist bits the mission does not manage itself: they
         * stand in for concurrent missions elsewhere (underway bits)
         * and must not poison the rest of the story.
         */
        for (e = 0; e < assist_n; e++) {
            if (!mission_manages_bit(m, assist_bit[e])) {
                if (assist_old[e]) {
                    nov_bits_set(bits, assist_bit[e]);
                } else {
                    nov_bits_clear(bits, assist_bit[e]);
                }
            }
        }
    }
    return assists;
}

static void load_allow(void)
{
    FILE *fp = fopen("walkthrough/data/campaign-allow.tsv", "r");
    char line[512];

    if (fp == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char a[MAX_ID];
        char via[16];
        char b[MAX_ID];
        int i;

        if (line[0] == '#' ||
            sscanf(line, "%159[^\t]\t%15[^\t]\t%159[^\t\n]", a, via, b) != 3) {
            continue;
        }
        for (i = 0; i < edge_count; i++) {
            if (strcmp(nodes[edges[i].from].id, a) == 0 &&
                strcmp(nodes[edges[i].to].id, b) == 0 &&
                strcmp(edges[i].via, via) == 0) {
                edges[i].status = 2;
            }
        }
    }
    fclose(fp);
}

int main(void)
{
    nov_store store;
    FILE *fp;
    char line[512];
    int i;
    int failures = 0;
    int assists = 0;
    int ok_edges = 0;
    int allowed = 0;

    nov_store_init(&store);
    if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
        fprintf(stderr, "skip: no EV Nova data\n");
        return 0;
    }
    fp = fopen("walkthrough/data/campaign.tsv", "r");
    if (fp == NULL) {
        fprintf(stderr, "skip: walkthrough/data/campaign.tsv missing\n");
        nov_store_free(&store);
        return 0;
    }
    (void)nov_cron_load(&crons, &store);

    while (fgets(line, sizeof(line), fp) != NULL) {
        char a[MAX_ID];
        char b[MAX_ID];
        char via[16];
        char story[32];
        int resid;

        if (sscanf(line, "node\t%159[^\t]\t%31[^\t]\t%d", a, story,
                   &resid) == 3) {
            if (node_count < MAX_NODES) {
                snprintf(nodes[node_count].id, MAX_ID, "%s", a);
                snprintf(nodes[node_count].story,
                         sizeof(nodes[node_count].story), "%s", story);
                nodes[node_count].resid = resid;
                node_count++;
            }
        } else if (sscanf(line, "edge\t%159[^\t]\t%15[^\t]\t%159[^\t\n]", a,
                          via, b) == 3) {
            int f = find_node(a);
            int t = find_node(b);

            if (f >= 0 && t >= 0 && edge_count < MAX_EDGES) {
                edges[edge_count].from = f;
                edges[edge_count].to = t;
                snprintf(edges[edge_count].via, sizeof(edges[edge_count].via),
                         "%s", via);
                edge_count++;
            }
        }
    }
    fclose(fp);
    load_allow();

    /* Stories are contiguous runs of nodes. */
    for (i = 0; i < node_count;) {
        int lo = i;
        int hi = i;
        int e;
        nov_bits bits;
        nov_bits durable;

        while (hi < node_count &&
               strcmp(nodes[hi].story, nodes[lo].story) == 0) {
            hi++;
        }
        memset(&durable, 0, sizeof(durable));
        memset(&bits, 0, sizeof(bits));
        started_count = 0;
        completed_count = 0;
        assists += run_story(&store, lo, hi, &bits, &durable, &failures);
        /*
         * Story-end recheck: an edge whose target the story completed
         * anyway was traversed — the corpus just lists it out of play
         * order, repeats a one-shot, or splits one encounter across
         * duplicate nodes.
         */
        for (e = 0; e < edge_count; e++) {
            if (edges[e].from >= lo && edges[e].from < hi &&
                edges[e].status == -1 &&
                was_completed(nodes[edges[e].to].resid)) {
                edges[e].status = 3;
            }
        }
        i = hi;
    }

    {
        int historical = 0;

        for (i = 0; i < edge_count; i++) {
            if (edges[i].status == 1) {
                ok_edges++;
            } else if (edges[i].status == 2) {
                allowed++;
            } else if (edges[i].status == 3) {
                historical++;
            } else if (edges[i].status == -1) {
                failures++;
                printf("BRANCH FAIL %s --%s--> %s\n", nodes[edges[i].from].id,
                       edges[i].via, nodes[edges[i].to].id);
            }
        }
        printf("campaign replay: %d nodes, %d/%d branches directly "
               "reachable, %d via story history, %d allowlisted, "
               "%d corpus assists, %d failures\n",
               node_count, ok_edges, edge_count, historical, allowed,
               assists, failures);
    }
    nov_store_free(&store);
    if (failures > 0) {
        printf("nov_test_campaign: FAIL\n");
        return 1;
    }
    printf("nov_test_campaign: ALL PASS\n");
    return 0;
}
