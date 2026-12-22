// Custom Hoorai display branding, supplied by the radio owner.
// A reduced emblem and a separate pixel wordmark keep the club name readable.
// The badge has no mutable state and does not touch the radio or codeplug.
#ifndef CAPSULE_HOORAI_BADGE_INC
#define CAPSULE_HOORAI_BADGE_INC

static const uint8_t hoorai_logo[28][23] = {
	{0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0},
	{0,0,0,0,2,1,2,2,0,0,0,0,0,0,0,2,2,1,2,0,0,0,0},
	{0,0,0,0,0,2,1,2,0,0,0,0,0,0,0,2,1,2,0,0,0,0,0},
	{0,0,0,0,0,2,2,2,2,0,0,0,0,0,2,2,1,2,0,0,0,0,0},
	{0,0,0,0,0,1,2,2,2,0,1,1,1,0,2,1,2,1,0,0,0,0,0},
	{0,0,0,0,0,2,1,1,1,1,4,4,4,1,1,1,1,2,0,0,0,0,0},
	{0,0,0,0,1,2,1,1,1,1,4,4,4,1,1,1,1,2,1,0,0,0,0},
	{0,0,0,0,2,1,1,1,1,1,1,1,1,1,1,2,1,1,2,0,0,0,0},
	{0,0,0,1,1,1,1,1,1,1,1,2,2,1,1,2,1,1,1,1,0,0,0},
	{0,0,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,2,1,1,1,0,0},
	{0,1,2,2,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,0},
	{0,1,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,1,0},
	{1,1,1,2,2,2,1,2,1,1,1,2,2,1,1,2,1,2,2,1,1,1,1},
	{1,1,1,2,1,1,1,2,1,1,1,2,1,1,2,2,1,1,1,1,1,1,1},
	{2,2,2,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,2,2,2},
	{1,2,2,1,1,1,2,2,1,1,2,2,2,1,1,2,2,1,1,1,2,2,1},
	{1,1,1,1,1,1,2,2,2,1,2,2,2,2,2,2,1,1,1,1,1,1,1},
	{1,1,1,1,1,1,1,1,2,1,2,2,2,2,2,1,1,1,1,1,1,1,1},
	{2,3,2,2,1,1,1,1,1,1,2,2,2,2,1,1,1,1,1,1,2,3,2},
	{2,2,1,2,2,1,1,2,2,2,3,2,3,2,2,1,1,1,1,2,1,2,2},
	{1,1,1,1,2,2,1,2,2,2,2,1,2,2,2,1,1,2,2,1,1,1,1},
	{0,1,1,1,2,2,4,4,1,2,2,2,2,2,1,4,4,2,2,1,1,1,0},
	{0,1,1,1,1,2,2,4,4,4,4,4,4,4,4,4,1,2,1,1,1,1,0},
	{0,0,1,1,1,2,2,2,1,4,4,4,4,1,1,2,2,2,1,1,1,0,0},
	{0,0,0,1,1,2,3,3,2,2,2,2,2,2,2,2,3,2,2,1,0,0,0},
	{0,0,0,0,1,2,3,3,3,2,2,3,2,3,3,2,3,2,2,0,0,0,0},
	{0,0,0,0,0,2,2,2,2,3,2,3,2,2,3,2,2,2,0,0,0,0,0},
	{0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0},
};

// 5x7 pixel capitals H, O, R, A, I, 2, 4.
static const uint8_t hoorai_glyph[7][7] = {
	{17,17,17,31,17,17,17},
	{14,17,17,17,17,17,14},
	{30,17,17,30,20,18,17},
	{14,17,17,31,17,17,17},
	{31,4,4,4,4,4,31},
	{14,17,1,2,4,8,31},
	{2,6,10,18,31,2,2},
};

static bool hoorai_footer_visible(const ui_state_t *s, const char *left, const char *mid, const char *right)
{
	return gfx_width() >= 220 && gfx_height() >= 300 && ui_frame()->scr == SCR_HOME &&
	       !s->restricted && s->toast == NULL && left != NULL && !strcmp(left, "MENU") &&
	       (mid == NULL || !mid[0]) && right != NULL &&
	       (!right[0] || !strcmp(right, "A/B") || (gfx_width() >= 238 && !strcmp(right, "WIRES-X")));
}

// Render the exact wordmark "HOORAI" at 2x2 and the designation "224" at 2x1.
static void hoorai_draw_glyph(int x, int y, int glyph, int sy, color_t c)
{
	for (int row = 0; row < 7; row++)
		for (int col = 0; col < 5; col++)
			if (hoorai_glyph[glyph][row] & (16u >> col))
				gfx_fill(x + 2 * col, y + sy * row, 2, sy, c);
}

static void hoorai_draw_footer(int w, int y)
{
	const int x = w / 2 - 48;
	const color_t black = RGB565(0,0,0), white = RGB565(255,255,255), red = RGB565(255,42,31);
	static const color_t palette[5] = {
		RGB565(0,0,0), RGB565(30,30,30), RGB565(150,150,150), RGB565(255,255,255), RGB565(255,42,31)
	};
	static const uint8_t word[6] = {0,1,1,2,3,4};
	gfx_fill(x, y + 1, 96, 28, black);
	for (int row = 0; row < 28; row++) {
		int col = 0;
		while (col < 23) {
			uint8_t c = hoorai_logo[row][col];
			int start = col++;
			while (col < 23 && hoorai_logo[row][col] == c)
				col++;
			if (c != 0)
				gfx_hline(x + start, y + 1 + row, col - start, palette[c]);
		}
	}
	for (int i = 0; i < 6; i++)
		hoorai_draw_glyph(x + 25 + i * 12, y + 3, word[i], 2, white);
	hoorai_draw_glyph(x + 43, y + 20, 5, 1, red);
	hoorai_draw_glyph(x + 55, y + 20, 5, 1, red);
	hoorai_draw_glyph(x + 67, y + 20, 6, 1, red);
}
#endif
