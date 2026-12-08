/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * OpenVALive - SMK-37: the app on the host, with a fake SDK and a fake panel. It plays the SMK-37's controls
 * (keys, pads, faders, wheels, encoders, buttons) and checks what the Live Core does, the MIDI that goes out and
 * what the flash keeps. Built and run by tests/run_tests.sh (needs smk37_open's headers and fm1-base). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../smk37_app.c"

/* ------------------------------------------------------------ fake SDK */
static uint32_t now_ms;
static uint8_t flash[600 * 1024];
static int flash_writes;
static uint8_t midi_sent[3][4096];
static unsigned midi_sent_n[3];
static smk_render_fn render_fn;
static uint32_t leds_on;
static uint32_t pad_rgb[16];

static int booting;
uint32_t fm1_millis(void) { return booting ? now_ms++ : now_ms; }   /* the boot waits on the clock */
unsigned fm1_midi_ready_ports(void) { return 3u; }                  /* DIN (MIDI OUT jack) and USB */
int fm1_midi_send_port(unsigned port, const uint8_t *m, size_t n)
{
    for (size_t i = 0; i < n && midi_sent_n[port] < sizeof midi_sent[0]; i++)
        midi_sent[port][midi_sent_n[port]++] = m[i];
    return 0;
}
uint32_t fm1_flash_size(void) { return 536576u; }
static int recovery_asked;
void fm1_device_recovery(void) { recovery_asked++; }   /* the chip's update mode (it restarts there) */
int fm1_flash_read(uint32_t off, void *d, size_t n) { memcpy(d, flash + off, n); return 0; }
int fm1_flash_erase(uint32_t off) { memset(flash + off, 0xFF, 4096); return 0; }
int fm1_flash_write(uint32_t off, const void *d, size_t n)
{
    const uint8_t *s = d;
    for (size_t i = 0; i < n; i++)
        flash[off + i] &= s[i];             /* NOR: 1 -> 0 only */
    flash_writes++;
    return 0;
}
int fm1_bluetooth_configure(unsigned f) { (void)f; return 0; }
static int audio_paused;
void fm1_audio_suspend(void) { audio_paused++; }
void fm1_audio_resume(void) { audio_paused--; }
void smk_panel_init(void) {}
void smk_panel_poll(void) {}
void smk_panel_service(void) {}
void smk_led(unsigned b, unsigned on) { leds_on = on ? (leds_on | 1u << b) : (leds_on & ~(1u << b)); }
void smk_pad_rgb(unsigned p, uint32_t rgb) { pad_rgb[p] = rgb; }
static uint16_t screen[240 * 240];               /* what the screen shows (shot(): a picture of it, SMK_SHOTS=dir) */
void smk_screen_fill(unsigned x, unsigned y, unsigned w, unsigned h, uint16_t c)
{
    for (unsigned j = y; j < y + h && j < 240u; j++)
        for (unsigned i = x; i < x + w && i < 240u; i++)
            screen[j * 240u + i] = c;
}
void smk_screen_blit_be(unsigned x, unsigned y, unsigned w, unsigned h, const uint16_t *p)
{
    for (unsigned j = 0; j < h && y + j < 240u; j++)
        for (unsigned i = 0; i < w && x + i < 240u; i++) {
            uint16_t v = p[j * w + i];
            screen[(y + j) * 240u + x + i] = (uint16_t)((v >> 8) | (v << 8));
        }
}
static void shot(const char *name)
{
    const char *dir = getenv("SMK_SHOTS");
    if (!dir)
        return;
    char path[256];
    snprintf(path, sizeof path, "%s/%s.ppm", dir, name);
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    fprintf(f, "P6 240 240 255\n");
    for (unsigned k = 0; k < 240u * 240u; k++) {
        uint16_t c = screen[k];
        unsigned char rgb[3] = { (unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63u) << 2), (unsigned char)((c & 31u) << 3) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}
uint32_t smk_ticks24(void) { return now_ms * 24000u; }
void smk_audio_set_render(smk_render_fn fn) { render_fn = fn; }
void smk_audio_set_master(uint32_t q12) { (void)q12; }
uint32_t smk_audio_cpu_pct(void) { return 0; }

/* the note-ons (velocity > 0) sent on a port for one status and note */
static int note_ons(unsigned port, uint8_t status, uint8_t note)
{
    int n = 0;
    for (unsigned i = 0; i + 2 < midi_sent_n[port]; i++)
        n += midi_sent[port][i] == status && midi_sent[port][i + 1] == note && midi_sent[port][i + 2] > 0;
    return n;
}

/* ------------------------------------------------------------ driving it */
static int checks, failed;
#define CHECK(cond, what) do { checks++; if (!(cond)) { failed++; printf("FAIL %s (line %d)\n", what, __LINE__); } } while (0)

static int32_t out[256];
/* time passes: the audio renders its blocks, the control loop polls */
static void run_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++) {
        now_ms++;
        if (now_ms % 3u == 0 && render_fn)
            render_fn(out, 128, 4096);
        smk_app_poll();
    }
}
static void ev(unsigned kind, unsigned id, int value) { smk_input_event(kind, id, value); run_ms(20); }
/* playing, an unmute waits for the next bar: run until every track is back (3 s at most) */
static void settle_bar(void);

static void tap(unsigned kind, unsigned id) { ev(kind, id, kind == SMK_BUTTON ? 1 : 100); ev(kind, id, 0); }

/* ------------------------------------------------------------ a DX7 .syx preset */

/* a voice: OP1 is the carrier (level 99), OP2 the modulator (level 70, ratio 2, detune +2) */
static void dx7_voice_bytes(uint8_t v[DX7_VOICE_BYTES])
{
    for (unsigned i = 0; i < DX7_VOICE_BYTES; i++)
        v[i] = 0;
    v[0] = 95; v[1] = 60; v[3] = 30;            /* OP1: R1..R4 */
    v[4] = 99; v[5] = 70;                       /* OP1: L1, L2 (the sustain level) */
    v[17] = 99;                                 /* OP1: output level */
    v[21] = 40;                                 /* OP2: R1 */
    v[21 + 4] = 99; v[21 + 5] = 50;             /* OP2: L1, L2 */
    v[21 + 14] = 9;                             /* OP2: detune +2 */
    v[21 + 17] = 70;                            /* OP2: output level (the brightness) */
    v[21 + 19] = 2;                             /* OP2: coarse ratio 2 */
    v[135] = 4;                                 /* feedback */
    v[137] = 45;                                /* LFO speed */
    v[139] = 30; v[143] = 3;                    /* LFO pitch depth, sensitivity */
    v[140] = 20;                                /* LFO amp depth */
    v[141] = 1; v[142] = 4;                     /* LFO key sync, sine */
    static const char name[] = "TESTVOICE";
    for (unsigned i = 0; i < DX7_NAME_BYTES; i++)
        v[145 + i] = (uint8_t)name[i];          /* (the rest of the name stays its spaces) */
}

/* the SysEx message around it: format 0x01 one voice, 0x09 a 32-voice bank */
static unsigned dx7_dump(uint8_t *out, const uint8_t v[DX7_VOICE_BYTES], uint8_t format)
{
    unsigned n = 0;
    out[n++] = 0xF0;
    out[n++] = 0x43;
    out[n++] = 0x00;
    out[n++] = 0x00;
    out[n++] = format;
    out[n++] = format == 0x01 ? 0x1B : 0x20;
    if (format == 0x01) {
        for (unsigned i = 0; i < DX7_VOICE_BYTES; i++)
            out[n++] = v[i];
    } else {
        out[n++] = 0x00;                        /* (enough of the bank to see it refused) */
    }
    out[n++] = 0xF7;
    return n;
}

/* bytes in, as USB-MIDI hands them over: three at a time, the framing cut anywhere */
static void midi_bytes(const uint8_t *m, unsigned n)
{
    for (unsigned i = 0; i < n; i += 3)
        smk_app_midi_in(FM1_MIDI_USB, m + i, n - i < 3u ? n - i : 3u);
}

/* the USER sounds kept */
static int users_kept(void)
{
    int n = 0;
    for (int u = 0; u < OLS_USER_SOUNDS; u++)
        n += user_sounds[u].valid != 0u;
    return n;
}

static int midi_has(unsigned port, uint8_t status)
{
    for (unsigned i = 0; i < midi_sent_n[port]; i++)
        if (midi_sent[port][i] == status)
            return 1;
    return 0;
}

static void settle_bar(void)
{
    for (int i = 0; i < 150; i++) {
        int waiting = 0;
        for (int t = 0; t < TRACKS; t++) {
            waiting |= live.track[t].unmute_bar;
        }
        if (!waiting) {
            return;
        }
        run_ms(20);
    }
}

int main(void)
{
    memset(flash, 0xFF, sizeof flash);
    booting = 1;
    smk_app_boot();
    booting = 0;
    run_ms(200);
    CHECK(render_fn != 0, "the render is installed");
    CHECK(live.track[3].kind == OLS_KIND_DRUM, "track 4 is the drums");
    CHECK(recovery_asked == 0, "no update mode at power-on (SEQ + REC is not checked any more)");
    /* OPTION CONTROL's M-FLASHER MODE: turned once it asks, turned again within 3 s the chip's update mode */
    conf_turn(CONF_UPDATE, 1);
    CHECK(recovery_asked == 0 && !strcmp(conf_text(CONF_UPDATE), "TURN AGAIN"), "M-FLASHER MODE turned once: it asks");
    conf_turn(CONF_UPDATE, 1);
    CHECK(recovery_asked == 1, "...turned again: the chip's update mode (for M-Flasher)");
    mapui.update_armed = 0;
    ui.redraw = 1;

    /* the boot screen: a light goes round clockwise (top row left to right, then the bottom row back), its trail
     * fading on the three pads behind */
    {
        uint32_t before = now_ms;
        now_ms = smk.wave_t0 + ((now_ms - smk.wave_t0) / 1600u + 1u) * 1600u + 350u;   /* 3.5 pads into a lap:
                                                         * the light on pad 3 */
        int lit = 0;
        for (uint32_t pad = 0; pad < SMK_PADS; pad++)
            lit += pad_colour(pad) != 0;
        uint32_t g3 = pad_colour(3) >> 16, g2 = pad_colour(2) >> 16, g1 = pad_colour(1) >> 16;   /* (red: the first lap's) */
        CHECK(ui.splash_until != 0 && lit == 4 && g3 > g2 && g2 > g1 && g1 > 0, "the boot screen: a light and its fading trail");
        uint32_t green0 = (pad_colour(3) >> 8) & 255u;
        now_ms += 1600u;                                /* a lap on: from orange towards mint, more green */
        CHECK(((pad_colour(3) >> 8) & 255u) > green0, "...its colour flowing round the wheel, lap after lap");
        now_ms -= 1600u;
        now_ms += 500u;                                 /* five pads on: the bottom right, REC */
        CHECK(pad_colour(15) != 0 && pad_colour(1) == 0, "...going round");
        now_ms = before;
    }

    /* a pad while the light goes round (logo, help): it ends both and does nothing; then the pads rest 0.5 s */
    {
        uint32_t loops = 0;
        for (int w = 0; w < FX_ALL; w++)
            loops += ui.fx_on[w];
        run_ms(400);                                    /* (past the first half second, where a touch is noise) */
        CHECK(smk.wave_on, "(the light is going round)");
        ev(SMK_PAD, 0, 100);
        uint32_t after = 0;
        for (int w = 0; w < FX_ALL; w++)
            after += ui.fx_on[w];
        CHECK(after == loops, "a pad pressed while it goes round starts nothing");
        ev(SMK_PAD, 0, 0);
        run_ms(100);
        CHECK(ui.splash_until == 0 && !ui.help && !smk.wave_on, "...and ends the logo and the help");
        uint32_t lit = 0;
        for (uint32_t pad = 0; pad < SMK_PADS; pad++)
            lit |= pad_colour(pad);
        CHECK(lit == 0, "then every pad off a moment");
        run_ms(500);
        lit = 0;
        for (uint32_t pad = 0; pad < SMK_PADS; pad++)
            lit |= pad_colour(pad);
        CHECK(lit != 0, "...and back in their mode after half a second");
    }


    /* keys: C3 on the selected track, velocity kept */
    ev(SMK_KEY, 0, 110);
    CHECK(voices_sounding() > 0, "a key sounds");
    CHECK(midi_has(FM1_MIDI_USB, 0x90) && midi_has(FM1_MIDI_DIN, 0x90), "the key goes out on USB and the MIDI OUT jack");
    ev(SMK_KEY, 0, 0);
    run_ms(400);
    CHECK(ui.splash_until == 0, "a key played: the boot screen goes");
    run_ms(1600);
    CHECK(voices_sounding() == 0, "the key let go is silent");

    /* A (SELECT past track 4): the keys play A's own voice, not the last track (a key held over the move too) */
    ev(SMK_KEY, 2, 100);                                /* held on track 1 ... */
    for (int i = 0; i < 4; i++)
        ev(SMK_ENCODER, 0, 1);                          /* ... SELECT to A */
    run_ms(50);
    CHECK(ui.on_a, "SELECT past track 4: A");
    ev(SMK_KEY, 2, 0);
    run_ms(2000);
    ev(SMK_KEY, 4, 100);
    run_ms(30);
    int a_voices = 0;
    for (int i = 0; i < VA_VOICES; i++)
        a_voices += lv.voice[i].amp.stage != ENV_IDLE;
    CHECK(a_voices > 0 && voices_sounding() == 0, "on A a key plays A's voice, no track");
    ev(SMK_KEY, 4, 0);
    run_ms(2000);
    for (int i = 0; i < 4; i++)
        ev(SMK_ENCODER, 0, -1);                         /* back to track 1 */
    run_ms(50);

    /* PERFORM pads (the default): pad 1 = LOOP 1 BAR while held, a tap latches */
    ev(SMK_BUTTON, SMK_B_PLAY, 1); ev(SMK_BUTTON, SMK_B_PLAY, 0);
    CHECK(live.clock.running, "PLAY plays");
    ev(SMK_PAD, 0, 100);
    CHECK(ui.fx_on[0] && live.stutter, "pad 1 holds the 1-bar loop");
    run_ms(400);
    ev(SMK_PAD, 0, 0);
    CHECK(!ui.fx_on[0], "a held pad let go ends it");
    tap(SMK_PAD, 6);                                    /* DELAY THROW (pad 6), tapped: latched */
    CHECK(ui.fx_on[6] && ui.fx_latched[6], "a tapped pad latches its effect");
    CHECK(pad_rgb[6] == perform_colour(6) && pad_rgb[6] != perform_colour(5), "the pad shows the effect running");
    CHECK(pad_rgb[PAD_MODE] == dim(0x20FFA0, 110u), "MODE shows PERFORM's mint");
    tap(SMK_PAD, 14);                                   /* ALL FX OFF (the 14th playing pad) */
    CHECK(!ui.fx_on[6], "ALL FX OFF");
    run_ms(50);

    /* pressure on a held filter pad goes part of the way, then all the way; let go, nothing stays held */
    ev(SMK_PAD, 9, 100);                                /* FILTER OPEN */
    ev(SMK_PRESSURE, 9, 127);

    CHECK(ui.fx_on[8], "filter open held");
    run_ms(400);                                        /* (held, not tapped: a tap latches) */
    ev(SMK_PAD, 9, 0);
    run_ms(20);
    int left = 0;
    for (int i = 0; i < OLS_OVERRIDES; i++)
        left += live.ovr[i].active;
    CHECK(left == 0, "...let go: every track back as it was (the pressure acted on the pad's own track)");

    /* GLO + white key 9 (D4), GLO let go first: store scene 1 (the pads do not follow a held layer) */
    ev(SMK_BUTTON, SMK_B_GLO, 1);
    ev(SMK_KEY, 14, 100);
    run_ms(30);
    ev(SMK_BUTTON, SMK_B_GLO, 0);
    ev(SMK_KEY, 14, 0);
    run_ms(100);
    CHECK(live.scene[0].valid, "GLO + white key 9 (GLO let go first) stores scene 1");

    /* every layer valid on release: the button + a key, the button let go first (the key still held) takes it */
    ev(SMK_BUTTON, SMK_B_ARP, 1);                       /* ARP + white key 3 (E3): FILL */
    ev(SMK_KEY, 4, 100);
    run_ms(30);
    CHECK(ui.key_role[WHITE_KEY[2]] == KEY_ARMED_ARP, "ARP + key: armed");
    ev(SMK_BUTTON, SMK_B_ARP, 0);
    run_ms(30);
    CHECK(ui.msg_style == MSG_TAKEN, "ARP let go first: taken");
    ev(SMK_KEY, 4, 0);
    run_ms(100);
    ev(SMK_BUTTON, SMK_B_SEQ, 1);                       /* SEQ + white key 2 (D3): LOOP 1/2, latched */
    ev(SMK_KEY, 2, 100);
    run_ms(30);
    CHECK(!ui.fx_on[1], "SEQ + a loop key: armed, not yet on");
    ev(SMK_BUTTON, SMK_B_SEQ, 0);
    run_ms(30);
    CHECK(ui.fx_on[1] && ui.fx_latched[1], "SEQ let go first: taken, latched");
    ev(SMK_KEY, 2, 0);
    run_ms(50);
    ev(SMK_BUTTON, SMK_B_SEQ, 1);
    ev(SMK_KEY, 2, 100);
    run_ms(30);
    ev(SMK_BUTTON, SMK_B_SEQ, 0);
    ev(SMK_KEY, 2, 0);
    run_ms(50);
    CHECK(!ui.fx_on[1], "...and again: off");
    ev(SMK_BUTTON, SMK_B_SEQ, 1);                       /* SEQ + white key 10 (E4): DRIVE, at once while held */
    ev(SMK_KEY, 16, 100);
    run_ms(300);
    CHECK(ui.fx_on[9] && !ui.fx_latched[9], "SEQ + an effect key: on at once, while held");
    ev(SMK_KEY, 16, 0);
    ev(SMK_BUTTON, SMK_B_SEQ, 0);
    run_ms(50);
    CHECK(!ui.fx_on[9], "...let go: off");

    /* SELECT + white key 1 (C3): mute track 1 */
    ev(SMK_BUTTON, SMK_B_SELECT, 1);
    tap(SMK_KEY, 0);
    run_ms(50);
    CHECK(live.track[0].mute, "SELECT + white key 1 mutes track 1");
    tap(SMK_KEY, 0);
    run_ms(50);
    settle_bar();
    CHECK(!live.track[0].mute, "...and back (on the next bar)");
    CHECK(smk_screen_key(1) == KEY_MUTE_ALL && smk_screen_key(8) == KEY_SEL_CLEAR && smk_screen_key(0) == WHITE_KEY[0]
          && smk_screen_key(26) == WHITE_KEY[15] && smk_screen_key(28) == -1,
          "the screen keyboard: white keys 1-16 and the black keys stand for the FM-1's");
    tap(SMK_KEY, 1);                                    /* the first black key (C#3): MUTE ALL, as the FM-1's F#3 */
    run_ms(50);
    CHECK(live.track[0].mute && live.track[3].mute, "SELECT + the first black key mutes all four");
    tap(SMK_KEY, 1);
    run_ms(50);
    settle_bar();
    CHECK(!live.track[0].mute && !live.track[3].mute, "...and back (on the next bar)");
    ev(SMK_BUTTON, SMK_B_SELECT, 0);

    /* the screen keyboard of a few layers, with the keys' names (pictures for the docs, SMK_SHOTS=dir) */
    {
        static const struct { unsigned b; const char *name; } SHOW[] = {
            { SMK_B_SELECT, "keys-sel" }, { SMK_B_SEQ, "keys-seq" }, { SMK_B_GLO, "keys-glo" }, { SMK_B_ARP, "keys-arp" },
            { SMK_B_HOME, "keys-home" }, { SMK_B_SAVE, "keys-save" },
        };
        for (unsigned i = 0; i < sizeof SHOW / sizeof SHOW[0]; i++) {
            ev(SMK_BUTTON, SHOW[i].b, 1);
            run_ms(100);
            shot(SHOW[i].name);
            ev(SMK_BUTTON, SHOW[i].b, 0);
            run_ms(100);
        }
    }

    /* MODE held alone a moment: the pads' map on the screen, and letting it go keeps the mode; a tap goes on */
    ev(SMK_PAD, PAD_MODE, 100);
    run_ms(600);
    CHECK(smk.mode_map == 1, "MODE held: the pads' map shows");
    shot("pad-map");
    ev(SMK_PAD, PAD_MODE, 0);
    run_ms(50);
    CHECK(smk.pad_mode == PADS_PERFORM && smk.mode_map == 0, "...and letting it go keeps the mode");

    /* PAD/STEP: LIVE 2 (violet). The top left pads are the tracks' mutes, the 7th CLEARs the track; REC (bottom
     * right, green) switches LIVE 1 <-> LIVE 2 */
    tap(SMK_BUTTON, SMK_B_PAD_STEP);
    CHECK(smk.pad_mode == PADS_LIVE2 && pad_rgb[PAD_MODE] == dim(0x9030FF, 110u), "PAD/STEP: LIVE 2, violet");
    CHECK(smk.map_until != 0, "a mode taken: its pads' map shows on the screen");
    {
        uint8_t page = set.page;
        tap(SMK_PAD, 14);                               /* PAGE: the knobs' next page, as FX tapped */
        CHECK(set.page != page, "LIVE 2 PAGE: the knobs' next page");
    }
    CHECK(pad_rgb[PAD_REC] == 0x00601A, "REC is the LIVE switch, green");
    tap(SMK_PAD, 0);
    run_ms(50);
    CHECK(live.track[0].mute, "LIVE 2: pad 1 mutes track 1 (the same mute as SELECT + key)");
    tap(SMK_PAD, 0);
    run_ms(50);
    settle_bar();
    CHECK(!live.track[0].mute, "...and back (on the next bar)");
    {
        uint8_t was = cmap.target[MAP_MOD];
        tap(SMK_PAD, 11);                               /* MOD: what the mod wheel does, in turn */
        CHECK(cmap.target[MAP_MOD] != was && mod_wheel_now() >= 0, "LIVE 2 MOD: the mod wheel does the next thing");
        CHECK(smk.map_until == 0, "...and a touch put the map away");
    }
    CHECK(live.clock.running && !ui.on_a, "(playing, on a track)");
    tap(SMK_PAD, 8);                                    /* CAP tapped: LOOP REC, the old loop quiet */
    run_ms(20);
    CHECK(ui.cap_armed && live.el_armed && live.quiet, "LIVE 2 CAP: LOOP REC, the track's old loop quiet");
    tap(SMK_PAD, 8);                                    /* again: the take ends on the nearest bar line */
    run_ms(4100);
    CHECK(!ui.cap_armed && !ui.cap_wait && !live.el_armed && !live.quiet, "CAP again: the take ends, the track plays");
    {
        ols_track_t *tr = &live.track[mirror.track];
        uint16_t had = tr->pat.count;
        ev(SMK_KEY, 4, 100);                            /* a phrase, then CAP held: GRAB */
        run_ms(200);
        ev(SMK_KEY, 4, 0);
        run_ms(100);
        ev(SMK_PAD, 8, 100);
        run_ms(500);
        ev(SMK_PAD, 8, 0);
        run_ms(4100);
        CHECK(live.el_done == 1 && !live.el_armed && tr->pat.count >= 1u && !ui.cap_wait,
              "CAP held: GRAB, the phrase just played is the loop");
        tap(SMK_BUTTON, SMK_B_ENV);                     /* (undone: the loop before) */
        run_ms(50);
        CHECK(tr->pat.count == had, "...ENV undoes it");
    }
    {   /* REC held + a key (any): PUNCH, the old notes replaced as the playhead passes; let go: done, REC not toggled */
        ols_track_t *tr = &live.track[mirror.track];
        CHECK(tr->pat.count > 1u, "(a loop to punch into)");
        ev(SMK_BUTTON, SMK_B_REC, 1);
        run_ms(300);
        CHECK(!live.quiet && !live.recording, "REC held, no key yet: nothing (the loop plays)");
        ev(SMK_KEY, 4, 100);
        run_ms(30);
        CHECK(live.punch && live.recording && ui.punch && live.quiet, "REC held + a key: PUNCH, the old loop quiet");
        uint32_t from = live.clock.tick;
        run_ms(300);
        ev(SMK_KEY, 4, 0);
        while (live.clock.tick - from < tr->pat.length + 48u)
            run_ms(50);                                 /* past a whole loop: every old note passed */
        ev(SMK_BUTTON, SMK_B_REC, 0);
        run_ms(50);
        int old = 0, took = 0;
        for (unsigned j = 0; j < tr->pat.count; j++) {
            old += tr->pat.n[j].note == 60;
            took += tr->pat.n[j].note != 60;
        }
        if (!(took == 1 && old == 0))
            fprintf(stderr, "(punch: %d new, %d old)\n", took, old);
        CHECK(!live.punch && !live.recording && !live.quiet && took == 1 && old == 0,
              "REC let go: the punch done (recording not toggled), the loop replaced by what was played");
        tap(SMK_BUTTON, SMK_B_ENV);                     /* ENV: undo, the old loop back */
        run_ms(50);
    }
    tap(SMK_PAD, PAD_REC);
    CHECK(smk.pad_mode == PADS_PERFORM, "REC: back to LIVE 1");
    {
        int can = !ui.on_a && live.track[mirror.track].pat.length != 0;
        tap(SMK_PAD, 13);                               /* LOOP EDIT (in ALL OUT's place) */
        CHECK(ledit_is_open() == can, "LIVE 1 pad 14: LOOP EDIT (when the track has a loop)");
        if (can) {
            run_ms(20);
            CHECK(pad_rgb[13] == 0x9040FF, "...violet while open");
            tap(SMK_PAD, 13);
            CHECK(!ledit_is_open(), "...and the pad again closes it");
        }
    }
    tap(SMK_PAD, PAD_REC);
    CHECK(smk.pad_mode == PADS_LIVE2, "REC again: LIVE 2");

    /* PAD/STEP: SCENES. Pads 1-8 recall, SHIFT + them store (or REC + them, valid on release), 9-12 mute the tracks */
    tap(SMK_BUTTON, SMK_B_PAD_STEP);
    CHECK(smk.pad_mode == PADS_SCENES, "PAD/STEP: scenes");
    ev(SMK_BUTTON, SMK_B_SHIFT, 1);
    tap(SMK_PAD, 1);
    ev(SMK_BUTTON, SMK_B_SHIFT, 0);
    run_ms(100);
    CHECK(live.scene[1].valid, "SHIFT + pad 2 stores scene 2");
    tap(SMK_PAD, 1);
    run_ms(100);
    CHECK(mirror.scene_last == 1, "pad 2 recalls scene 2");
    CHECK(pad_rgb[1] == 0x60A0FF, "the scene just recalled is the bright pad");
    run_ms(2100);                                       /* (the recall lands on the next bar: its mutes with it) */
    ev(SMK_PAD, PAD_REC, 100);
    ev(SMK_PAD, 2, 100);                                /* REC + pad: at once */
    run_ms(100);
    CHECK(live.scene[2].valid, "REC + pad 3: scene 3 stored at once");
    ev(SMK_PAD, 2, 0);
    ev(SMK_PAD, PAD_REC, 0);
    tap(SMK_PAD, 9);
    run_ms(50);
    CHECK(live.track[0].mute, "the 2nd row's 2nd pad mutes track 1");
    tap(SMK_PAD, 9);
    run_ms(50);
    settle_bar();
    CHECK(!live.track[0].mute, "...and back (on the next bar)");
    tap(SMK_PAD, 13);
    run_ms(50);
    CHECK(live.track[0].mute && live.track[2].mute, "the 13th playing pad mutes all four");
    tap(SMK_PAD, 13);
    run_ms(50);
    settle_bar();
    CHECK(!live.track[0].mute, "...and back (on the next bar)");

    /* MODE (top right) tapped: MIDI, the pads' notes out on channel 16 only */
    tap(SMK_PAD, PAD_MODE);
    CHECK(smk.pad_mode == PADS_MIDI, "MODE: MIDI");
    run_ms(2000);
    midi_sent_n[FM1_MIDI_USB] = 0;
    int voices_before = voices_sounding();              /* (the loops may be playing a note right now) */
    ev(SMK_PAD, 8, 100);
    CHECK(note_ons(FM1_MIDI_USB, 0x9F, 36) == 1 && voices_sounding() <= voices_before,
          "MIDI: the bottom left pad sends C2 on channel 16, silent");
    ev(SMK_PAD, 8, 0);

    /* CLIPS: REC + pad 1 arms; the first note starts the take; the pad again ends it and plays it, looping */
    tap(SMK_PAD, PAD_MODE);
    CHECK(smk.pad_mode == PADS_CLIPS, "MODE: CLIPS");
    for (int i = 0; i < 3; i++)
        ev(SMK_ENCODER, 0, 1);                          /* SELECT, 3 detents: track 4 */
    run_ms(50);
    CHECK(mirror.track == 3, "SELECT turns to track 4");
    ev(SMK_PAD, PAD_REC, 100);
    ev(SMK_PAD, 0, 100);
    run_ms(20);
    CHECK(crec.slot == 0 && crec.line == 3 && !crec.started, "REC + pad 1: the clip armed on track 4, at once");
    ev(SMK_PAD, 0, 0);
    ev(SMK_PAD, PAD_REC, 0);
    CHECK(pad_rgb[0] == 0xFF0000 || pad_rgb[0] == 0x100000, "the pad taking blinks red");
    run_ms(300);
    CHECK(!crec.started, "nothing played: not started");
    ev(SMK_KEY, 0, 110);                                /* the take starts here */
    CHECK(crec.started, "the first note starts the take");
    ev(SMK_KEY, 0, 0);
    run_ms(250);
    ev(SMK_KEY, 2, 100);
    ev(SMK_KEY, 2, 0);
    run_ms(600);                                        /* ~ 1.8 beats at 120 */
    tap(SMK_PAD, 0);
    run_ms(20);
    CHECK(crec.slot < 0 && clips[0].used && clips[0].count == 2, "the pad again: the take kept, two notes");
    CHECK(clips[0].length % OLS_PPQN == 0 && clips[0].length >= OLS_PPQN, "its length rounded to the beat");
    CHECK(clips[0].playing && !clips[0].loop, "...and it plays, once (SINGLE)");
    CHECK(pad_rgb[0] == 0xFF0010, "a drum clip playing: bright red");
    int heard = 0;
    for (int i = 0; i < 300; i++) {
        run_ms(10);
        heard += voices_sounding() > 0;
    }
    CHECK(heard > 0, "the clip sounds");
    CHECK(!clips[0].playing, "SINGLE: once through, it stops");
    ev(SMK_PAD, 0, 100);                                /* the pad held (it plays once), then REC: LOOP */
    ev(SMK_PAD, PAD_REC, 100);
    ev(SMK_PAD, PAD_REC, 0);
    ev(SMK_PAD, 0, 0);
    run_ms(20);
    CHECK(clips[0].playing && clips[0].loop && smk.pad_mode == PADS_CLIPS && crec.slot < 0,
          "pad held + REC: LOOP (nothing recorded)");
    CHECK(pad_rgb[0] == 0x8020FF || pad_rgb[0] == 0x00FF40, "a LOOP blinks green / violet");
    run_ms(3000);
    CHECK(clips[0].playing, "a LOOP goes on");
    tap(SMK_PAD, 0);
    run_ms(20);
    CHECK(!clips[0].playing, "the pad again stops it");
    tap(SMK_PAD, 0);
    run_ms(20);
    CHECK(clips[0].playing, "a tap plays it once");
    tap(SMK_PAD, 0);
    run_ms(20);
    CHECK(!clips[0].playing, "...and the pad again stops it before its end");
    ev(SMK_BUTTON, SMK_B_SHIFT, 1);
    tap(SMK_PAD, 0);
    ev(SMK_BUTTON, SMK_B_SHIFT, 0);
    run_ms(20);
    CHECK(!clips[0].used, "SHIFT + pad: the clip deleted");

    /* DRUMS: the first drum track's 14 sounds, C2 on the bottom left */
    tap(SMK_PAD, PAD_MODE);
    CHECK(smk.pad_mode == PADS_DRUMS, "MODE: DRUMS");
    ev(SMK_PAD, 8, 120);
    CHECK(smk.pad_note[8] == 36, "the bottom left pad plays the kick (C2)");
    int pd = 0;
    for (int v = 0; v < DR_COUNT; v++)
        pd += pad_drum.voice[v].active != 0;
    CHECK(pd > 0, "...on the pads' own kit");
    ev(SMK_PAD, 8, 0);
    ev(SMK_PAD, PAD_REC, 100);
    ev(SMK_PAD, 2, 100);
    CHECK(set.pad_kit == 2, "REC + pad 3: the pads' kit is the 3rd, at once");
    CHECK(pad_rgb[2] == 0xFF2000 && pad_rgb[0] == 0x300800 && pad_rgb[6] == 0x300800 && pad_rgb[9] == 0x300800
          && pad_rgb[10] == 0, "REC held: the nine kits on the pads");
    ev(SMK_PAD, PAD_REC, 0);
    ev(SMK_PAD, 2, 0);

    /* a drum pad pressed harder rolls on the grid (1/8, 1/16, 1/32), back to a plain hit when eased off */
    if (!live.clock.running)
        tap(SMK_BUTTON, SMK_B_PLAY);
    midi_sent_n[FM1_MIDI_USB] = 0;
    ev(SMK_PAD, 2, 100);
    ev(SMK_PRESSURE, 2, 120);                           /* 1/16 asked: 1/8 first, a step later 1/16 */
    CHECK(smk.roll_level[2] == 1, "pressed harder: a 1/8 roll first");
    run_ms(300);
    CHECK(smk.roll_level[2] == 2, "...then 1/16 (a step at a time, not straight to 1/32)");
    run_ms(700);
    int rolled = note_ons(FM1_MIDI_USB, 0x99, (uint8_t)smk.pad_note[2]);
    CHECK(rolled >= 5 && rolled <= 11, "the roll repeats the drum on the grid");
    ev(SMK_PRESSURE, 2, 0);
    run_ms(500);
    CHECK(note_ons(FM1_MIDI_USB, 0x99, (uint8_t)smk.pad_note[2]) == rolled, "eased off: the roll stops");
    ev(SMK_PAD, 2, 0);
    tap(SMK_BUTTON, SMK_B_PAD_STEP);
    CHECK(smk.pad_mode == PADS_PERFORM, "PAD/STEP goes round to PERFORM");

    /* HOME + white key 3 (E3), HOME let go first: STOP ALL (HOME is a layer on the keys too) */
    if (!live.clock.running)
        tap(SMK_BUTTON, SMK_B_PLAY);
    ev(SMK_BUTTON, SMK_B_HOME, 1);
    ev(SMK_KEY, 4, 100);
    ev(SMK_BUTTON, SMK_B_HOME, 0);
    ev(SMK_KEY, 4, 0);
    run_ms(100);
    CHECK(!live.clock.running, "HOME + white key 3 stops everything");
    tap(SMK_BUTTON, SMK_B_PLAY);                        /* (playing again, as the tests below expect) */

    /* faders: the first reading only learns where they are; then track levels, or the macros (FADER BANK) */
    ev(SMK_FADER, 1, 20);
    ev(SMK_FADER, 1, 80);
    CHECK(ui.level[1] > 0.9f && ui.level[1] < 1.0f, "fader 2 sets track 2's level");
    CHECK(!strcmp(ui.msg[0], "LEVEL 2") && !strcmp(ui.msg[1], "63%"),
          "its title on the knob page's scale (LEVEL 2 63%)");
    ev(SMK_FADER, 1, 127);
    CHECK(!strcmp(ui.msg[1], "100%"), "the fader at the top: 100%, as the LEVEL knob");
    tap(SMK_BUTTON, SMK_B_FADER_BANK);
    ev(SMK_FADER, 0, 0);
    ev(SMK_FADER, 0, 127);
    run_ms(20);
    CHECK(live.macro[mirror.track][OLS_MACRO_ENERGY] > 0.99f, "FADER BANK: fader 1 = ENERGY (the selected track's MOOD)");
    CHECK((leds_on >> SMK_B_FADER_BANK) & 1u, "FADER BANK lit on the macros");
    ev(SMK_FADER, 0, 64);

    /* FADER BANK again: USER, the CONTROL MAP's faders (by default: FILTER, DELAY, DRIVE, CRUSH on the whole mix) */
    tap(SMK_BUTTON, SMK_B_FADER_BANK);
    CHECK(smk.fader_mode == FADERS_USER, "FADER BANK goes round to USER");
    ev(SMK_FADER, 1, 90);                               /* DELAY on every track */
    run_ms(20);
    int held = 0;
    for (int i = 0; i < OLS_OVERRIDES; i++)
        held += live.ovr[i].active;
    CHECK(held > 0, "a USER fader holds its effect");
    ev(SMK_FADER, 1, 0);
    run_ms(20);
    held = 0;
    for (int i = 0; i < OLS_OVERRIDES; i++)
        held += live.ovr[i].active;
    CHECK(held == 0, "all the way down: the sounds as stored");

    /* the pitch wheel through the map: its rest is no bend, the top is +2 (on a synth track: SELECT back to 1) */
    for (int i = 0; i < 3; i++)
        ev(SMK_ENCODER, 0, -1);
    ev(SMK_FADER, 4, 127);
    CHECK(va[mirror.track].bend > 1.9f, "pitch wheel up: +2 semitones");
    ev(SMK_FADER, 4, 64);
    CHECK(va[mirror.track].bend > -0.01f && va[mirror.track].bend < 0.01f, "pitch wheel at rest: no bend");
    set.wheel_pan = 1;                                  /* FX + white key 14: the wheel pans the selected track */
    ev(SMK_FADER, 4, 127);
    run_ms(20);
    CHECK(live.track[mirror.track].pan < -0.95f, "PAN mode: the wheel up pans the track left");
    ev(SMK_FADER, 4, 64);
    run_ms(20);
    CHECK(live.track[mirror.track].pan == 0.0f, "...and back to the centre at rest");
    set.wheel_pan = 0;
    CHECK(key_velocity(32) > 40 && key_velocity(127) == 127 && key_velocity(1) >= 1, "the keys' velocity is curved");

    /* MAP CONTROL: Bluetooth held opens it; a fader moved picks its row; PRESETS turns its target */
    ev(SMK_BUTTON, SMK_B_BACK, 1);
    run_ms(600);
    ev(SMK_BUTTON, SMK_B_BACK, 0);
    CHECK(map_is_open(), "Bluetooth held opens MAP CONTROL");
    ev(SMK_FADER, 2, 20);                               /* (the first reading only learns where it is) */
    ev(SMK_FADER, 2, 30);
    CHECK(mapui.row == map_row_of(MAP_F3), "moving fader 3 picks its row");
    uint8_t before = cmap.target[MAP_F3];
    ev(SMK_ENCODER, 1, 1);                              /* PRESETS */
    CHECK(cmap.target[MAP_F3] == before + 1, "PRESETS changes the target");
    ev(SMK_ENCODER, 1, -1);
    ev(SMK_ENCODER, 0, 1);                              /* SELECT: next row */
    CHECK(mapui.row == map_row_of(MAP_F4), "SELECT moves the row");
    int map_writes = flash_writes;
    tap(SMK_BUTTON, SMK_B_BACK);                   /* a tap closes it */
    CHECK(!map_is_open(), "a tap on Bluetooth closes it");
    CHECK(flash_writes > map_writes, "the map is kept in the flash");
    control_map_t kept;
    CHECK(plat_store_load(OBJ_MAP, &kept, sizeof kept) == (int)sizeof kept && kept.magic == MAP_MAGIC,
          "the map reads back");
    CHECK(plat_store_load(OBJ_PANEL, &kept, sizeof kept) < 0, "no FM-1 panel object here");
    tap(SMK_BUTTON, SMK_B_FADER_BANK);                  /* back to the levels */

    /* SHIFT + K3: PUMP, whatever page is shown */
    ev(SMK_BUTTON, SMK_B_SHIFT, 1);
    ev(SMK_ENCODER, 4, 20);
    ev(SMK_BUTTON, SMK_B_SHIFT, 0);
    run_ms(20);
    CHECK(live.pump > 0.2f, "SHIFT + K3 = PUMP");

    /* ENV = UNDO, SHIFT + ENV = REDO (the FM-1's LFO) */
    ev(SMK_BUTTON, SMK_B_SHIFT, 1);
    ev(SMK_BUTTON, SMK_B_ENV, 1);
    CHECK(v_buttons & (1u << B_LFO), "SHIFT + ENV is REDO");
    ev(SMK_BUTTON, SMK_B_ENV, 0);
    ev(SMK_BUTTON, SMK_B_SHIFT, 0);

    /* the MIDI OUT jack: clock and start for a drum machine (HOME + white key 13 = CLOCK OUT, HOME let go first) */
    if (!live.send_clock) {
        ev(SMK_BUTTON, SMK_B_HOME, 1);
        ev(SMK_KEY, 21, 100);                           /* 13th white key from C3: A4 */
        ev(SMK_BUTTON, SMK_B_HOME, 0);                  /* (valid on release: HOME let go first) */
        ev(SMK_KEY, 21, 0);
    }
    CHECK(live.send_clock, "clock out on");
    ev(SMK_BUTTON, SMK_B_PLAY, 1); ev(SMK_BUTTON, SMK_B_PLAY, 0);   /* stop */
    midi_sent_n[FM1_MIDI_DIN] = 0;
    ev(SMK_BUTTON, SMK_B_PLAY, 1); ev(SMK_BUTTON, SMK_B_PLAY, 0);   /* play */
    run_ms(200);
    CHECK(midi_has(FM1_MIDI_DIN, 0xFA) && midi_has(FM1_MIDI_DIN, 0xF8), "the MIDI OUT jack gets START and the clock");

    /* the pedal holds a note until it is up */
    ev(SMK_PEDAL, 0, 127);
    ev(SMK_KEY, 4, 90);
    ev(SMK_KEY, 4, 0);
    CHECK(smk.key_held_by_pedal[4], "the pedal holds the key's note");
    ev(SMK_PEDAL, 0, 0);
    CHECK(!smk.key_held_by_pedal[4], "pedal up lets it go");

    /* MIDI in: a note from USB plays the selected track */
    ev(SMK_BUTTON, SMK_B_PLAY, 1); ev(SMK_BUTTON, SMK_B_PLAY, 0);   /* stop */
    run_ms(3000);
    uint8_t on[3] = {0x90, 60, 100};
    smk_app_midi_in(FM1_MIDI_USB, on, 3);
    run_ms(10);
    CHECK(voices_sounding() > 0, "USB MIDI in plays");
    uint8_t off[3] = {0x80, 60, 0};
    smk_app_midi_in(FM1_MIDI_USB, off, 3);

    /* a .syx preset over MIDI: a DX7 single voice becomes a VA sound, kept as a USER sound */
    {
        dx7_syx_t reader;
        uint8_t voice[DX7_VOICE_BYTES], dump[200];
        char name[DX7_NAME_BYTES + 1];
        dx7_voice_bytes(voice);
        unsigned n = dx7_dump(dump, voice, 0x01);

        /* the reader alone: the message split anywhere gives one whole voice and its name */
        dx7_syx_init(&reader);
        CHECK(dx7_syx_feed(&reader, dump, 4) == DX7_SYX_NONE, "the .syx reader waits for the voice");
        CHECK(dx7_syx_feed(&reader, dump + 4, n - 4) == DX7_SYX_VOICE, "...then gives it whole");
        dx7_syx_name(&reader.voice, name);
        CHECK(strcmp(name, "TESTVOICE") == 0, "the DX7 name comes out, its padding gone");
        dx7_syx_init(&reader);
        CHECK(dx7_syx_feed(&reader, dump, 16) == DX7_SYX_NONE, "a voice cut short is not one");
        uint8_t end = 0xF7;
        CHECK(dx7_syx_feed(&reader, &end, 1) == DX7_SYX_NONE, "...ended early, it gives nothing");

        uint8_t t = mirror.track;
        int before = users_kept(), users;
        midi_bytes(dump, n);
        run_ms(300);                                    /* the parameters go in a few a frame */
        users = users_kept();
        CHECK(users == before + 1, "a DX7 .syx voice arrives and is kept as a USER sound");
        CHECK(live.track[t].kind == OLS_KIND_VA && va[t].p[VA_P_CUTOFF] > 0.0f, "...on the selected track");
        CHECK(set.preset[t] >= OLS_SOUND_FIRST_USER, "...which now plays it");
        int u = (set.preset[t] - OLS_SOUND_FIRST_USER) % OLS_USER_SOUNDS;
        float want = dx7_syx_param((const dx7_voice_t *)(const void *)voice, VA_P_CUTOFF);
        CHECK(va[t].p[VA_P_CUTOFF] > want - 0.02f && va[t].p[VA_P_CUTOFF] < want + 0.02f,
              "the modulator's level opens the filter");
        CHECK(va[t].p[VA_P_A_SUSTAIN] > 0.65f && va[t].p[VA_P_A_SUSTAIN] < 0.75f,
              "the carrier's envelope is the amplifier's");
        CHECK(va[t].p[VA_P_OSC2_COARSE] > 0.74f && va[t].p[VA_P_OSC2_COARSE] < 0.76f,
              "the modulator's ratio (+12 semitones) is OSC2's coarse tune");
        ols_user_sound_t kept[OLS_USER_SOUNDS];
        CHECK(plat_store_load(OBJ_USER_SOUNDS, kept, sizeof kept) == (int)sizeof kept && kept[u].valid,
              "the import is in the flash at once");

        /* editing it: a parameter changed, SAVE + a key stores it again */
        send_param(t, VA_P_CUTOFF, 0.9f);
        run_ms(30);
        save_layer_key((int)OLS_USER_SOUNDS + u);
        run_ms(30);
        CHECK(user_sounds[u].v[VA_P_CUTOFF] > 58000u, "an imported sound is edited and stored again");

        /* the same voice twice in a moment is kept once (the SDK may hand the same bytes over twice) */
        midi_bytes(dump, n);
        run_ms(300);
        int again = users_kept();
        CHECK(again == users, "the same voice in a moment is not kept twice");

        /* a 32-voice bank, then any other SysEx: refused, nothing kept */
        uint8_t bank[16];
        unsigned bn = dx7_dump(bank, voice, 0x09);
        midi_bytes(bank, bn);
        run_ms(200);
        int after_bank = users_kept();
        CHECK(after_bank == again, "a 32-voice bank is refused (one voice at a time)");
        uint8_t other[5] = { 0xF0, 0x7D, 0x01, 0x02, 0xF7 };
        midi_bytes(other, sizeof other);
        run_ms(100);
        int after_other = users_kept();
        CHECK(after_other == after_bank, "another SysEx message is left alone");
    }


    /* kept by itself: stopped, 3 s after the last change (not while it moves) */
    run_ms(40000);                                      /* (what came before: kept by itself; the .syx import
                                                         * leaves two automatic saves to come, 15 s apart) */
    int writes = flash_writes;
    ev(SMK_FADER, 0, 40);
    run_ms(1000);
    CHECK(flash_writes == writes, "not kept by itself while the set moves");
    run_ms(4000);
    CHECK(flash_writes > writes, "the live set kept by itself: stopped, 3 s after a change");
    run_ms(20000);

    /* SAVE: the whole set in the flash, two copies, read back */
    writes = flash_writes;
    tap(SMK_BUTTON, SMK_B_SAVE);
    run_ms(1200);
    CHECK(flash_writes == writes, "SAVE (PARA) tapped alone writes nothing");
    ev(SMK_FADER, 0, 90);                               /* (something to save) */
    ev(SMK_BUTTON, SMK_B_SAVE, 1);                      /* SAVE + C#4 (SAVE ALL), SAVE let go first */
    ev(SMK_KEY, 13, 100);
    ev(SMK_BUTTON, SMK_B_SAVE, 0);
    ev(SMK_KEY, 13, 0);
    run_ms(1200);                                       /* (in steps over about a second) */
    CHECK(flash_writes > writes, "SAVE ALL writes the flash");
    settings_t back;
    CHECK(plat_store_load(OBJ_SETTINGS, &back, sizeof back) == (int)sizeof back && back.magic == SET_MAGIC,
          "the settings read back");
    CHECK(store_sector(OBJ_NOBJ, 0) <= 15u * 4096u, "OpenVALive stays inside Open's project slots 6..15");
    ev(SMK_BUTTON, SMK_B_SAVE, 1);
    ev(SMK_KEY, 1, 100);
    ev(SMK_BUTTON, SMK_B_SAVE, 0);
    ev(SMK_KEY, 1, 0);
    run_ms(1200);
    CHECK(plat_store_load(OBJ_SETTINGS, &back, sizeof back) == (int)sizeof back, "a second save keeps a good copy");

    /* dev-sons' settings ("OLSH": the sounds in a row, kits from 74, USER from 81) read as OLSI's fixed numbers */
    static settings_vh_t vh;
    ols_zero(&vh, sizeof vh);
    vh.magic = SET_MAGIC_VH;
    vh.preset[0] = 3;                                   /* a synth sound: stays */
    vh.preset[1] = 74;                                  /* DRUMS 808 -> 192 */
    vh.preset[2] = 80;                                  /* DRUMS PSY (7th kit) -> 198 */
    vh.preset[3] = 81;                                  /* USER 1 -> 208 */
    vh.live_sound = 88;                                 /* USER 8 -> 215 */
    vh.drum_gs = 2;
    vh.hidden[75 >> 3] = (uint8_t)(1u << (75 & 7));     /* DRUMS 909 hidden -> 193 */
    vh.hidden[0] = 1u << 3;                             /* synth sound 3 hidden: stays */
    for (uint32_t b = 0; b < EQ_BANDS; b++) {
        vh.eq[b] = 128u;
    }
    vh.pad_kit = 6;
    for (int u = 0; u < OLS_USER_SOUNDS; u++) {
        vh.user_from[u] = USER_FROM_NONE;
    }
    vh.user_from[0] = 79;                               /* DRUMS 606 -> 197 */
    vh.quant = (uint8_t)(QUANT_SET | OLS_QUANT_AUTO | (7u << 2));
    vh.clock = CLOCK_IN_BIT | CLOCK_OUT_BIT;
    plat_store_save(OBJ_SETTINGS, &vh, sizeof vh);
    settings_load();
#if OLS_PROFILE_ID == 0
    CHECK(set.magic == SET_MAGIC && set.preset[0] == 3 && set.preset[1] == 192 && set.preset[2] == 198
          && set.preset[3] == 208 && set.live_sound == 215, "OLSH -> OLSI: kits from 192, USER from 208");
    CHECK((set.hidden[193 >> 3] >> (193 & 7)) & 1u && (set.hidden[0] >> 3) & 1u && !((set.hidden[75 >> 3] >> (75 & 7)) & 1u),
          "OLSH -> OLSI: the hidden sounds move with them");
    CHECK(set.pad_kit == 6 && set.user_from[0] == 197 && set.quant == vh.quant && set.clock == vh.clock,
          "OLSH -> OLSI: pad kit, USER origin, QUANT and CLOCK kept");
#else
    /* another theme (kids...): electro's settings start with this theme's sounds and limits; the rest is kept */
    CHECK(set.magic == SET_MAGIC && set.theme == OLS_PROFILE_ID && set.preset[0] == DEFAULT_SOUND[0]
          && set.live_sound == LIVE_DEFAULT_SOUND && set.pad_kit == PAD_KIT_DEFAULT, "electro's OLSH on a theme: its sounds at start");
    CHECK(set.max_vol == OLS_PROFILE_MAX_VOL && set.scale == OLS_PROFILE_SCALE, "electro's OLSH on a theme: its MAX VOLUME and SCALE LOCK");
    CHECK(set.user_from[0] == 197 && set.quant == vh.quant && set.clock == vh.clock,
          "electro's OLSH on a theme: USER origin, QUANT and CLOCK kept");
#endif

    /* the scanner lost events: everything up */
    ev(SMK_KEY, 10, 100);
    smk_input_panic();
    run_ms(2000);
    CHECK(voices_sounding() == 0 && smk.phys == 0, "panic: all up");

    printf("smk37 host: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
