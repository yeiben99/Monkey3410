package com.nokia.mid.ui;

import javax.microedition.lcdui.Graphics;

public class DirectUtils {
    public static DirectGraphics getDirectGraphics(Graphics g) {
        return (pix, mask, off, scan, x, y, w, h, manip, format) -> drawPixels(g, pix, mask, off, scan, x, y, w, h, manip, format);
    }

    /** 1-bit pixels (1 = black), optional 1-bit mask (1 = opaque); only the formats/flips the game uses. */
    static void drawPixels(Graphics g, byte[] pix, byte[] mask, int off, int scan,
                           int x, int y, int w, int h, int manip, int format) {
        if (w <= 0 || h <= 0) return;
        if (format != DirectGraphics.TYPE_BYTE_1_GRAY && format != DirectGraphics.TYPE_BYTE_1_GRAY_VERTICAL)
            throw new IllegalArgumentException("format " + format);
        int[] out = new int[w * h];
        boolean flipH = (manip & DirectGraphics.FLIP_HORIZONTAL) != 0, flipV = (manip & DirectGraphics.FLIP_VERTICAL) != 0;
        for (int j = 0; j < h; j++) {
            for (int i = 0; i < w; i++) {
                int idx, bit;
                if (format == DirectGraphics.TYPE_BYTE_1_GRAY_VERTICAL) { // byte = 8 stacked pixels, LSB on top
                    int row = off / scan + j;
                    idx = row / 8 * scan + off % scan + i;
                    bit = row & 7;
                } else { // packed rows, MSB first
                    int p = off + j * scan + i;
                    idx = p >> 3;
                    bit = 7 - (p & 7);
                }
                boolean opaque = mask == null || (mask[idx] >> bit & 1) != 0;
                boolean black = (pix[idx] >> bit & 1) != 0;
                out[(flipV ? h - 1 - j : j) * w + (flipH ? w - 1 - i : i)] = !opaque ? 0 : black ? 0xFF000000 : 0xFFFFFFFF;
            }
        }
        g.drawRGB(out, 0, w, x, y, w, h, true);
    }
}
