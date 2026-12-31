package javax.microedition.lcdui;

import java.awt.image.BufferedImage;
import port.Lcd;

/** Logical size as on the phone; the backing pixels are {@code r} times larger in high-resolution mode. */
public class Image {
    final BufferedImage img;
    final int r;
    private final int w, h;
    private final boolean mutable;

    private Image(BufferedImage img, int r, boolean mutable) {
        this.img = img;
        this.r = r;
        this.w = img.getWidth() / r;
        this.h = img.getHeight() / r;
        this.mutable = mutable;
    }

    public static Image createImage(int w, int h) {
        int r = Lcd.res;
        BufferedImage b = new BufferedImage(w * r, h * r, BufferedImage.TYPE_INT_RGB);
        java.awt.Graphics g = b.getGraphics();
        g.setColor(java.awt.Color.WHITE);
        g.fillRect(0, 0, b.getWidth(), b.getHeight());
        g.dispose();
        return new Image(b, r, true);
    }

    public static Image createImage(Image src) {
        BufferedImage b = new BufferedImage(src.img.getWidth(), src.img.getHeight(), BufferedImage.TYPE_INT_RGB);
        b.getGraphics().drawImage(src.img, 0, 0, null);
        return new Image(b, src.r, false);
    }

    public Graphics getGraphics() {
        if (!mutable) throw new IllegalStateException();
        return new Graphics(img, r);
    }

    public int getWidth() { return w; }
    public int getHeight() { return h; }
    public boolean isMutable() { return mutable; }

    public void getRGB(int[] argb, int offset, int scan, int x, int y, int width, int height) {
        for (int j = 0; j < height; j++)
            for (int i = 0; i < width; i++)
                argb[offset + j * scan + i] = img.getRGB((x + i) * r + r / 2, (y + j) * r + r / 2);
    }
}
