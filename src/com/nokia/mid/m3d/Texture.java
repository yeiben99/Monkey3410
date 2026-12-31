package com.nokia.mid.m3d;

import javax.microedition.lcdui.Image;

public class Texture {
    final int w, h;
    final int[] gray;

    public Texture(int target, int format, Image img) throws M3DException {
        w = img.getWidth();
        h = img.getHeight();
        gray = new int[w * h];
        img.getRGB(gray, 0, w, 0, 0, w, h);
        for (int i = 0; i < gray.length; i++) gray[i] &= 0xFF;
    }

    int sample(float u, float v) {
        int x = Math.min(w - 1, Math.max(0, (int) (u * w)));
        int y = Math.min(h - 1, Math.max(0, (int) (v * h)));
        return gray[y * w + x];
    }
}
