package javax.microedition.lcdui;

import java.awt.Color;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.image.BufferedImage;

/** Draws in phone coordinates; on a high-resolution target everything is scaled by {@code r}. */
public class Graphics {
    public static final int HCENTER = 1, VCENTER = 2, LEFT = 4, RIGHT = 8, TOP = 16, BOTTOM = 32, BASELINE = 64;
    public static final int SOLID = 0, DOTTED = 1;

    private final BufferedImage img;
    private final Graphics2D g;
    private final int r;
    private Font font;
    private int color;

    Graphics(BufferedImage img, int r) {
        this.img = img;
        this.r = r;
        g = img.createGraphics();
        g.scale(r, r);
        boolean smooth = r > 1;
        g.setRenderingHint(RenderingHints.KEY_ANTIALIASING,
                smooth ? RenderingHints.VALUE_ANTIALIAS_ON : RenderingHints.VALUE_ANTIALIAS_OFF);
        g.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING,
                smooth ? RenderingHints.VALUE_TEXT_ANTIALIAS_ON : RenderingHints.VALUE_TEXT_ANTIALIAS_OFF);
        g.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_NEAREST_NEIGHBOR);
        reset();
    }

    void reset() {
        g.setClip(0, 0, img.getWidth() / r, img.getHeight() / r);
        setColor(0);
        font = Font.getDefaultFont();
    }

    public void setColor(int rgb) {
        color = rgb & 0xFFFFFF;
        g.setColor(new Color(color));
    }

    public void setColor(int r, int gr, int b) { setColor(r << 16 | gr << 8 | b); }
    public int getColor() { return color; }
    public void setFont(Font f) { font = f == null ? Font.getDefaultFont() : f; }
    public Font getFont() { return font; }

    public void setClip(int x, int y, int w, int h) { g.setClip(x, y, w, h); }
    public void clipRect(int x, int y, int w, int h) { g.clipRect(x, y, w, h); }

    // Outlines cover the pixel right/below their coordinate, as on the phone; at high resolution
    // the 1-pixel-wide stroke is centred on that pixel instead of straddling its edge.
    private void outline(Runnable draw) {
        if (r > 1) g.translate(0.5, 0.5);
        draw.run();
        if (r > 1) g.translate(-0.5, -0.5);
    }

    public void drawLine(int x1, int y1, int x2, int y2) { outline(() -> g.drawLine(x1, y1, x2, y2)); }
    public void drawRect(int x, int y, int w, int h) { outline(() -> g.drawRect(x, y, w, h)); }
    public void drawArc(int x, int y, int w, int h, int start, int arc) { outline(() -> g.drawArc(x, y, w, h, start, arc)); }
    public void fillRect(int x, int y, int w, int h) { g.fillRect(x, y, w, h); }
    public void fillArc(int x, int y, int w, int h, int start, int arc) { g.fillArc(x, y, w, h, start, arc); }

    public void drawString(String s, int x, int y, int anchor) {
        if ((anchor & HCENTER) != 0) x -= font.stringWidth(s) / 2;
        else if ((anchor & RIGHT) != 0) x -= font.stringWidth(s);
        if ((anchor & BOTTOM) != 0) y -= font.fm.getDescent();
        else if ((anchor & BASELINE) == 0) y += font.fm.getAscent();
        g.setFont(font.awt);
        g.drawString(s, x, y);
    }

    public void drawImage(Image im, int x, int y, int anchor) {
        if ((anchor & HCENTER) != 0) x -= im.getWidth() / 2;
        else if ((anchor & RIGHT) != 0) x -= im.getWidth();
        if ((anchor & VCENTER) != 0) y -= im.getHeight() / 2;
        else if ((anchor & BOTTOM) != 0) y -= im.getHeight();
        g.drawImage(im.img, x, y, im.getWidth(), im.getHeight(), null);
    }

    /** MIDP 2.0 API; also what Nokia DirectGraphics draws through. */
    public void drawRGB(int[] argb, int offset, int scan, int x, int y, int w, int h, boolean alpha) {
        BufferedImage tmp = new BufferedImage(w, h, alpha ? BufferedImage.TYPE_INT_ARGB : BufferedImage.TYPE_INT_RGB);
        tmp.setRGB(0, 0, w, h, argb, offset, scan);
        g.drawImage(tmp, x, y, null);
    }

    /** PC port (M3D): draws a srcW x srcH opaque pixel block into the w x h phone-pixel area. */
    public void drawScaledRGB(int[] rgb, int srcW, int srcH, int x, int y, int w, int h) {
        BufferedImage tmp = new BufferedImage(srcW, srcH, BufferedImage.TYPE_INT_RGB);
        tmp.setRGB(0, 0, srcW, srcH, rgb, 0, srcW);
        g.drawImage(tmp, x, y, w, h, null);
    }
}
