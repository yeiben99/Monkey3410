package javax.microedition.lcdui;

import port.Lcd;

public abstract class Canvas extends Displayable {
    public static final int UP = 1, DOWN = 6, LEFT = 2, RIGHT = 5, FIRE = 8,
            GAME_A = 9, GAME_B = 10, GAME_C = 11, GAME_D = 12;
    public static final int KEY_NUM0 = 48, KEY_NUM1 = 49, KEY_NUM2 = 50, KEY_NUM3 = 51, KEY_NUM4 = 52,
            KEY_NUM5 = 53, KEY_NUM6 = 54, KEY_NUM7 = 55, KEY_NUM8 = 56, KEY_NUM9 = 57, KEY_STAR = 42, KEY_POUND = 35;

    // Persistent framebuffer: the game only redraws what changed between frames.
    private Image buf = Image.createImage(Lcd.W, Lcd.H);
    private Graphics g = buf.getGraphics();
    private volatile boolean dirty;

    protected Canvas() {}

    protected abstract void paint(Graphics g);
    protected void keyPressed(int keyCode) {}
    protected void keyReleased(int keyCode) {}
    protected void keyRepeated(int keyCode) {}

    public int getWidth() { return Lcd.W; }
    public int getHeight() { return Lcd.H; }
    public boolean isDoubleBuffered() { return true; }

    public int getGameAction(int keyCode) {
        switch (keyCode) {
            case -1: case KEY_NUM2: return UP;
            case -2: case KEY_NUM8: return DOWN;
            case -3: case KEY_NUM4: return LEFT;
            case -4: case KEY_NUM6: return RIGHT;
            case -5: case KEY_NUM5: return FIRE;
            default: return 0;
        }
    }

    public final void repaint() { dirty = true; }
    public final void repaint(int x, int y, int w, int h) { dirty = true; }

    public final void serviceRepaints() {
        if (!dirty) return;
        dirty = false;
        synchronized (this) {
            if (buf.r != Lcd.res) { // resolution switched: keep the current picture, rescaled
                Image old = buf;
                buf = Image.createImage(Lcd.W, Lcd.H);
                g = buf.getGraphics();
                g.drawImage(old, 0, 0, Graphics.TOP | Graphics.LEFT);
            }
            g.reset();
            paint(g);
        }
        if (Display.isCurrent(this)) Lcd.present(buf.img);
    }

    @Override void shown() { Lcd.present(buf.img); }

    @Override void key(int code, boolean pressed) {
        if (pressed) keyPressed(code);
        else keyReleased(code);
    }
}
