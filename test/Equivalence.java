import java.awt.image.BufferedImage;
import java.io.File;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;
import javax.imageio.ImageIO;

/**
 * Native port vs original: plays the same key scripts on the original game (Record, Java) and on
 * "Munkiki's Castles.exe --replay", each with fresh save data, and requires every frame to be identical.
 *   java -cp build\classes;build\test Equivalence [work dir]
 * Exit code 0 = all identical. On a mismatch, both frames are saved as PNG in the work dir.
 */
public class Equivalence {
    static final int FRAME = 96 * 65;
    static final int[] KEYS = {-1, -2, -3, -4, -5, -5, -5, '0', '2', '4', '5', '6', '8', '*', '#', '1', '3', '7', '9'};

    public static void main(String[] args) throws Exception {
        Path work = Path.of(args.length > 0 ? args[0] : "build/equivalence");
        Files.createDirectories(work);
        List<String[]> scripts = new ArrayList<>();
        scripts.add(new String[]{"menus", menus(), "0"});
        scripts.add(new String[]{"play", play(), "0"});
        for (int seed = 1; seed <= 6; seed++) scripts.add(new String[]{"random" + seed, random(seed, 1300, false), "0"});
        // Later castles (more block types): unlock level select by saving "reached level N" first.
        for (int level : new int[]{10, 20, 26, 30})
            scripts.add(new String[]{"level" + level, random(level, 1500, true), String.valueOf(level)});

        String only = System.getProperty("only"); // e.g. -Donly=random5 to re-run one script
        if (only != null) scripts.removeIf(s -> !s[0].equals(only));

        ExecutorService pool = Executors.newFixedThreadPool(4);
        List<Future<String>> results = new ArrayList<>();
        for (String[] s : scripts) results.add(pool.submit(() -> run(work, s[0], s[1], Integer.parseInt(s[2]))));
        boolean ok = true;
        for (Future<String> r : results) {
            String line;
            try {
                line = r.get();
            } catch (Exception e) {
                line = "FAIL " + e.getCause();
            }
            System.out.println(line);
            ok &= line.startsWith("OK");
        }
        pool.shutdown();
        System.out.println(ok ? "ALL IDENTICAL" : "MISMATCH");
        System.exit(ok ? 0 : 1);
    }

    static String run(Path work, String name, String script, int level) throws Exception {
        Path s = work.resolve(name + ".txt"), ref = work.resolve(name + ".java.bin"), nat = work.resolve(name + ".native.bin");
        Files.writeString(s, script);
        Path exe = Path.of(System.getProperty("exe", "Munkiki's Castles.exe")).toAbsolutePath(); // run from PC\
        exec(work.resolve(name + ".java.save"), level, List.of(Path.of(System.getProperty("java.home"), "bin", "java").toString(),
                "-cp", System.getProperty("java.class.path"), "Record", s.toString(), ref.toString()));
        exec(work.resolve(name + ".native.save"), level, List.of(exe.toString(), "--replay", s.toString(), "--dump", nat.toString()));

        byte[] a = Files.readAllBytes(ref), b = Files.readAllBytes(nat);
        int frames = Math.min(a.length, b.length) / FRAME;
        for (int f = 0; f < frames; f++) {
            int diff = 0;
            for (int i = 0; i < FRAME; i++) if (a[f * FRAME + i] != b[f * FRAME + i]) diff++;
            if (diff > 0) {
                png(a, f, work.resolve(name + "_" + f + "_java.png"));
                png(b, f, work.resolve(name + "_" + f + "_native.png"));
                return String.format("FAIL %-8s frame %d of %d: %d pixels differ", name, f, a.length / FRAME, diff);
            }
        }
        if (a.length != b.length)
            return String.format("FAIL %-8s frame count %d (original) vs %d (native)", name, a.length / FRAME, b.length / FRAME);
        return String.format("OK   %-8s %d frames identical", name, frames);
    }

    static void exec(Path saveDir, int level, List<String> cmd) throws Exception {
        deleteTree(saveDir.toFile());
        Files.createDirectories(saveDir.resolve("MunkikisCastles"));
        if (level > 0) // OPT record {sound, lights, highest level}, in the shared .rms format
            Files.write(saveDir.resolve("MunkikisCastles").resolve("OPT.rms"), new byte[]{0, 0, 0, 1, 0, 0, 0, 3, 1, 1, (byte) level});
        ProcessBuilder pb = new ProcessBuilder(cmd).inheritIO();
        pb.environment().put("APPDATA", saveDir.toAbsolutePath().toString());
        if (pb.start().waitFor() != 0) throw new RuntimeException("failed: " + cmd);
    }

    static void deleteTree(File f) {
        File[] kids = f.listFiles();
        if (kids != null) for (File k : kids) deleteTree(k);
        f.delete();
    }

    static void png(byte[] frames, int f, Path out) throws Exception {
        BufferedImage img = new BufferedImage(96 * 4, 65 * 4, BufferedImage.TYPE_INT_RGB);
        for (int y = 0; y < 65 * 4; y++)
            for (int x = 0; x < 96 * 4; x++) img.setRGB(x, y, frames[f * FRAME + y / 4 * 96 + x / 4] != 0 ? 0x1E2814 : 0xB4D060);
        ImageIO.write(img, "png", out.toFile());
    }

    // ---- scripts ----

    static StringBuilder ticks(StringBuilder s, int n) {
        for (int i = 0; i < n; i++) s.append("T ");
        return s;
    }

    static StringBuilder tap(StringBuilder s, int code) { return s.append('K').append(code).append(" R").append(code).append(' '); }

    /** Title, high scores, every instructions page, options toggles. */
    static String menus() {
        StringBuilder s = ticks(new StringBuilder(), 30);
        tap(s, -2); tap(s, -5); ticks(s, 70);                       // high scores, returns by itself
        tap(s, -2); tap(s, -2); tap(s, -5);                         // instructions
        for (int i = 0; i < 20; i++) { tap(s, -2); tap(s, -1); tap(s, -5); ticks(s, 3); }
        ticks(s, 60);
        tap(s, -1); tap(s, -5);                                     // options (wraps to the last entry)
        for (int i = 0; i < 6; i++) { tap(s, -2); tap(s, -5); }
        tap(s, -7);
        return s.toString();
    }

    /** New game into level 1, walking around, look mode, pause menu, restart. */
    static String play() {
        StringBuilder s = ticks(new StringBuilder(), 30);
        tap(s, -5); ticks(s, 5);                                    // new game: intro text
        tap(s, -5); ticks(s, 60);                                   // level map animation
        tap(s, -5); ticks(s, 5);                                    // level intro
        tap(s, -5); ticks(s, 30);
        int[] moves = {-1, -1, -4, -1, -3, -3, -1, -5, -1, -1, -2, -4, -1, '0', -1, -5, -3, -1, -1};
        for (int m : moves) { s.append('K').append(m).append(' '); ticks(s, 6); s.append('R').append(m).append(' '); ticks(s, 8); }
        tap(s, '#'); ticks(s, 3);                                   // look mode
        for (int m : new int[]{-1, -1, -3, -4, -2}) { s.append('K').append(m).append(' '); ticks(s, 4); s.append('R').append(m).append(' '); }
        tap(s, '#'); ticks(s, 5);
        tap(s, '*'); ticks(s, 2);                                   // pause menu
        tap(s, -5); ticks(s, 10);                                   // back to game
        tap(s, '*'); ticks(s, 2); tap(s, -2); tap(s, -5); ticks(s, 40); // restart level
        return s.toString();
    }

    /**
     * Random presses/releases between ticks: broad coverage of the level logic. Esc is rare (it can quit).
     * With levelSelect, first picks "New game" then the unlocked level.
     */
    static String random(int seed, int steps, boolean levelSelect) {
        Random r = new Random(seed);
        StringBuilder s = ticks(new StringBuilder(), 30);
        if (levelSelect) {
            tap(s, -5); tap(s, -2); tap(s, -5); ticks(s, 5);       // New game -> level N
            tap(s, -5); ticks(s, 60); tap(s, -5); ticks(s, 5); tap(s, -5); ticks(s, 10);
        }
        Set<Integer> held = new HashSet<>();
        for (int i = 0; i < steps; i++) {
            int p = r.nextInt(100);
            if (p < 65) {
                s.append("T ");
            } else if (p < 82 || held.isEmpty()) {
                int k = r.nextInt(200) == 0 ? -7 : KEYS[r.nextInt(KEYS.length)];
                if (held.add(k)) s.append('K').append(k).append(' ');
            } else {
                int k = held.iterator().next();
                held.remove(k);
                s.append('R').append(k).append(' ');
            }
        }
        return s.toString();
    }
}
