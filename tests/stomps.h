// SPDX-License-Identifier: GPL-3.0-only
// Performance-screen stomp gestures.
static unsigned stomp_ms=100000;
static void press(unsigned keys,unsigned hold)
{
    keys_at(keys,stomp_ms); keys_at(keys,stomp_ms+hold/2);
    keys_at(keys,stomp_ms+hold); keys_at(0,stomp_ms+hold+10);
    stomp_ms+=hold+10;
}
static void rest(void) { stomp_ms+=1000; keys_at(0,stomp_ms); }

static void test_stomps(void)
{
    preset_change=PRESET_AUTO_DISCARD;
    for (unsigned live=0;live<2;++live) {
        panel_home(); live_mode=live;
        unsigned preset=llp_active;
        assert(llp_has_working() && page==PLAY);
        rest(); press(FOOT_UP,100);   assert(llp_edit.scene==1);
        rest(); press(FOOT_DOWN,100); assert(llp_edit.scene==0);
        rest(); press(FOOT_DOWN,600); assert(llp_edit.scene==2);
        rest(); press(FOOT_UP,600);   assert(llp_edit.scene==3);
        assert(!tap_mode && llp_active==(int)preset);
        // The scene changes at the threshold, before release, and only once.
        rest(); press(FOOT_DOWN,100); rest();
        keys_at(FOOT_DOWN,stomp_ms); keys_at(FOOT_DOWN,stomp_ms+490);
        assert(llp_edit.scene==0);
        keys_at(FOOT_DOWN,stomp_ms+510); assert(llp_edit.scene==2);
        keys_at(FOOT_DOWN,stomp_ms+2000); keys_at(0,stomp_ms+2010);
        assert(llp_edit.scene==2 && !tap_mode);
        stomp_ms+=2010;
        // Taps on different switches, or slow taps, never change preset.
        rest(); press(FOOT_UP,100); stomp_ms+=50; press(FOOT_DOWN,100);
        rest(); press(FOOT_UP,100); stomp_ms+=600; press(FOOT_UP,100);
        assert(llp_active==(int)preset && llp_edit.scene==1);
        // Double tap: next preset on the right, previous on the left.
        rest(); press(FOOT_UP,80); stomp_ms+=80; press(FOOT_UP,80);
        assert(llp_active!=(int)preset);
        panel_home(); live_mode=live;
        rest(); press(FOOT_DOWN,80); stomp_ms+=80; press(FOOT_DOWN,80);
        assert(llp_active==(int)preset);
        // Both switches open the tuner and change no scene.
        panel_home(); live_mode=live; rest();
        unsigned scene=llp_edit.scene;
        keys_at(FEET,stomp_ms); keys_at(FEET,stomp_ms+710); keys_at(0,stomp_ms+720);
        stomp_ms+=720;
        assert(page==TUNER && llp_edit.scene==scene && llp_active==(int)preset);
        rest(); press(FOOT_UP,100); assert(page==PLAY && llp_edit.scene==scene);
    }
    // Unsaved edits still ask before a preset is replaced.
    panel_home(); live_mode=1; preset_change=PRESET_FOOT_CONFIRM;
    unsigned preset=llp_active;
    assert(!llp_set_bpm(preset_bpm==155 ? 156 : 155));
    rest(); press(FOOT_UP,80); stomp_ms+=80; press(FOOT_UP,80);
    assert(page==CONFIRM_VIEW && llp_active==(int)preset);
    rest(); press(FOOT_UP,100); assert(llp_active!=(int)preset);
    // Other screens keep the original footswitch behaviour.
    preset_change=PRESET_AUTO_DISCARD;
    panel_home(); live_mode=0; chain_panel_open(); rest();
    preset=llp_active;
    press(FOOT_UP,100); assert(page==CHAIN_VIEW && llp_active!=(int)preset);
    rest(); press(FOOT_DOWN,100); assert(llp_active==(int)preset);
    rest(); press(FOOT_DOWN,350); assert(tap_mode);
    rest(); press(FOOT_DOWN,100); assert(!tap_mode);
    // A press interrupted by leaving the screen does not fire later.
    panel_home(); rest();
    unsigned scene=llp_edit.scene;
    keys_at(FOOT_DOWN,stomp_ms); keys_at(FOOT_DOWN,stomp_ms+100);
    chain_panel_open();
    keys_at(FOOT_DOWN,stomp_ms+900); keys_at(0,stomp_ms+910); stomp_ms+=910;
    panel_home(); rest();
    assert(llp_edit.scene==scene);
    puts("PASS stomps: tap A/B, hold C/D, double-tap presets, tuner chord, unsaved-edit prompt, Main and Live");
}
