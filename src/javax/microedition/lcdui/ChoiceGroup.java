package javax.microedition.lcdui;

import java.util.Vector;

/** Exclusive choice group (the only kind the game uses). */
public class ChoiceGroup extends Item {
    private final Vector<String> items = new Vector<>();
    private int selected;

    public ChoiceGroup(String label, int type) { super(label); }

    public int append(String s, Image icon) {
        items.add(s);
        return items.size() - 1;
    }

    public int size() { return items.size(); }
    public String getString(int i) { return items.get(i); }
    public boolean isSelected(int i) { return selected == i; }
    public int getSelectedIndex() { return selected; }
    public void setSelectedIndex(int i, boolean sel) { if (sel) selected = i; }
}
