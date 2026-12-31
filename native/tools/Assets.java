import java.awt.Color;
import java.awt.FontMetrics;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.image.BufferedImage;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.FileOutputStream;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.TreeSet;
import java.util.zip.ZipFile;
import javax.imageio.ImageIO;

/**
 * One-off generator for the native port's embedded assets, so its 1x text and arcs are pixel-identical
 * to the Java version (AWT, Tahoma, no anti-aliasing). Also converts the custom translations in lang\.
 * Run from native\:
 *   java tools\Assets.java ..\..\Munkiki.jar src\assets.h res\icon.ico
 */
public class Assets {
    // Same fonts as the Java port: game small/medium/large, then the menu-screen fonts.
    static final int[][] FONTS = {{10, 0}, {11, 0}, {15, 1}, {9, 0}, {9, 1}};
    // drawArc calls the game makes: w, h, start, arc.
    static final int[][] ARCS = {{20, 20, 0, 180}, {6, 6, 0, 180}, {20, 20, 180, 180}, {6, 6, 180, 180}};

    public static void main(String[] a) throws Exception {
        TreeSet<Character> chars = new TreeSet<>();
        for (char c = 32; c < 127; c++) chars.add(c);
        for (char c : new char[]{0x25b2, 0x25bc, 0x2022}) chars.add(c); // menu arrows, radio bullet
        byte[] titleData;
        try (ZipFile jar = new ZipFile(a[0])) {
            for (String lang : new String[]{"en", "hu-HU", "pl-PL", "ro-RO"}) {
                DataInputStream in = new DataInputStream(jar.getInputStream(jar.getEntry(lang)));
                for (int i = 0; i < 27; i++) for (char c : in.readUTF().toCharArray()) chars.add(c);
            }
            titleData = jar.getInputStream(jar.getEntry("d")).readAllBytes();
        }

        // Custom translations (lang\*.txt, 27 lines) -> the game's own string format, in res\lang.
        Files.createDirectories(Path.of("res", "lang"));
        for (String code : new String[]{"es", "fr", "de", "it"}) {
            List<String> lines = Files.readAllLines(Path.of("lang", code + ".txt"), StandardCharsets.UTF_8);
            if (lines.size() != 27) throw new IllegalStateException(code + ".txt needs 27 lines, has " + lines.size());
            for (int i : new int[]{4, 5, 6, 17})
                if (!lines.get(i).contains("%N")) throw new IllegalStateException(code + ".txt line " + (i + 1) + " needs %N");
            try (DataOutputStream out = new DataOutputStream(new FileOutputStream(Path.of("res", "lang", code).toFile()))) {
                for (String s : lines) {
                    out.writeUTF(s);
                    for (char c : s.toCharArray()) chars.add(c);
                }
            }
        }

        Graphics2D metrics = new BufferedImage(1, 1, BufferedImage.TYPE_INT_RGB).createGraphics();
        metrics.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_OFF);
        StringBuilder glyphs = new StringBuilder(), fonts = new StringBuilder();
        ByteArrayOutputStream bits = new ByteArrayOutputStream();
        int glyphIndex = 0;
        for (int[] f : FONTS) {
            java.awt.Font font = new java.awt.Font("Tahoma", f[1] == 1 ? java.awt.Font.BOLD : java.awt.Font.PLAIN, f[0]);
            FontMetrics fm = metrics.getFontMetrics(font);
            int first = glyphIndex;
            for (char c : chars) {
                int pad = f[0], adv = fm.charWidth(c);
                BufferedImage img = new BufferedImage(adv + 2 * pad, fm.getHeight() + 2 * pad, BufferedImage.TYPE_INT_RGB);
                Graphics2D g = img.createGraphics();
                g.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_OFF);
                g.setColor(Color.WHITE);
                g.fillRect(0, 0, img.getWidth(), img.getHeight());
                g.setColor(Color.BLACK);
                g.setFont(font);
                g.drawString(String.valueOf(c), pad, pad + fm.getAscent());
                int x0 = img.getWidth(), y0 = img.getHeight(), x1 = -1, y1 = -1;
                for (int y = 0; y < img.getHeight(); y++)
                    for (int x = 0; x < img.getWidth(); x++)
                        if ((img.getRGB(x, y) & 0xFF) < 128) {
                            x0 = Math.min(x0, x); x1 = Math.max(x1, x);
                            y0 = Math.min(y0, y); y1 = Math.max(y1, y);
                        }
                int w = x1 < 0 ? 0 : x1 - x0 + 1, h = x1 < 0 ? 0 : y1 - y0 + 1;
                glyphs.append(String.format("{%d,%d,%d,%d,%d,%d,%d},", (int) c, adv,
                        w == 0 ? 0 : x0 - pad, w == 0 ? 0 : y0 - pad - fm.getAscent(), w, h, bits.size()));
                for (int y = 0; y < h; y++) {
                    int acc = 0, n = 0;
                    for (int x = 0; x < w; x++) {
                        acc = acc << 1 | ((img.getRGB(x0 + x, y0 + y) & 0xFF) < 128 ? 1 : 0);
                        if (++n == 8) { bits.write(acc); acc = 0; n = 0; }
                    }
                    if (n > 0) bits.write(acc << (8 - n));
                }
                glyphIndex++;
            }
            fonts.append(String.format("{%d,%d,%d,%d,%d,%d,%d},", f[0], f[1], fm.getAscent(), fm.getDescent(),
                    fm.getHeight(), first, glyphIndex - first));
        }

        StringBuilder arcs = new StringBuilder(), arcPts = new StringBuilder();
        int pts = 0;
        for (int[] arc : ARCS) {
            BufferedImage img = new BufferedImage(64, 64, BufferedImage.TYPE_INT_RGB);
            Graphics2D g = img.createGraphics();
            g.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_OFF);
            g.setColor(Color.WHITE);
            g.fillRect(0, 0, 64, 64);
            g.setColor(Color.BLACK);
            g.drawArc(16, 16, arc[0], arc[1], arc[2], arc[3]);
            int first = pts;
            for (int y = 0; y < 64; y++)
                for (int x = 0; x < 64; x++)
                    if ((img.getRGB(x, y) & 0xFF) < 128) { arcPts.append(x - 16).append(',').append(y - 16).append(','); pts++; }
            arcs.append(String.format("{%d,%d,%d,%d,%d,%d},", arc[0], arc[1], arc[2], arc[3], first, pts - first));
        }

        try (PrintWriter out = new PrintWriter(a[1], StandardCharsets.UTF_8)) {
            out.println("// Generated by tools/Assets.java - AWT/Tahoma renderings used by the Java version. Do not edit.");
            out.println("#pragma once");
            out.println("#include <cstdint>");
            out.println("struct AtlasGlyph { uint16_t ch; int8_t adv, dx, dy; uint8_t w, h; uint32_t bits; };");
            out.println("struct AtlasFont { int px, bold, ascent, descent, height, first, count; };");
            out.println("struct AtlasArc { int w, h, start, arc, first, count; };");
            out.println("static const AtlasFont ATLAS_FONTS[] = {" + fonts + "};");
            out.println("static const AtlasGlyph ATLAS_GLYPHS[] = {" + glyphs + "};");
            out.print("static const uint8_t ATLAS_BITS[] = {");
            byte[] b = bits.toByteArray();
            for (int i = 0; i < b.length; i++) out.print((i % 32 == 0 ? "\n" : "") + (b[i] & 0xFF) + ",");
            out.println("};");
            out.println("static const AtlasArc ATLAS_ARCS[] = {" + arcs + "};");
            out.println("static const int8_t ATLAS_ARC_PTS[] = {" + arcPts + "};");
        }

        writeIcon(titleData, a[2]);
    }

    /** Munkiki's face from the title screen (1-bit image at offset 3311 of /d), in LCD colours. */
    static void writeIcon(byte[] d, String path) throws Exception {
        int o = 3311, w = (d[o] & 255) | (d[o + 1] & 255) << 8, scan = (w + 7) / 8;
        int cx = 29, cy = 33, size = 34; // face crop
        BufferedImage face = new BufferedImage(size, size, BufferedImage.TYPE_INT_ARGB);
        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++) {
                int sx = cx + x, sy = cy + y;
                boolean ink = sy < 65 && (d[o + 4 + sy * scan + (sx >> 3)] >> (7 - (sx & 7)) & 1) != 0;
                face.setRGB(x, y, ink ? 0xFF1E2814 : 0xFFB4D060);
            }
        int[] sizes = {256, 48, 32, 16};
        byte[][] pngs = new byte[sizes.length][];
        for (int i = 0; i < sizes.length; i++) {
            BufferedImage s = new BufferedImage(sizes[i], sizes[i], BufferedImage.TYPE_INT_ARGB);
            Graphics2D g = s.createGraphics();
            g.setRenderingHint(RenderingHints.KEY_INTERPOLATION,
                    sizes[i] >= size ? RenderingHints.VALUE_INTERPOLATION_NEAREST_NEIGHBOR : RenderingHints.VALUE_INTERPOLATION_BICUBIC);
            g.drawImage(face, 0, 0, sizes[i], sizes[i], null);
            ByteArrayOutputStream png = new ByteArrayOutputStream();
            ImageIO.write(s, "png", png);
            pngs[i] = png.toByteArray();
        }
        try (FileOutputStream out = new FileOutputStream(path)) {
            ByteArrayOutputStream h = new ByteArrayOutputStream();
            le(h, 0, 2); le(h, 1, 2); le(h, sizes.length, 2);
            int offset = 6 + 16 * sizes.length;
            for (int i = 0; i < sizes.length; i++) {
                h.write(sizes[i] & 255); h.write(sizes[i] & 255); h.write(0); h.write(0);
                le(h, 1, 2); le(h, 32, 2); le(h, pngs[i].length, 4); le(h, offset, 4);
                offset += pngs[i].length;
            }
            out.write(h.toByteArray());
            for (byte[] p : pngs) out.write(p);
        }
    }

    static void le(ByteArrayOutputStream o, int v, int n) { for (int i = 0; i < n; i++) o.write(v >> (8 * i) & 255); }
}
