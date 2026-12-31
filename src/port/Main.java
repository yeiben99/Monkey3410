package port;

import java.io.ByteArrayInputStream;
import java.io.InputStream;
import java.util.HashMap;
import java.util.Locale;
import java.util.Map;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import javax.microedition.midlet.MIDlet;

/** Loads the untouched original Munkiki.jar (embedded as /game.jar) and starts its MIDlet. */
public final class Main {
    public static void main(String[] args) throws Exception {
        // The game picks /hu-HU, /pl-PL, /ro-RO or falls back to /en.
        System.setProperty("microedition.locale", Locale.getDefault().toLanguageTag());

        Map<String, byte[]> files = new HashMap<>();
        try (ZipInputStream z = new ZipInputStream(Main.class.getResourceAsStream("/game.jar"))) {
            for (ZipEntry e; (e = z.getNextEntry()) != null; )
                if (!e.isDirectory()) files.put(e.getName(), z.readAllBytes());
        }

        ClassLoader game = new ClassLoader(Main.class.getClassLoader()) {
            @Override protected Class<?> findClass(String name) throws ClassNotFoundException {
                byte[] b = files.get(name.replace('.', '/') + ".class");
                if (b == null) throw new ClassNotFoundException(name);
                return defineClass(name, b, 0, b.length);
            }

            // In-memory streams: the game assumes read(byte[]) always fills the buffer, like on the phone.
            @Override public InputStream getResourceAsStream(String name) {
                byte[] b = files.get(name.startsWith("/") ? name.substring(1) : name);
                return b == null ? null : new ByteArrayInputStream(b);
            }
        };

        MIDlet m = (MIDlet) game.loadClass("KKM").getDeclaredConstructor().newInstance();
        m.launch();
    }
}
