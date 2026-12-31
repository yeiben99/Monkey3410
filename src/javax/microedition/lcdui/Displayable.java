package javax.microedition.lcdui;

import java.util.Vector;

public abstract class Displayable {
    final Vector<Command> commands = new Vector<>();
    CommandListener listener;

    public void addCommand(Command c) { if (!commands.contains(c)) commands.add(c); }
    public void removeCommand(Command c) { commands.remove(c); }
    public void setCommandListener(CommandListener l) { listener = l; }

    void fire(Command c) { if (c != null && listener != null) listener.commandAction(c, this); }

    /** First added command whose type is one of {@code types}. */
    Command command(int... types) {
        for (Command c : commands.toArray(new Command[0]))
            for (int t : types) if (c.getCommandType() == t) return c;
        return null;
    }

    abstract void shown();
    /** Render resolution changed; canvases pick it up on their next frame. */
    void redraw() {}
    abstract void key(int code, boolean pressed);
}
