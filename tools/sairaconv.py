#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
# Copyright (c) 2026 W5ADH
# Builds the Bubble look's Saira faces: Saira Semi Condensed Bold (Copyright 2018 The Saira
# Project Authors, OFL-1.1, LICENSES/OFL-1.1.txt) as proportional anti-aliased bitmaps (2 bits a pixel, coverage 0..3).
# Usage: sairaconv.py SairaSemiCondensed-Bold.ttf > src/core/ui/fonts/saira_bold.inc   (needs Pillow with FreeType)
#        sairaconv.py SairaSemiCondensed-Bold.ttf small > src/core/ui/fonts/saira_small.inc   (the small screens' faces)
import sys
from PIL import ImageFont

# (em size, characters held). The image is flash-bound: a face holds what the Custom UI draws at that size. Codes in
# the face's range 0x20..last that are not listed are empty glyphs (nothing drawn).
CAPS = " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-./:%>',?"
FACES = (
	(15, 'full', None),
	(19, 'caps', 'mz'),		# "mHz"
	(31, 'caps', ''),
	(40, 'caps', ''),
	(44, 'call', ''),		# a call sign
)
CALL = " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-/."
# The MD-380 and MD-UV380's 160 x 128 screen: smaller faces, with '+' (the start-up screen's CAPSULE+)
SMALL = (
	(11, 'full', None),
	(13, 'full', None),
	(16, 'caps', 'mz+'),
	(20, 'caps', '+'),
	(24, 'call', '+'),
)

def glyphs(path, px, kind, extra):
	f = ImageFont.truetype(path, px)
	last = 0x7E if kind == 'full' else 0x5A
	held = None if kind == 'full' else set((CALL if kind == 'call' else CAPS) + (extra or ''))
	if held is not None and '+' in held:
		last = max(last, ord('+'))
	out = []
	for c in range(0x20, last + 1):
		ch = chr(c)
		adv = int(round(f.getlength(ch)))
		if held is not None and ch not in held:
			out.append((0, 0, 0, 0, 0, b''))
			continue
		if ch == ' ':
			out.append((adv, 0, 0, 0, 0, b''))
			continue
		l, t, r, b = f.getbbox(ch, anchor='ls')
		w, h = r - l, b - t
		m = f.getmask(ch, mode='L')
		# getmask() starts at the glyph's own bbox on most builds; use a drawn image for certainty
		from PIL import Image, ImageDraw
		im = Image.new('L', (w + 2, h + 2), 0)
		ImageDraw.Draw(im).text((-l + 1, -t + 1), ch, font=f, fill=255, anchor='ls')
		rows = []
		bpr = (w * 2 + 7) // 8
		for y in range(h):
			row = bytearray(bpr)
			for x in range(w):
				v = im.getpixel((x + 1, y + 1))
				a = (v * 3 + 127) // 255
				row[x >> 2] |= a << (6 - 2 * (x & 3))
			rows.append(bytes(row))
		out.append((adv, l, w, h, t, b''.join(rows)))
	return out, last

def main():
	path = sys.argv[1]
	small = len(sys.argv) > 2 and sys.argv[2] == 'small'
	faces = SMALL if small else FACES
	name, count = ('cu_saira_sm', 'CU_SAIRA_SM_COUNT') if small else ('cu_saira', 'CU_SAIRA_COUNT')
	pre = 'saira_sm' if small else 'saira'
	print('// SPDX-License-Identifier: OFL-1.1')
	print('// Saira Semi Condensed Bold, Copyright 2018 The Saira Project Authors (https://github.com/Omnibus-Type/Saira),')
	print('// SIL Open Font License 1.1 (LICENSES/OFL-1.1.txt). Converted by tools/sairaconv.py. Generated: do not edit.')
	print('// Per size: glyph records (advance, left bearing, width, height, top = rows above the baseline as a negative')
	print('// number, offset into the bits) for 0x20.., then 2-bit rows (coverage 0..3, MSB left) of (w * 2 + 7) / 8 bytes.')
	infos = []
	for px, kind, extra in faces:
		g, last = glyphs(path, px, kind, extra)
		bits = bytearray()
		recs = []
		for adv, l, w, h, t, data in g:
			recs.append((adv, l, w, h, t, len(bits)))
			bits += data
		print('static const uint8_t %s_%d_bits[] = {' % (pre, px))
		for i in range(0, len(bits), 24):
			print('\t' + ','.join('0x%02x' % b for b in bits[i:i + 24]) + ',')
		if not bits:
			print('\t0')
		print('};')
		print('static const cu_sglyph_t %s_%d_g[] = {' % (pre, px))
		for r in recs:
			print('\t{ %d, %d, %d, %d, %d, %d },' % r)
		print('};')
		# line metrics for centering: the height of a capital H
		_, _, _, hh, ht, _ = g[ord('H') - 0x20]
		infos.append((px, last, -ht, g[0][0]))
		sys.stderr.write('%d: %d bytes of bits, %d records\n' % (px, len(bits), len(recs)))
	print('static const cu_sface_t %s[] = {' % name)
	for px, last, cap, sp in infos:
		print('\t{ %d, %d, %d, 0x%02x, %s_%d_g, %s_%d_bits }, // cap height %d' % (px, cap, sp, last, pre, px, pre, px, cap))
	print('};')
	print('#define %s (int)(sizeof %s / sizeof %s[0])' % (count, name, name))

main()
