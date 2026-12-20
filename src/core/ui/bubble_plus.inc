// SPDX-License-Identifier: MIT
// Copyright (c) 2026 W5ADH
// Capsule+ in Capsule's Bubble look (Settings > Display > Visual style): Home with the Command Center and the
// Incoming RX window, Sat Select and Sat Track, the band scope and the Buddies list, drawn with bubble_ui.inc's
// bubbles, Saira lettering and the chosen colour scheme. The behaviour is the HUD's (hud_ui.inc): only the drawing
// differs. Included at the end of ui_screens.c, after hud_ui.inc and bubble_ui.inc.

#if CONFIG_UI_BUBBLE

// Home: the Command Center (SK1 held), else Capsule's own single or dual watch screen, with the Incoming RX window
// over it. False: a page the Bubble look doesn't draw (the stock layout in its font)
static __attribute__((noinline)) bool bub_home(const radio_view_t *v, const ui_state_t *s)
{
	bool pop = hp.shown && hud_pop_context(s);
	bool drawn;
	if (hp.cmd) {
		hud_home_cmd(v, s);	// drawn through the primitives below
		drawn = true;
	}
#if CONFIG_DUAL_WATCH
	else if (s->dual.on) {
		drawn = cu_home_dual(v, s);
	}
#endif
	else {
		drawn = cu_home(v, s);
	}
	if (!drawn)
		return false;
	if (pop)
		hud_popup(s);
	if (hp.cmd || pop)
		ui_draw_banner(s);
	return true;
}

// The HUD's colour roles in the chosen scheme: the Capsule+ screens (and the start-up screen) draw with hc, so they
// follow it. Called after cu_pal (custom_palette)
static void bub_hc_map(void)
{
	hc.bg = hc.black = hc.wall_dim = CU_BG;
	hc.panel = hc.band = hc.deep = hc.rxd = CU_BOX;
	hc.prim = hc.bright = hc.white = CU_TAN;
	hc.dim = CU_DIM;
	hc.line = hc.wall = CU_LINE;
	hc.rx = CU_RXC;
	hc.tx = CU_TXC;
	hc.amber = CU_SEL;
	hc.ink = CU_INK;
}

// Text at the HUD's size px, in Saira: about a third larger, as Saira's capitals are smaller and narrower for the
// size (it still shrinks to fit max_w)
static int bub_text(int px, int x, int cy, const char *s, color_t c, int align, int max_w)
{
	return cu_text_px(px * 4 / 3 + 1, x, cy, s, c, align, max_w);
}

// A panel: a plain bubble, or one filled with its face colour (the selection); a call, a transmission or a
// highlighted panel keeps its colour as a ring
static void bub_panel(int x, int y, int w, int h, color_t face, color_t line, int lw)
{
	int r = h < 20 ? h / 2 : 10;
	if (face != hc.panel) {
		cu_bubble_fill(x, y, w, h, r, face);
		return;
	}
	if (line == hc.rx || line == hc.tx || (line == hc.amber && hc.amber != hc.prim))
		cu_bubble_outline(x, y, w, h, r, lw > 1 ? 2 : 1, line, CU_BOX);
	else
		cu_bubble(x, y, w, h, r, CU_BOX);
}

// A small word in a pill: filled, or outlined on its bubble
static void bub_tag(int x, int y, int w, int h, const char *word, color_t fill, color_t line, color_t ink)
{
	int r = h / 2 < 6 ? h / 2 : 6;
	if (fill)
		cu_bubble_fill(x, y, w, h, r, fill);
	else
		cu_bubble_outline(x, y, w, h, r, 1, line, CU_BOX);
	cu_text_px(13, x + w / 2, y + h / 2, word, ink, CU_CENTER, w - 4);
}

static void bub_strip(const radio_view_t *v, const ui_state_t *s)
{
	cu_strip(v, s, v->state, NULL);
}

static void bub_bar(const ui_state_t *s, const char *left, const char *mid, const char *right)
{
	ui_hint_draws++;
	cu_bar(s, left, mid, right);
}

// A screen's title: a slim bubble with the name, and a note on the right
static int bub_title(int y, const char *name, const char *right, color_t rcol)
{
	int w = gfx_width(), x0 = CU_STRIP_X_PAD, bw = w - 2 * CU_STRIP_X_PAD;
	cu_bubble(x0, y, bw, 24, 9, CU_BOX);
	int rw = right != NULL && right[0] ? cu_text_px(15, x0 + bw - 10, y + 12, right, rcol, CU_RIGHT, 90) + 8 : 0;
	cu_text_px(17, x0 + 10, y + 12, name, CU_TAN, CU_LEFT, bw - 20 - rw);
	return y + 27;
}

#endif	// CONFIG_UI_BUBBLE
