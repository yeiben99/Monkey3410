package com.nokia.mid.m3d;

import java.util.ArrayDeque;
import java.util.Arrays;
import javax.microedition.lcdui.Graphics;
import port.Lcd;

/**
 * Nokia's OpenGL-like 3D API (3410). Fixed point 16.16 arguments, GL enum values, signed byte
 * vertex/texcoord arrays. Software rasterizer into a grey buffer, ordered-dithered to 1-bit on blit.
 */
public class M3D {
    private static final int DEPTH_TEST = 2929, CULL_FACE = 2884, TEXTURE_2D = 3553,
            FRONT = 1028, PROJECTION = 5889, TEXTURE_COORD_ARRAY = 32888, COLOR_BIT = 16384, DEPTH_BIT = 256;
    private static final int[] BAYER = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

    private int w, h, vx, vy, vw, vh;
    private int r = 1, bw, bh; // render scale and buffer size in real pixels (r > 1 in high-resolution mode)
    private int[] color = new int[0];
    private float[] depth = new float[0];
    private final float[] modelview = identity(), projection = identity();
    private final ArrayDeque<float[]> mvStack = new ArrayDeque<>(), projStack = new ArrayDeque<>();
    private boolean projMode, depthTest, cull, texturing, texArray;
    private int cullMode = 1029, clearGray = 255, gray = 255;
    private byte[] verts, texCoords;
    private Texture texture;

    private M3D() {}

    public static M3D createInstance() { return new M3D(); }

    public void setupBuffers(int flags, int width, int height) {
        w = width;
        h = height;
        allocate();
        viewport(0, 0, w, h);
    }

    private void allocate() {
        r = Lcd.res;
        bw = w * r;
        bh = h * r;
        color = new int[bw * bh];
        depth = new float[bw * bh];
    }

    public void removeBuffers() {}

    public void viewport(int x, int y, int width, int height) {
        vx = x; vy = y; vw = width; vh = height;
    }

    public void enable(int cap) { set(cap, true); }
    public void disable(int cap) { set(cap, false); }

    private void set(int cap, boolean on) {
        if (cap == DEPTH_TEST) depthTest = on;
        else if (cap == CULL_FACE) cull = on;
        else if (cap == TEXTURE_2D) texturing = on;
    }

    public void enableClientState(int a) { if (a == TEXTURE_COORD_ARRAY) texArray = true; }
    public void disableClientState(int a) { if (a == TEXTURE_COORD_ARRAY) texArray = false; }
    public void cullFace(int mode) { cullMode = mode; }

    public void clearColor4ub(byte r, byte g, byte b, byte a) { clearGray = lum(r, g, b); }
    public void color4ub(byte r, byte g, byte b, byte a) { gray = lum(r, g, b); }

    private static int lum(byte r, byte g, byte b) { return ((r & 255) + (g & 255) + (b & 255)) / 3; }

    public void clear(int mask) {
        if (r != Lcd.res) allocate(); // switch resolution between frames
        if ((mask & COLOR_BIT) != 0) Arrays.fill(color, clearGray);
        if ((mask & DEPTH_BIT) != 0) Arrays.fill(depth, Float.POSITIVE_INFINITY);
    }

    // --- matrices (column-major, GL semantics: current = current * M) ---

    public void matrixMode(int mode) { projMode = mode == PROJECTION; }
    private float[] cur() { return projMode ? projection : modelview; }
    public void loadIdentity() { System.arraycopy(identity(), 0, cur(), 0, 16); }
    public void pushMatrix() { (projMode ? projStack : mvStack).push(cur().clone()); }
    public void popMatrix() { System.arraycopy((projMode ? projStack : mvStack).pop(), 0, cur(), 0, 16); }

    private static float fx(int v) { return v / 65536f; }

    public void frustumxi(int left, int right, int bottom, int top, int near, int far) {
        float l = fx(left), r = fx(right), b = fx(bottom), t = fx(top), n = fx(near), f = fx(far);
        float[] m = new float[16];
        m[0] = 2 * n / (r - l);
        m[5] = 2 * n / (t - b);
        m[8] = (r + l) / (r - l);
        m[9] = (t + b) / (t - b);
        m[10] = -(f + n) / (f - n);
        m[11] = -1;
        m[14] = -2 * f * n / (f - n);
        mul(cur(), m);
    }

    public void translatexi(int x, int y, int z) {
        float[] m = identity();
        m[12] = fx(x); m[13] = fx(y); m[14] = fx(z);
        mul(cur(), m);
    }

    public void scalexi(int x, int y, int z) {
        float[] m = identity();
        m[0] = fx(x); m[5] = fx(y); m[10] = fx(z);
        mul(cur(), m);
    }

    public void rotatexi(int angle, int ax, int ay, int az) {
        double a = Math.toRadians(fx(angle)), len = Math.sqrt((double) ax * ax + (double) ay * ay + (double) az * az);
        if (len == 0) return;
        float x = (float) (ax / len), y = (float) (ay / len), z = (float) (az / len);
        float c = (float) Math.cos(a), s = (float) Math.sin(a), k = 1 - c;
        float[] m = identity();
        m[0] = x * x * k + c;     m[4] = x * y * k - z * s; m[8] = x * z * k + y * s;
        m[1] = y * x * k + z * s; m[5] = y * y * k + c;     m[9] = y * z * k - x * s;
        m[2] = x * z * k - y * s; m[6] = y * z * k + x * s; m[10] = z * z * k + c;
        mul(cur(), m);
    }

    private static float[] identity() {
        float[] m = new float[16];
        m[0] = m[5] = m[10] = m[15] = 1;
        return m;
    }

    private static void mul(float[] a, float[] b) {
        float[] r = new float[16];
        for (int c = 0; c < 4; c++)
            for (int row = 0; row < 4; row++)
                r[c * 4 + row] = a[row] * b[c * 4] + a[4 + row] * b[c * 4 + 1] + a[8 + row] * b[c * 4 + 2] + a[12 + row] * b[c * 4 + 3];
        System.arraycopy(r, 0, a, 0, 16);
    }

    // --- drawing ---

    public void vertexPointerub(int size, int stride, byte[] p) { verts = p; }
    public void texCoordPointerub(int size, int stride, byte[] p) { texCoords = p; }
    public void bindTexture(int target, Texture t) { texture = t; }

    public void drawArrays(int mode, int first, int count) {
        float[] mvp = mvp();
        for (int i = first; i + 2 < first + count; i += 3) triangle(mvp, i, i + 1, i + 2);
    }

    public void drawElementsub(int mode, int count, byte[] idx) {
        float[] mvp = mvp();
        for (int i = 0; i + 2 < count; i += 3) triangle(mvp, idx[i] & 255, idx[i + 1] & 255, idx[i + 2] & 255);
    }

    private float[] mvp() {
        float[] m = projection.clone();
        mul(m, modelview);
        return m;
    }

    /** Vertex as {clipX, clipY, clipZ, clipW, u, v}. */
    private float[] vertex(float[] m, int i) {
        float x = verts[i * 3], y = verts[i * 3 + 1], z = verts[i * 3 + 2];
        boolean tex = texCoords != null && texArray;
        return new float[]{
                m[0] * x + m[4] * y + m[8] * z + m[12],
                m[1] * x + m[5] * y + m[9] * z + m[13],
                m[2] * x + m[6] * y + m[10] * z + m[14],
                m[3] * x + m[7] * y + m[11] * z + m[15],
                tex ? texCoords[i * 2] : 0, tex ? texCoords[i * 2 + 1] : 0};
    }

    private void triangle(float[] m, int a, int b, int c) {
        // Clip against the near plane (z >= -w); the game's floor triangle starts at the eye.
        float[][] in = {vertex(m, a), vertex(m, b), vertex(m, c)};
        float[][] poly = new float[4][];
        int n = 0;
        for (int i = 0; i < 3; i++) {
            float[] p = in[i], q = in[(i + 1) % 3];
            float dp = p[2] + p[3], dq = q[2] + q[3];
            if (dp >= 0) poly[n++] = p;
            if ((dp >= 0) != (dq >= 0)) {
                float t = dp / (dp - dq);
                float[] r = new float[6];
                for (int k = 0; k < 6; k++) r[k] = p[k] + (q[k] - p[k]) * t;
                poly[n++] = r;
            }
        }
        if (n < 3) return;

        // To screen space: {x, y, z_ndc, 1/w, u/w, v/w}
        float[][] s = new float[n][];
        for (int i = 0; i < n; i++) {
            float[] p = poly[i];
            float iw = 1 / p[3];
            s[i] = new float[]{
                    (vx + (p[0] * iw + 1) * vw / 2) * r,
                    (h - (vy + (p[1] * iw + 1) * vh / 2)) * r,
                    p[2] * iw, iw, p[4] * iw, p[5] * iw};
        }
        // Screen y points down, so a GL front face (counter-clockwise) has negative area here.
        float area = (s[1][0] - s[0][0]) * (s[2][1] - s[0][1]) - (s[2][0] - s[0][0]) * (s[1][1] - s[0][1]);
        if (area == 0) return;
        if (cull && (cullMode == FRONT ? area < 0 : area > 0)) return;
        for (int i = 1; i + 1 < n; i++) raster(s[0], s[i], s[i + 1]);
    }

    private void raster(float[] a, float[] b, float[] c) {
        float area = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
        if (area == 0) return;
        int x0 = Math.max(0, (int) Math.floor(Math.min(a[0], Math.min(b[0], c[0]))));
        int x1 = Math.min(bw - 1, (int) Math.ceil(Math.max(a[0], Math.max(b[0], c[0]))));
        int y0 = Math.max(0, (int) Math.floor(Math.min(a[1], Math.min(b[1], c[1]))));
        int y1 = Math.min(bh - 1, (int) Math.ceil(Math.max(a[1], Math.max(b[1], c[1]))));
        boolean tex = texturing && texArray && texture != null;
        for (int y = y0; y <= y1; y++) {
            float py = y + 0.5f;
            for (int x = x0; x <= x1; x++) {
                float px = x + 0.5f;
                float la = ((b[0] - px) * (c[1] - py) - (c[0] - px) * (b[1] - py)) / area;
                float lb = ((c[0] - px) * (a[1] - py) - (a[0] - px) * (c[1] - py)) / area;
                float lc = 1 - la - lb;
                if (la < 0 || lb < 0 || lc < 0) continue;
                int i = y * bw + x;
                float z = la * a[2] + lb * b[2] + lc * c[2];
                if (depthTest && !(z < depth[i])) continue;
                depth[i] = z;
                if (tex) {
                    float iw = la * a[3] + lb * b[3] + lc * c[3];
                    float u = (la * a[4] + lb * b[4] + lc * c[4]) / iw, v = (la * a[5] + lb * b[5] + lc * c[5]) / iw;
                    color[i] = texture.sample(u, v) * gray / 255;
                } else {
                    color[i] = gray;
                }
            }
        }
    }

    /**
     * Copies the frame to the screen: on the original 1-bit LCD with a 4x4 ordered dither for the grey
     * shades, in high-resolution mode as real greys. The game always blits the whole 96x65 frame.
     */
    public void blit(Graphics g, int x, int y, int width, int height) {
        int[] out = new int[bw * bh];
        for (int j = 0; j < bh; j++)
            for (int i = 0; i < bw; i++) {
                int c = color[j * bw + i];
                out[j * bw + i] = r > 1 ? c * 0x010101 : c > BAYER[(j & 3) * 4 + (i & 3)] * 16 + 8 ? 0xFFFFFF : 0;
            }
        g.drawScaledRGB(out, bw, bh, x, y, w, h);
    }
}
