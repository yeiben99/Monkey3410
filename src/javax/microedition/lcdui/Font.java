package javax.microedition.lcdui;

import java.awt.FontMetrics;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.image.BufferedImage;

public class Font {
    public static final int FACE_SYSTEM = 0, FACE_MONOSPACE = 32, FACE_PROPORTIONAL = 64;
    public static final int STYLE_PLAIN = 0, STYLE_BOLD = 1, STYLE_ITALIC = 2, STYLE_UNDERLINED = 4;
    public static final int SIZE_SMALL = 8, SIZE_MEDIUM = 0, SIZE_LARGE = 16;

    // Pixel sizes tuned to the 3410's 96x65 layouts (rendered without anti-aliasing).
    private static final String FACE = "Tahoma";
    private static final Graphics2D METRICS = new BufferedImage(1, 1, BufferedImage.TYPE_INT_RGB).createGraphics();
    static {
        METRICS.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_OFF);
    }

    private static final Font DEFAULT = new Font(STYLE_PLAIN, SIZE_MEDIUM);

    final java.awt.Font awt;
    final FontMetrics fm;
    private final int style, size;

    private Font(int style, int size) {
        this(style, size, size == SIZE_SMALL ? 10 : size == SIZE_LARGE ? 15 : 11);
    }

    private Font(int style, int size, int px) {
        this.style = style;
        this.size = size;
        int awtStyle = (style & STYLE_BOLD) != 0 || size == SIZE_LARGE ? java.awt.Font.BOLD : java.awt.Font.PLAIN;
        awt = new java.awt.Font(FACE, awtStyle, px);
        fm = METRICS.getFontMetrics(awt);
    }

    /** Menu screens use a tighter font so three rows fit between title and softkey. */
    static Font menu(int style) { return new Font(style, SIZE_SMALL, 9); }

    public static Font getFont(int face, int style, int size) { return new Font(style, size); }
    public static Font getDefaultFont() { return DEFAULT; }

    public int getHeight() { return fm.getHeight(); }
    public int getBaselinePosition() { return fm.getAscent(); }
    public int charWidth(char c) { return fm.charWidth(c); }
    public int stringWidth(String s) { return fm.stringWidth(s); }
    public int getStyle() { return style; }
    public int getSize() { return size; }
    public int getFace() { return FACE_PROPORTIONAL; }
}
