package port;

import java.awt.Color;
import java.awt.Dimension;
import java.awt.Graphics2D;
import java.awt.GraphicsEnvironment;
import java.awt.RenderingHints;
import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.awt.image.BufferedImage;
import java.awt.image.DataBufferInt;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashSet;
import java.util.Properties;
import java.util.Set;
import javax.swing.JComponent;
import javax.swing.JFrame;
import javax.swing.SwingUtilities;

/**
 * The Nokia 3410 screen: 96x65 monochrome LCD with green backlight, scaled up in a window.
 * F2 cycles the scaling mode, F3 toggles high-resolution rendering, F11 fullscreen.
 */
public final class Lcd {
    public static final int W = 96, H = 65;
    /** Render resolution multiplier for new buffers: 1 = original pixels, HD = smooth 3D and text. */
    public static volatile int res;
    private static final int HD = 4;
    private static final String[] MODES = {"Scaling: whole pixels", "Scaling: LCD grid", "Scaling: fit to window"};
    private static final int INK = 0x1E2814, LIT = 0xB4D060, DARK = 0x8A967A, BEZEL = 0x141814;
    private static final Path CONFIG = Paths.get(
            System.getenv().getOrDefault("APPDATA", System.getProperty("user.home")), "MunkikisCastles", "display.properties");

    private static volatile int mode;
    private static BufferedImage img = new BufferedImage(W, H, BufferedImage.TYPE_INT_RGB);
    private static int[] gray = new int[W * H];
    private static volatile boolean lit = true;
    private static final Set<Integer> held = new HashSet<>();
    private static JFrame frame;
    private static JComponent view;
    private static String osd;
    private static long osdUntil;
    // Test hooks (test/Record.java): every presented frame, and the key input of the current screen.
    static volatile java.util.function.Consumer<BufferedImage> tap;
    static Input input;

    static {
        Properties p = new Properties();
        try (InputStream in = Files.newInputStream(CONFIG)) {
            p.load(in);
        } catch (Exception ignored) { // first run: defaults
        }
        res = Boolean.parseBoolean(p.getProperty("hd", "true")) ? HD : 1;
        mode = Math.floorMod(Integer.parseInt(p.getProperty("mode", "2").trim()), MODES.length);
    }

    public interface Input { void key(int code, boolean pressed); }

    /** {@code redraw} re-renders the current screen after a resolution change. */
    public static void open(Input input, Runnable onClose, Runnable redraw) {
        Lcd.input = input;
        try {
            SwingUtilities.invokeAndWait(() -> create(input, onClose, redraw));
        } catch (Exception e) {
            throw new RuntimeException(e);
        }
        notice("F2 scaling   F3 high res   F11 fullscreen", 5000);
    }

    private static void create(Input input, Runnable onClose, Runnable redraw) {
        view = new JComponent() {
            @Override protected void paintComponent(java.awt.Graphics g) { paintLcd((Graphics2D) g, getWidth(), getHeight()); }
        };
        view.setPreferredSize(new Dimension(W * 7, H * 7));
        frame = new JFrame("Munkiki's Castles");
        frame.setDefaultCloseOperation(JFrame.DO_NOTHING_ON_CLOSE);
        frame.addWindowListener(new WindowAdapter() {
            @Override public void windowClosing(WindowEvent e) { onClose.run(); }
        });
        frame.addKeyListener(new KeyAdapter() {
            @Override public void keyPressed(KeyEvent e) {
                switch (e.getKeyCode()) {
                    case KeyEvent.VK_F11: toggleFullscreen(); return;
                    case KeyEvent.VK_F2:
                        mode = (mode + 1) % MODES.length;
                        save();
                        notice(MODES[mode], 2000);
                        return;
                    case KeyEvent.VK_F3:
                        res = res == 1 ? HD : 1;
                        save();
                        notice(res == 1 ? "Original resolution (96x65)" : "High resolution", 2000);
                        redraw.run();
                        return;
                }
                int c = code(e);
                if (c != 0 && held.add(c)) input.key(c, true); // phone keys don't auto-repeat
            }
            @Override public void keyReleased(KeyEvent e) {
                int c = code(e);
                if (c != 0 && held.remove(c)) input.key(c, false);
            }
        });
        frame.setFocusTraversalKeysEnabled(false);
        frame.add(view);
        frame.pack();
        frame.setLocationRelativeTo(null);
        frame.setVisible(true);
    }

    private static void paintLcd(Graphics2D g, int cw, int ch) {
        g.setColor(new Color(BEZEL));
        g.fillRect(0, 0, cw, ch);
        int dw, dh;
        if (mode == 2) {
            double s = Math.min(cw / (double) W, ch / (double) H);
            dw = (int) (W * s);
            dh = (int) (H * s);
        } else {
            int s = Math.max(1, Math.min(cw / W, ch / H));
            dw = W * s;
            dh = H * s;
        }
        int x = (cw - dw) / 2, y = (ch - dh) / 2;
        BufferedImage im = img;
        if (dw % im.getWidth() != 0) {
            // Non-integer factor: nearest-neighbour up to the closest integer size, then bilinear for the rest.
            int k = dw / im.getWidth();
            if (k > 1) {
                BufferedImage up = new BufferedImage(im.getWidth() * k, im.getHeight() * k, BufferedImage.TYPE_INT_RGB);
                up.getGraphics().drawImage(im, 0, 0, up.getWidth(), up.getHeight(), null);
                im = up;
            }
            g.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_BILINEAR);
        }
        g.drawImage(im, x, y, dw, dh, null);
        g.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_NEAREST_NEIGHBOR);

        double cell = dw / (double) W;
        if (mode == 1 && cell >= 3) { // gaps between LCD dots
            g.setColor(new Color((lit ? LIT : DARK) & 0xFFFFFF | 0x90000000, true));
            int t = Math.max(1, (int) (cell / 6));
            for (int i = 1; i < W; i++) g.fillRect(x + (int) (i * cell), y, t, dh);
            for (int j = 1; j < H; j++) g.fillRect(x, y + (int) (j * dh / (double) H), dw, t);
        }

        if (osd != null && System.currentTimeMillis() < osdUntil) {
            g.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_ON);
            g.setFont(new java.awt.Font("Segoe UI", java.awt.Font.BOLD, Math.max(12, ch / 28)));
            int tw = g.getFontMetrics().stringWidth(osd), th = g.getFontMetrics().getHeight();
            g.setColor(new Color(0, 0, 0, 170));
            g.fillRoundRect(10, 10, tw + 20, th + 10, 10, 10);
            g.setColor(Color.WHITE);
            g.drawString(osd, 20, 15 + g.getFontMetrics().getAscent());
        }
    }

    private static void notice(String text, int ms) {
        osd = text;
        osdUntil = System.currentTimeMillis() + ms;
        view.repaint();
        javax.swing.Timer t = new javax.swing.Timer(ms + 50, e -> view.repaint());
        t.setRepeats(false);
        t.start();
    }

    private static void save() {
        Properties p = new Properties();
        p.setProperty("hd", String.valueOf(res > 1));
        p.setProperty("mode", String.valueOf(mode));
        try {
            Files.createDirectories(CONFIG.getParent());
            try (OutputStream out = Files.newOutputStream(CONFIG)) {
                p.store(out, "Munkiki's Castles PC");
            }
        } catch (Exception ignored) { // settings are a convenience; never block the game
        }
    }

    private static void toggleFullscreen() {
        var dev = GraphicsEnvironment.getLocalGraphicsEnvironment().getDefaultScreenDevice();
        boolean full = dev.getFullScreenWindow() == frame;
        frame.dispose();
        frame.setUndecorated(!full);
        dev.setFullScreenWindow(full ? null : frame);
        if (full) { frame.pack(); frame.setLocationRelativeTo(null); }
        frame.setVisible(true);
    }

    /** PC key -> Nokia key code. */
    private static int code(KeyEvent e) {
        int k = e.getKeyCode();
        switch (k) {
            case KeyEvent.VK_UP: case KeyEvent.VK_KP_UP: return -1;
            case KeyEvent.VK_DOWN: case KeyEvent.VK_KP_DOWN: return -2;
            case KeyEvent.VK_LEFT: case KeyEvent.VK_KP_LEFT: return -3;
            case KeyEvent.VK_RIGHT: case KeyEvent.VK_KP_RIGHT: return -4;
            case KeyEvent.VK_ENTER: case KeyEvent.VK_SPACE: return -5;
            case KeyEvent.VK_ESCAPE: case KeyEvent.VK_BACK_SPACE: return -7;
            case KeyEvent.VK_MULTIPLY: case KeyEvent.VK_P: return '*';
            case KeyEvent.VK_DIVIDE: case KeyEvent.VK_C: return '#';
            case KeyEvent.VK_Z: return '0';
        }
        if (k >= KeyEvent.VK_0 && k <= KeyEvent.VK_9) return '0' + k - KeyEvent.VK_0;
        if (k >= KeyEvent.VK_NUMPAD0 && k <= KeyEvent.VK_NUMPAD9) return '0' + k - KeyEvent.VK_NUMPAD0;
        return 0;
    }

    /** Shows a frame of any resolution; grey levels blend between LCD ink and background. */
    public static synchronized void present(BufferedImage f) {
        int w = f.getWidth(), h = f.getHeight();
        if (w != img.getWidth() || h != img.getHeight()) {
            img = new BufferedImage(w, h, BufferedImage.TYPE_INT_RGB);
            gray = new int[w * h];
        }
        f.getRGB(0, 0, w, h, gray, 0, w);
        for (int i = 0; i < gray.length; i++) gray[i] = gray[i] >> 8 & 0xFF;
        refresh();
        if (tap != null) tap.accept(f);
    }

    /** Backlight (DeviceControl.setLights). The game blinks it when a castle is completed. */
    public static synchronized void setLit(boolean on) {
        lit = on;
        refresh();
    }

    private static void refresh() {
        int bg = lit ? LIT : DARK;
        int[] px = ((DataBufferInt) img.getRaster().getDataBuffer()).getData();
        for (int i = 0; i < px.length; i++) px[i] = mix(INK, bg, gray[i]);
        if (view != null) view.repaint();
    }

    private static int mix(int a, int b, int t) {
        int r = (a >> 16) + ((b >> 16) - (a >> 16)) * t / 255;
        int g = (a >> 8 & 255) + ((b >> 8 & 255) - (a >> 8 & 255)) * t / 255;
        int bl = (a & 255) + ((b & 255) - (a & 255)) * t / 255;
        return r << 16 | g << 8 | bl;
    }
}
