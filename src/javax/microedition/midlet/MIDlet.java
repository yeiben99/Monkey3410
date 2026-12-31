package javax.microedition.midlet;

public abstract class MIDlet {
    protected MIDlet() {}

    protected abstract void startApp() throws MIDletStateChangeException;
    protected abstract void pauseApp();
    protected abstract void destroyApp(boolean unconditional) throws MIDletStateChangeException;

    public final void notifyDestroyed() { System.exit(0); }
    public final void notifyPaused() {}
    public String getAppProperty(String key) { return null; }

    /** PC port: launcher entry point. */
    public final void launch() throws MIDletStateChangeException { startApp(); }

    /** PC port: window closed. The game saves its state in destroyApp. */
    public final void quit() {
        try {
            destroyApp(true);
        } catch (Exception ignored) {
        }
        System.exit(0);
    }
}
