// Virtual clock and state for the production worker. A successful mock
// owner change does not imply that the head unit would grant a window.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "handoff.h"
#include "status.inc"

typedef uint32_t u32, DWORD;
enum { STATUS=7, SETTLE_MS=60000, ALL=0, LINK_NONE=0, LINK_READY=1, LINK_PHONE=2, LINK_CLOSED=-1 };
enum { LIVE_NO_DECODER=-4, LIVE_NO_PICTURE, LIVE_NO_ANSWER, LIVE_NO_RING, LIVE_NO, LIVE_ASKED, LIVE_YES };
static struct { u32 settings,told,screen,input,session,status,owner,stream; } is;
static struct { u32 pictures; } count;
static u32 trying, said, video_pictures, area_was[4], dipo_id;
static int ending, wanted, full, carplay_size, carplay_live, carplay_link, carplay_busy, calls, taken, player_gets, holds;
static int need_key, lost, video_failed, carplay_w, carplay_x, carplay_y, carplay_h, dipo;
#define LOG(...) ((void)0)
#define LOGD(...) ((void)0)
#define LOGE(...) ((void)0)
#define touch_stack(n) ((void)0)
#define DeleteFileW(n) ((void)0)
#define set_told(n) ((void)0)
#define set_settings(n) ((void)0)
#define map_gone() ((void)0)
#define programs() 1
#define open_process(...) 1
#define known() LINK_READY
#define map_beat(...) ((void)0)
#define speed(n) ((void)0)
#define open_ring() 1
#define place_touches(a) ((void)0)
#define say(n) 0
#define wait_status(n) 0

enum { NORMAL, HOME, HOLD, SECOND_CAMERA, STALL, PHONE_BACK, CONFLICT, LOST_LINK,
       LOST_PROCESS, FAIL_HINT, FAIL_WRITE, NO_READBACK, NO_STREAM, REPEAT };
static int scenario, attempts, takes, confirmed;
static u32 base, age, warmup, collapse, overlay, back, status, owner, cycle;

static void give_back(void) { taken=0; }
static void end_live(int v) { give_back(); carplay_live=v; }
static void read_ring(u32 now)
{
  if (taken && is.stream) { ++video_pictures; ++count.pictures; need_key=0; }
}
static int take(void)
{
  assert(status==SAID_MEDIA);
  ++takes; taken=1; said=is.status; owner=OWNER_PHONE;
  return 1;
}
static void Sleep(u32 dt)
{
  if (warmup) { assert(dt==4); warmup-=dt; return; }
  HvEvent e;
  assert(carplay_handoff(&e));
  if (e.mode==HV_BACK) {
    assert(is.status==SAID_CARPLAY && is.owner==OWNER_PHONE && is.stream);
    confirmed=1;
  }
  if (age==160 && (scenario==STALL || scenario==PHONE_BACK)) dt=36;
  age+=dt;
  if (age>=(scenario==REPEAT ? 2000120 : 460)) ending=1;
}
static u32 GetTickCount(void)
{
  u32 previous=status;
  cycle=(scenario==REPEAT && age>=120) ? 120+(age-120)%200 : age;
  status=cycle<120 ? SAID_MEDIA : cycle<back ? overlay : SAID_CARPLAY;
  if (scenario==HOME) status=SAID_MEDIA;
  if ((scenario==HOLD || scenario==CONFLICT) && age>=120) status=SAID_CAMERA;
  if (scenario==SECOND_CAMERA && age>=240 && age<360) status=SAID_CAMERA;
  if (age>=collapse) wanted=full=0;
  if (previous!=status) owner=OWNER_CAR;
  if (scenario==PHONE_BACK && age>=back) owner=OWNER_PHONE;
  return base+age-warmup;
}
static int look(void)
{
  if (scenario==LOST_PROCESS && age>=160) return 0;
  int phone=!(scenario==LOST_LINK && age>=160 && age<240);
  carplay_link=phone ? LINK_PHONE : LINK_READY;
  is.status=status; is.screen=123; is.session=phone ? 3 : 0; is.owner=owner;
  is.stream=phone && (scenario!=NO_STREAM || age<back);
  carplay_busy=status!=SAID_MEDIA && status!=SAID_CARPLAY && status<SAID_OTHER;
  return 1;
}
static u32 word(u32 key)
{
  assert(key==STATUS);
  if (scenario==FAIL_HINT) return 0;
  if (scenario==CONFLICT && age==164) return SAID_CARPLAY;
  return status;
}
static int poke_word(u32 key, u32 value)
{
  assert(key==is.screen+0x1c && value==OWNER_PHONE);
  assert(status==SAID_CARPLAY && !carplay_busy && carplay_link==LINK_PHONE);
  u32 edge=(scenario==SECOND_CAMERA && attempts) ? 360 : back;
  assert(cycle-edge<30);
  ++attempts;
  if (scenario==FAIL_WRITE) return 0;
  if (scenario!=NO_READBACK) owner=value;
  return 1;
}
#include "confirm.inc"
#include "worker.inc"

static void check(int mode, u32 drop, u32 delay, int writes, int success)
{
  base+=5000; scenario=mode; collapse=drop; back=160+delay;
  age=0; warmup=252; attempts=takes=confirmed=0;
  ending=taken=trying=need_key=lost=carplay_live=carplay_busy=carplay_size=0;
  carplay_link=LINK_NONE; wanted=full=1; status=SAID_MEDIA; owner=OWNER_CAR;
  journal=(HvBox){0};
  worker(NULL);
  assert(ending==2 && takes==1 && attempts==writes && confirmed==success);
  assert(journal.data.mode==HV_INVALID);
}
int main(void)
{
  overlay=SAID_CAMERA;
  for (u32 delay=1; delay<=40; ++delay) {
    check(NORMAL, UINT32_MAX, delay, 1, 1);
    check(NORMAL, 116, delay, 1, 1);   // collapse precedes camera by 4 ms
    check(NORMAL, 124, delay, 1, 1);
  }
  base=UINT32_MAX-159-5000;
  check(NORMAL,116,1,1,1);
  check(SECOND_CAMERA,116,1,2,1);
  check(REPEAT,UINT32_MAX,1,10000,1);
  check(STALL,116,1,0,0);
  check(PHONE_BACK,116,1,0,1);
  int denied[]={HOME,HOLD,CONFLICT,LOST_LINK,LOST_PROCESS,FAIL_HINT};
  for (unsigned i=0; i<sizeof denied / sizeof *denied; ++i) check(denied[i],116,1,0,0);
  check(FAIL_WRITE,116,1,1,0);
  check(NO_READBACK,116,1,1,0);
  check(NO_STREAM,116,1,1,0);
  overlay=SAID_CALL; check(NORMAL,116,1,1,1);
  overlay=SAID_POPUP; check(NORMAL,116,1,1,1);
  puts("PASS worker: 120 return timings, tick wrap, 10000 cycles, stalls, readback, link loss and overlays");
}
