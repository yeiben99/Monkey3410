import java.awt.image.BufferedImage;
import java.io.ByteArrayInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.lang.reflect.Field;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.HashMap;
import java.util.Map;
import java.util.function.Consumer;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import javax.microedition.midlet.MIDlet;

/**
 * Runs the ORIGINAL game (Munkiki.jar on the Java platform layer) deterministically and records every
 * presented frame as 96x65 ink bytes - the reference for the native port's --replay --dump output.
 * Script tokens: T = one game tick, K<code> / R<code> = key press / release.
 *   java -cp build\classes;build\test Record script.txt frames.bin
 *
 * Determinism: this thread holds the game object's monitor, so the game's Timer thread blocks on entry to
 * its synchronized tick method. Call KKM.e() directly once per scripted tick.
 */
public class Record {
    public static void main(String[] args) throws Exception {
        String[] steps = Files.readString(Path.of(args[0])).trim().split("\\s+");
        FileOutputStream out = new FileOutputStream(args[1]);
        System.setProperty("munkiki.mute", "true");
        System.setProperty("microedition.locale", "en");
        port.Lcd.res = 1;

        Field tap = port.Lcd.class.getDeclaredField("tap");
        tap.setAccessible(true);
        tap.set(null, (Consumer<BufferedImage>) f -> {
            byte[] ink = new byte[96 * 65];
            for (int y = 0; y < 65; y++)
                for (int x = 0; x < 96; x++) ink[y * 96 + x] = (byte) ((f.getRGB(x, y) >> 8 & 0xFF) < 128 ? 1 : 0);
            try { out.write(ink); } catch (Exception e) { throw new RuntimeException(e); }
        });

        Map<String, byte[]> files = new HashMap<>();
        try (ZipInputStream z = new ZipInputStream(Record.class.getResourceAsStream("/game.jar"))) {
            for (ZipEntry e; (e = z.getNextEntry()) != null; ) if (!e.isDirectory()) files.put(e.getName(), z.readAllBytes());
        }
        ClassLoader game = new ClassLoader(Record.class.getClassLoader()) {
            @Override protected Class<?> findClass(String name) throws ClassNotFoundException {
                byte[] b = files.get(name.replace('.', '/') + ".class");
                if (b == null) throw new ClassNotFoundException(name);
                return defineClass(name, b, 0, b.length);
            }
            @Override public InputStream getResourceAsStream(String name) {
                byte[] b = files.get(name.startsWith("/") ? name.substring(1) : name);
                return b == null ? null : new ByteArrayInputStream(b);
            }
        };
        MIDlet m = (MIDlet) game.loadClass("KKM").getDeclaredConstructor().newInstance();
        Field inputField = port.Lcd.class.getDeclaredField("input");
        inputField.setAccessible(true);

        synchronized (m) {
            m.launch();
            // d.run() is synchronized on the task held by the timer thread, so invoke
            // the MIDlet's actual tick method under its reentrant monitor instead.
            var tick = m.getClass().getDeclaredMethod("e");
            tick.setAccessible(true);
            port.Lcd.Input input = (port.Lcd.Input) inputField.get(null);
            for (String s : steps) {
                char c = s.charAt(0);
                if (c == 'T') {
                    tick.invoke(m);
                } else if (c == 'K' || c == 'R') {
                    input.key(Integer.parseInt(s.substring(1)), c == 'K');
                }
            }
            out.close();
            System.exit(0); // still holding the monitor: no tick after the script
        }
    }
}
