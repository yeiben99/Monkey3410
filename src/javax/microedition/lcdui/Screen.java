package javax.microedition.lcdui;

import java.util.ArrayList;
import port.Lcd;

/** High-level screens drawn Nokia-style: title, scrolling rows, one softkey label at the bottom. */
public abstract class Screen extends Displayable {
    private static final Font FONT = Font.menu(Font.STYLE_PLAIN);
    private static final Font TITLE = Font.menu(Font.STYLE_BOLD);
    private static Image buf;

    private String title;
    int sel = -1;
    private int top;

    Screen(String title) { this.title = title; }

    public String getTitle() { return title; }
    public void setTitle(String t) { title = t; }

    abstract String[] rows();
    abstract boolean selectable(int row);
    abstract void choose(int row);

    @Override void shown() {
        String[] r = rows();
        if (sel < 0 || sel >= r.length || !selectable(sel)) sel = step(r.length, -1, 1);
        top = 0;
        render();
    }

    @Override void key(int code, boolean pressed) {
        if (!pressed) return;
        int n = rows().length;
        if (code == -1 || code == '2') move(n, -1);
        else if (code == -2 || code == '8') move(n, 1);
        else if (code == -5 || code == -6 || code == '5') {
            if (sel >= 0) choose(sel);
            else fire(command(Command.OK, Command.SCREEN, Command.ITEM));
        } else if (code == -7) {
            fire(command(Command.BACK, Command.EXIT, Command.CANCEL, Command.STOP));
        }
        if (Display.isCurrent(this)) render();
    }

    /** Next selectable row from {@code from} in direction {@code d}, wrapping; -1 if none. */
    private int step(int n, int from, int d) {
        for (int i = 1; i <= n; i++) {
            int r = Math.floorMod(from + d * i, n);
            if (selectable(r)) return r;
        }
        return -1;
    }

    private void move(int n, int d) {
        if (sel >= 0) sel = step(n, sel, d);
        else top += d; // plain text: scroll
    }

    @Override void redraw() { render(); }

    void render() {
        String[] rows = rows();
        if (buf == null || buf.r != Lcd.res) buf = Image.createImage(Lcd.W, Lcd.H);
        Graphics g = buf.getGraphics();
        g.setColor(0xFFFFFF);
        g.fillRect(0, 0, Lcd.W, Lcd.H);
        g.setColor(0);
        int y = 0;
        if (title != null && !title.isEmpty()) {
            g.setFont(TITLE);
            g.drawString(title, Lcd.W / 2, 0, Graphics.TOP | Graphics.HCENTER);
            y = TITLE.getHeight();
            g.drawLine(0, y, Lcd.W, y);
            y += 2;
        }
        int h = FONT.getHeight();
        int bottom = Lcd.H - h;
        g.setFont(FONT);
        g.drawString(sel >= 0 ? "Select" : command(Command.OK, Command.SCREEN, Command.ITEM) != null ? "OK" : "Back",
                Lcd.W / 2, Lcd.H, Graphics.BOTTOM | Graphics.HCENTER);

        int visible = Math.max(1, (bottom - y) / h);
        if (sel >= 0) {
            if (sel < top) top = sel > 0 && !selectable(sel - 1) ? sel - 1 : sel; // keep a group's label in view
            if (sel >= top + visible) top = sel - visible + 1;
        }
        top = Math.max(0, Math.min(top, rows.length - visible));

        g.setClip(0, y, Lcd.W, bottom - y);
        for (int i = top; i < rows.length && i < top + visible; i++, y += h) {
            if (i == sel) {
                g.fillRect(0, y, Lcd.W, h);
                g.setColor(0xFFFFFF);
            }
            g.drawString(rows[i], 2, y, Graphics.TOP | Graphics.LEFT);
            g.setColor(0);
        }
        if (top > 0) g.drawString("▲", Lcd.W - 1, bottom - visible * h, Graphics.TOP | Graphics.RIGHT);
        if (top + visible < rows.length) g.drawString("▼", Lcd.W - 1, bottom, Graphics.BOTTOM | Graphics.RIGHT);
        Lcd.present(buf.img);
    }

    /** Word-wraps text to the screen width. */
    static void wrap(String text, ArrayList<String> out) {
        for (String para : text.split("\n")) {
            StringBuilder line = new StringBuilder();
            for (String word : para.split(" ")) {
                String next = line.length() == 0 ? word : line + " " + word;
                if (FONT.stringWidth(next) > Lcd.W - 8 && line.length() > 0) {
                    out.add(line.toString());
                    line.setLength(0);
                    line.append(word);
                } else {
                    line.setLength(0);
                    line.append(next);
                }
            }
            out.add(line.toString());
        }
    }
}
