import java.awt.Component;
import java.awt.event.KeyEvent;
import java.awt.image.BufferedImage;
import java.io.File;
import java.lang.reflect.Field;
import javax.imageio.ImageIO;
import javax.swing.JComponent;
import javax.swing.JFrame;
import javax.swing.SwingUtilities;

/**
 * Test driver: launches the game, then runs steps:
 * w500 wait ms, kUP / kENTER / kF2 tap a key, sNAME save the LCD frame, vNAME save the window as drawn.
 * Run: java -cp build\classes;build\test -Dout=DIR Drive w3500 sTitle kENTER ...
 */
public class Drive {
    public static void main(String[] args) throws Exception {
        String out = System.getProperty("out", ".");
        new Thread(() -> {
            try { port.Main.main(new String[0]); } catch (Exception e) { e.printStackTrace(); }
        }).start();
        Thread.sleep(1500);
        JFrame frame = (JFrame) field("frame").get(null);
        JComponent view = (JComponent) field("view").get(null);
        for (String s : args) {
            char c = s.charAt(0);
            String v = s.substring(1);
            if (c == 'w') Thread.sleep(Long.parseLong(v));
            else if (c == 's') {
                BufferedImage img = (BufferedImage) field("img").get(null);
                int k = Math.max(1, 384 / img.getWidth());
                BufferedImage big = new BufferedImage(img.getWidth() * k, img.getHeight() * k, BufferedImage.TYPE_INT_RGB);
                big.getGraphics().drawImage(img, 0, 0, big.getWidth(), big.getHeight(), null);
                ImageIO.write(big, "png", new File(out, v + ".png"));
            } else if (c == 'v') {
                BufferedImage shot = new BufferedImage(view.getWidth(), view.getHeight(), BufferedImage.TYPE_INT_RGB);
                SwingUtilities.invokeAndWait(() -> view.paint(shot.getGraphics()));
                ImageIO.write(shot, "png", new File(out, v + ".png"));
            } else if (c == 'k') {
                int code = (int) KeyEvent.class.getField("VK_" + v).get(null);
                post(frame, KeyEvent.KEY_PRESSED, code);
                Thread.sleep(120);
                post(frame, KeyEvent.KEY_RELEASED, code);
            }
        }
        System.exit(0);
    }

    static Field field(String name) throws Exception {
        Field f = port.Lcd.class.getDeclaredField(name);
        f.setAccessible(true);
        return f;
    }

    static void post(Component f, int id, int code) throws Exception {
        SwingUtilities.invokeAndWait(() -> f.dispatchEvent(new KeyEvent(f, id, System.currentTimeMillis(), 0, code, KeyEvent.CHAR_UNDEFINED)));
    }
}
