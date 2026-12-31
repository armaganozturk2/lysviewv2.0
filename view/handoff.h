/* Added 2026-12-31 for Lysview D05. The worker records a display interruption
 * and its return. Only the UI may decide to act on that record. Times are
 * unsigned milliseconds and all intervals here are short relative to wrap. */
#pragma once

enum { HV_NONE, HV_BUSY, HV_PENDING, HV_BACK, HV_INVALID };
enum { HV_GRACE = 180, HV_FRESH = 60, HV_QUIET = 1000, HV_NOTIFY = 3000 };
typedef struct { unsigned mode, epoch, sampled, busy_start, busy_at, back_at; } HvEvent;
typedef struct { unsigned serial; HvEvent data; } HvBox;
typedef struct { unsigned armed, at; } HvGrace;

static inline int hv_grace(HvGrace *g, unsigned now, int arm)
{
  if (arm) { g->armed = 1; g->at = now; }
  if (now - g->at > HV_GRACE) g->armed = 0;
  return g->armed != 0;
}

/* An invalid observation breaks continuity. A return needs a preceding
 * interruption, even when both fit between consecutive UI heartbeats. */
static inline void hv_update(HvEvent *e, unsigned now, unsigned mode)
{
  e->sampled = now;
  if (mode == HV_INVALID) {
    if (e->mode != HV_INVALID) ++e->epoch;
    e->mode = HV_INVALID;
    return;
  }
  if (mode == HV_BUSY) {
    if (e->mode != HV_BUSY) e->busy_start = now;
    e->busy_at = now;
    e->mode = HV_BUSY;
    return;
  }
  if (mode == HV_NONE || e->mode == HV_NONE || e->mode == HV_INVALID) {
    e->mode = HV_NONE;
    return;
  }
  if (mode == HV_BACK && e->mode != HV_BACK) e->back_at = now;
  e->mode = mode;
}

/* One writer. An odd serial or a changed serial means a concurrent update.
 * Readers skip the sample instead of spinning on the UI thread. All data
 * words are atomic too, including those read during a rejected sample. */
#define HV_GET(x) __atomic_load_n(&(x), __ATOMIC_SEQ_CST)
#define HV_PUT(x, v) __atomic_store_n(&(x), (v), __ATOMIC_SEQ_CST)
static inline void hv_send(HvBox *b, const HvEvent *e)
{
  unsigned n = HV_GET(b->serial);
  HV_PUT(b->serial, n + 1u);
  HV_PUT(b->data.mode, e->mode);
  HV_PUT(b->data.epoch, e->epoch);
  HV_PUT(b->data.sampled, e->sampled);
  HV_PUT(b->data.busy_start, e->busy_start);
  HV_PUT(b->data.busy_at, e->busy_at);
  HV_PUT(b->data.back_at, e->back_at);
  HV_PUT(b->serial, n + 2u);
}

static inline int hv_recv(const HvBox *b, HvEvent *e)
{
  unsigned n = HV_GET(b->serial);
  if (n & 1u) return 0;
  e->mode = HV_GET(b->data.mode);
  e->epoch = HV_GET(b->data.epoch);
  e->sampled = HV_GET(b->data.sampled);
  e->busy_start = HV_GET(b->data.busy_start);
  e->busy_at = HV_GET(b->data.busy_at);
  e->back_at = HV_GET(b->data.back_at);
  return HV_GET(b->serial) == n;
}
#undef HV_GET
#undef HV_PUT

/* A collapse arms observation. Send at most one request for that exit.
 * open is 0 when idle, 1 while waiting for an overlay and 2 once matched. */
typedef struct { unsigned open, at, epoch, requested, request_at; } HvUi;
static inline void hv_arm(HvUi *u, const HvEvent *e, unsigned now, int playing)
{
  u->open = playing && e->mode != HV_INVALID;
  u->at = now;
  u->epoch = e->epoch;
  u->requested = 0;
}

enum { HV_WAIT, HV_ASK, HV_SHOW };
static inline int hv_step(HvUi *u, const HvEvent *e, unsigned now, int layout, int changing, int blocked)
{
  if (!u->open) return HV_WAIT;
  if (e->mode == HV_INVALID || e->epoch != u->epoch || (u->requested && now - u->request_at > HV_NOTIFY)) {
    u->open = 0;
    return HV_WAIT;
  }
  if (e->mode == HV_NONE) {
    if (now - u->at > HV_GRACE + 250u) u->open = 0;
    return HV_WAIT;
  }
  /* Accept only an interval overlapping the exit or starting shortly
   * afterwards. A later unrelated overlay must not undo a user's Home. */
  if (e->mode == HV_BUSY || e->mode == HV_PENDING || e->mode == HV_BACK) {
    if (u->open == 1 && ((int)(e->busy_start - u->at) > HV_GRACE ||
                         (int)(u->at - e->busy_at) > HV_FRESH ||
                         (e->mode == HV_BACK && (int)(u->at - e->back_at) > 0))) {
      u->open = 0;
      return HV_WAIT;
    }
    u->open = 2;
  }
  if (e->mode != HV_BACK || now - e->sampled > HV_FRESH || changing || blocked) return HV_WAIT;
  if (now - e->back_at > HV_QUIET + HV_NOTIFY) { u->open = 0; return HV_WAIT; }
  if (layout == 4) { u->open = 0; return HV_SHOW; }
  if ((layout == 2 || layout == 3) && !u->requested && now - e->back_at >= HV_QUIET) {
    u->requested = 1;
    u->request_at = now;
    return HV_ASK;
  }
  return HV_WAIT;
}

#ifdef __cplusplus
extern "C" {
#endif
int carplay_handoff(HvEvent *out);
int carplay_confirm(const HvEvent *expected);
#ifdef __cplusplus
}
#endif
