package com.nokia.mid.ui;

public interface DirectGraphics {
    int FLIP_HORIZONTAL = 0x2000, FLIP_VERTICAL = 0x4000;
    int TYPE_BYTE_1_GRAY = 1, TYPE_BYTE_1_GRAY_VERTICAL = -1;

    void drawPixels(byte[] pixels, byte[] mask, int offset, int scanlength,
                    int x, int y, int width, int height, int manipulation, int format);
}
