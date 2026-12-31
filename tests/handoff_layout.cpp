// Real layout and comeback methods with a synthetic journal and system UI.
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "handoff.h"
#include "status.inc"

enum { STATUS, LINK_PHONE, LIVE_YES };
static int carplay_link=LINK_PHONE, carplay_live=LIVE_YES, carplay_busy;
static unsigned now, status;
static unsigned GetTickCount() { return now; }
static unsigned word(unsigned key) { assert(key==STATUS); return status; }
#include "confirm.inc"

#define LOG(...) ((void)0)
#define GetFileAttributesW(...) 0xFFFFFFFFu
#define keep_mark(...) ((void)0)
#define CreateFileW(...) 0
struct Ui {
  struct SystemUI_LayoutInfo { int layoutState, x, y, width, height, secondaryX, secondaryY; };
  SystemUI_LayoutInfo last{4}, next{4};
  SystemUI_LayoutInfo getWidgetAttribute() { return next; }
  Ui *sysui=this;
  struct Screen {
    int shows=0, activations=0;
    Screen *window() { return this; }
    void show() { ++shows; }
    void hide() {}
    void requestActivate() { ++activations; }
  } screen;
  Screen *view=&screen;
  bool loaded=true, plain=false, rejectedGrant=false, full=true;
  bool by_car=false, allowed=true, changing=false, noted=false;
  HvUi returning{};
  unsigned grantStamp=0, opened=0, frames=1, born=0;
  int timer=0, described=0, asks=0, requests=0, displays=0;
  using HANDLE=int;
  enum { INVALID_HANDLE_VALUE=-1 };
  void CloseHandle(HANDLE) {}
  void screen_refresh() {}
  void describe(Ui*, bool) {}
  void set(const char *name, int value) {
    if (!strcmp(name,"layoutState") && value!=4) assert(!full);
  }
  void carplay_full(int on) { full=on; }
  void show() { full=last.layoutState==4; }
  void onFull() { assert(!full && status==SAID_CARPLAY); ++requests; }
  void carplay_show(int on) { assert(full && on && status==SAID_CARPLAY); ++displays; }
  void layout(int state) { next.layoutState=state; applyLayout(); }
#include "layout.inc"
};

enum { GRANT, CAMERA, MEDIA, OLD_EVENT, STALE, HOME, DENIED, PROVISIONAL };
static void check(int kind, int layout, unsigned start)
{
  HvEvent event{};
  Ui ui;
  now=start;
  status=SAID_MEDIA;
  hv_send(&journal,&event);
  ui.layout(layout);
  if (kind==HOME) {
    now+=1500; ui.comeBack();
    assert(!ui.requests && !ui.displays);
    return;
  }
  // The entire overlay fits between two UI heartbeats.
  hv_update(&event,start+4,HV_BUSY);
  hv_update(&event,start+44,HV_BACK);
  status=SAID_CARPLAY;
  now=start+44+HV_QUIET;
  hv_send(&journal,&event);
  ui.comeBack();
  assert(!ui.requests); // old observation
  hv_update(&event,now,HV_BACK);
  hv_send(&journal,&event);
  ui.comeBack(); ui.comeBack();
  assert(ui.requests==1 && !ui.displays);
  if (kind==DENIED) {
    now+=HV_NOTIFY+1;
    hv_update(&event,now,HV_BACK); hv_send(&journal,&event);
    ui.comeBack();
    assert(!ui.returning.open && ui.requests==1);
    return;
  }
  ++now;
  if (kind==CAMERA) status=SAID_CAMERA; // worker has not polled again yet
  if (kind==MEDIA) status=SAID_MEDIA;
  if (kind==STALE) now+=HV_FRESH;
  if (kind==OLD_EVENT) {
    hv_update(&event,now,HV_BUSY);
    hv_update(&event,++now,HV_BACK);
    hv_send(&journal,&event);
  }
  int shows=ui.screen.shows, activations=ui.screen.activations;
  if (kind==PROVISIONAL) {
    // The unit can report the target before the layout transition ends.
    ui.changing=true;
    ui.layout(4); ui.comeBack();
    assert(!ui.full && !ui.displays && ui.requests==1);
    assert(ui.screen.shows==shows && ui.screen.activations==activations);
    ui.changing=false;
    ++now;
  }
  ui.layout(4); ui.layout(4);
  ui.comeBack(); ui.comeBack();
  assert(ui.requests==1);
  if (kind==GRANT || kind==PROVISIONAL) {
    assert(ui.allowed && ui.full && ui.displays==1);
  } else {
    assert(ui.rejectedGrant && !ui.allowed && !ui.full && !ui.displays);
    assert(ui.screen.shows==shows && ui.screen.activations==activations);
  }
}
static void longOverlay()
{
  Ui ui;
  now=100;
  carplay_busy=1;
  ui.layout(3);
  assert(!ui.allowed && !ui.full);
  now+=12000;
  ui.retryTile();
  assert(!ui.allowed);
  carplay_busy=0;
  ui.changing=true;
  ui.retryTile();
  assert(!ui.allowed);
  ui.changing=false;
  for (int other : {2, 4}) {
    ui.next.layoutState=other;
    ui.retryTile();
    assert(!ui.allowed);
  }
  ui.next.layoutState=3;
  ui.retryTile(); ui.retryTile();
  assert(ui.allowed && !ui.full && ui.screen.shows==1 && ui.screen.activations==1);
  assert(!ui.requests && !ui.displays);
}

int main()
{
  longOverlay();
  puts("PASS tile: long overlay, changing layout, lost tile, single recovery without a full-screen request");
  for (unsigned start : {0u, 123u, ~100u})
    for (int layout : {2, 3})
      for (int mode=GRANT; mode<=PROVISIONAL; ++mode) check(mode,layout,start);
  puts("PASS layout: Home, fresh and provisional grants, renewed camera, media, stale or superseded grant, denial and wrap");
}
