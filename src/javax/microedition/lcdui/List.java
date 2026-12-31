package javax.microedition.lcdui;

import java.util.Vector;

public class List extends Screen {
    public static final Command SELECT_COMMAND = new Command("", Command.SCREEN, 0);

    private final Vector<String> items = new Vector<>();

    public List(String title, int type) { super(title); }

    public int append(String s, Image icon) {
        items.add(s);
        return items.size() - 1;
    }

    public int size() { return items.size(); }
    public String getString(int i) { return items.get(i); }
    public int getSelectedIndex() { return sel; }
    public void setSelectedIndex(int i, boolean selected) { if (selected) sel = i; }

    @Override String[] rows() { return items.toArray(new String[0]); }
    @Override boolean selectable(int row) { return true; }
    @Override void choose(int row) { fire(SELECT_COMMAND); }
}
