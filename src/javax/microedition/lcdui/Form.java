package javax.microedition.lcdui;

import java.util.ArrayList;
import java.util.Vector;

public class Form extends Screen {
    private final Vector<Object> items = new Vector<>(); // String or Item
    private ItemStateListener itemListener;
    // Row layout from the last rows() call: which choice group / option each row is (null = text).
    private final ArrayList<ChoiceGroup> rowGroup = new ArrayList<>();
    private final ArrayList<Integer> rowOption = new ArrayList<>();

    public Form(String title) { super(title); }

    public int append(String s) {
        items.add(s);
        return items.size() - 1;
    }

    public int append(Item item) {
        items.add(item);
        return items.size() - 1;
    }

    public int size() { return items.size(); }
    public void setItemStateListener(ItemStateListener l) { itemListener = l; }

    @Override String[] rows() {
        ArrayList<String> rows = new ArrayList<>();
        rowGroup.clear();
        rowOption.clear();
        for (Object o : items.toArray()) {
            if (o instanceof ChoiceGroup) {
                ChoiceGroup cg = (ChoiceGroup) o;
                if (cg.getLabel() != null && !cg.getLabel().isEmpty()) wrap(cg.getLabel(), rows);
                pad(rows);
                for (int i = 0; i < cg.size(); i++) {
                    rows.add((cg.isSelected(i) ? "(•) " : "(  ) ") + cg.getString(i));
                    rowGroup.add(cg);
                    rowOption.add(i);
                }
            } else {
                wrap(o instanceof Item ? ((Item) o).getLabel() : String.valueOf(o), rows);
            }
            pad(rows);
        }
        return rows.toArray(new String[0]);
    }

    private void pad(ArrayList<String> rows) {
        while (rowGroup.size() < rows.size()) {
            rowGroup.add(null);
            rowOption.add(-1);
        }
    }

    @Override boolean selectable(int row) { return row < rowGroup.size() && rowGroup.get(row) != null; }

    @Override void choose(int row) {
        ChoiceGroup cg = rowGroup.get(row);
        cg.setSelectedIndex(rowOption.get(row), true);
        if (itemListener != null) itemListener.itemStateChanged(cg);
    }
}
