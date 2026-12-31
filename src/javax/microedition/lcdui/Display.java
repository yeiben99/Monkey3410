package javax.microedition.lcdui;

import javax.microedition.midlet.MIDlet;
import port.Lcd;

public class Display {
    private static Display instance;
    private volatile Displayable current;

    private Display(MIDlet m) {
        Lcd.open((code, pressed) -> {
            Displayable d = current;
            if (d != null) d.key(code, pressed);
        }, m::quit, () -> {
            Displayable d = current;
            if (d != null) d.redraw();
        });
    }

    public static synchronized Display getDisplay(MIDlet m) {
        if (instance == null) instance = new Display(m);
        return instance;
    }

    static boolean isCurrent(Displayable d) { return instance != null && instance.current == d; }

    public Displayable getCurrent() { return current; }

    public void setCurrent(Displayable d) {
        current = d;
        if (d != null) d.shown();
    }
}
