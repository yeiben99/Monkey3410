// The Nokia 3410 platform (MIDP 1.0 + Nokia UI + M3D) re-implemented natively, with the same
// names as the Java APIs so the translated game reads like the original.
#pragma once
#include "jlang.h"
#include <functional>

class Image;
class Graphics;
typedef std::shared_ptr<Image> ImageRef;

namespace Lcd {
const int W = 96, H = 65;
extern volatile int res;  // render resolution of new buffers: 1 = original, 4 = high resolution
void present(const Image& frame);
void setLit(bool on);
}  // namespace Lcd

class Font {
public:
    enum { FACE_PROPORTIONAL = 64, STYLE_PLAIN = 0, STYLE_BOLD = 1, SIZE_SMALL = 8, SIZE_MEDIUM = 0, SIZE_LARGE = 16 };
    static Font* getFont(int face, int style, int size);
    static Font* getDefaultFont();
    static Font* menu(int style);  // tighter font for menu screens
    int getHeight() const;
    int getBaselinePosition() const;
    int getDescent() const;
    int charWidth(jchar c) const;
    int stringWidth(const String& s) const;
    const int idx;  // font in the embedded atlas
    explicit Font(int idx) : idx(idx) {}
};

class Image {
public:
    const int w, h, r;  // logical size and pixel scale
    // (w*r) x (h*r) pixels: a grey level 0..255 (shown in LCD colours), or COLOR | 0xRRGGBB (shown as is).
    std::vector<uint32_t> px;
    static const uint32_t COLOR = 0x01000000;
    const bool mutable_;
    Image(int w, int h, int r, bool m) : w(w), h(h), r(r), px((size_t)w * r * h * r, 255), mutable_(m) {}
    static ImageRef createImage(int w, int h);
    static ImageRef createImage(const ImageRef& src);
    Graphics getGraphics();
    int getWidth() const { return w; }
    int getHeight() const { return h; }
    uint8_t sample(int x, int y) const { return grey(px[(size_t)(y * r + r / 2) * w * r + x * r + r / 2]); }
    static uint8_t grey(uint32_t p) {
        return (p & COLOR) ? (uint8_t)(((p >> 16 & 255) + (p >> 8 & 255) + (p & 255)) / 3) : (uint8_t)p;
    }
};

class Graphics {
public:
    enum { HCENTER = 1, VCENTER = 2, LEFT = 4, RIGHT = 8, TOP = 16, BOTTOM = 32, BASELINE = 64 };
    explicit Graphics(Image* target);
    void reset();
    void setColor(int rgb);
    void setFont(Font* f);
    void setClip(int x, int y, int w, int h);
    void drawLine(int x1, int y1, int x2, int y2);
    void drawRect(int x, int y, int w, int h);
    void fillRect(int x, int y, int w, int h);
    void drawArc(int x, int y, int w, int h, int start, int arc);
    void drawString(const String& s, int x, int y, int anchor);
    void drawImage(const ImageRef& img, int x, int y, int anchor);
    // Nokia DirectGraphics.drawPixels, 1-bit formats (1 = black; mask 1 = opaque).
    void drawPixels(const Arr<jbyte>& pix, const Arr<jbyte>& mask, int off, int scan, int x, int y, int w, int h,
                    int manip, int format);
    // M3D blit: a sw x sh pixel buffer (Image::px format) into the w x h logical area.
    void drawRaw(const uint32_t* src, int sw, int sh, int x, int y, int w, int h);

private:
    Image* t;
    int cx0, cy0, cx1, cy1;  // clip in logical pixels, end exclusive
    uint8_t gray;
    Font* font;
    void plot(int x, int y);
    void glyphHD(const String& s, int x, int baseline);
};

class Texture {
public:
    Texture(int target, int format, const ImageRef& img);
    int w, h;
    std::vector<int> gray;
    int sample(float u, float v) const;
};
typedef std::shared_ptr<Texture> TextureRef;

class M3D {
public:
    static std::shared_ptr<M3D> createInstance() { return std::shared_ptr<M3D>(new M3D()); }
    void setupBuffers(int flags, int width, int height);
    void removeBuffers() {}
    void viewport(int x, int y, int w, int h);
    void enable(int cap) { set(cap, true); }
    void disable(int cap) { set(cap, false); }
    void enableClientState(int a);
    void disableClientState(int a);
    void cullFace(int mode) { cullMode = mode; }
    void clearColor4ub(jbyte r, jbyte g, jbyte b, jbyte a);
    void color4ub(jbyte r, jbyte g, jbyte b, jbyte a);
    void clear(int mask);
    void matrixMode(int mode);
    void loadIdentity();
    void pushMatrix();
    void popMatrix();
    void frustumxi(int l, int r, int b, int t, int n, int f);
    void translatexi(int x, int y, int z);
    void scalexi(int x, int y, int z);
    void rotatexi(int angle, int x, int y, int z);
    void vertexPointerub(int size, int stride, const Arr<jbyte>& p) { verts = p; }
    void texCoordPointerub(int size, int stride, const Arr<jbyte>& p) { texCoords = p; }
    void bindTexture(int target, const TextureRef& t) { texture = t; }
    void drawArrays(int mode, int first, int count);
    void drawElementsub(int mode, int count, const Arr<jbyte>& idx);
    void blit(Graphics& g, int x, int y, int w, int h);
    // PC port: what is being drawn, so the colour palettes (F4) can tell blocks, floor and items apart.
    // No effect on the original grey rendering.
    enum { MAT_GREY = 0, MAT_BLOCK = 1 /* ..6: block types */, MAT_EDGE = 7, MAT_FLOOR = 8, MAT_ITEM = 9 };
    void material(int m) { mat = m; }

private:
    M3D();
    struct Mat { float m[16]; };
    int w = 0, h = 0, vx = 0, vy = 0, vw = 0, vh = 0, r = 1, bw = 0, bh = 0;
    std::vector<uint32_t> color;  // Image::px format
    int mat = MAT_GREY;
    std::vector<float> depth;
    Mat modelview, projection;
    std::vector<Mat> mvStack, projStack;
    bool projMode = false, depthTest = false, cull = false, texturing = false, texArray = false;
    int cullMode = 1029, clearGray = 255, curGray = 255;
    Arr<jbyte> verts, texCoords;
    TextureRef texture;
    void set(int cap, bool on);
    void allocate();
    Mat& cur() { return projMode ? projection : modelview; }
    void mvp(float* out);
    void vertex(const float* m, int i, float* out);
    void triangle(const float* m, int a, int b, int c);
    void raster(const float* a, const float* b, const float* c);
};

class Sound {
public:
    Sound(const Arr<jbyte>& data, int type);
    void play(int loops);
    void setGain(int gain) {}

private:
    std::vector<uint8_t> wav;
};

class RecordStore {
public:
    static std::shared_ptr<RecordStore> openRecordStore(const String& name, bool create);
    static void deleteRecordStore(const String& name);
    int addRecord(const Arr<jbyte>& data, int off, int len);
    Arr<jbyte> getRecord(int id);
    int getNumRecords() const { return (int)records.size(); }
    void closeRecordStore() {}

private:
    String file;
    std::vector<std::vector<uint8_t>> records;
    void save();
};

// ---- LCDUI ----

class Command {
public:
    enum { SCREEN = 1, BACK = 2, CANCEL = 3, OK = 4, HELP = 5, STOP = 6, EXIT = 7, ITEM = 8 };
    Command(const String& label, int type, int priority) : label(label), type(type), priority(priority) {}
    const String label;
    const int type, priority;
};

class Displayable;
class Item;

class CommandListener {
public:
    virtual void commandAction(Command* c, Displayable* d) = 0;
};
class ItemStateListener {
public:
    virtual void itemStateChanged(Item* item) = 0;
};

class Displayable {
public:
    virtual ~Displayable() {}
    void addCommand(Command* c);
    void removeCommand(Command* c);
    void setCommandListener(CommandListener* l) { listener = l; }
    virtual void shown() = 0;
    virtual void key(int code, bool pressed) = 0;
    virtual void redraw() {}

protected:
    std::vector<Command*> commands;
    CommandListener* listener = nullptr;
    void fire(Command* c);
    Command* command(std::initializer_list<int> types);
};
typedef std::shared_ptr<Displayable> DisplayableRef;

class Canvas : public Displayable {
public:
    enum { UP = 1, DOWN = 6, LEFT = 2, RIGHT = 5, FIRE = 8 };
    Canvas();
    virtual void paint(Graphics& g) = 0;
    virtual void keyPressed(int code) {}
    virtual void keyReleased(int code) {}
    int getGameAction(int code);
    void repaint() { dirty = true; }
    void serviceRepaints();
    void shown() override;
    void key(int code, bool pressed) override;

private:
    ImageRef buf;
    bool dirty = false;
};

class Screen : public Displayable {
public:
    void shown() override;
    void key(int code, bool pressed) override;
    void redraw() override { render(); }

protected:
    explicit Screen(const String& title) : title(title) {}
    String title;
    int sel = -1, top = 0;
    virtual std::vector<String> rows() = 0;
    virtual bool selectable(int row) = 0;
    virtual void choose(int row) = 0;
    void render();
    void move(int n, int d);
    int step(int n, int from, int d);
    static void wrap(const String& text, std::vector<String>& out);
};
typedef std::shared_ptr<Screen> ScreenRef;

class List : public Screen {
public:
    static Command SELECT_COMMAND;
    List(const String& title, int type) : Screen(title) {}
    int append(const String& s, const ImageRef& icon) {
        items.push_back(s);
        return (int)items.size() - 1;
    }
    int getSelectedIndex() const { return sel; }
    void restoreSelection(int i){if(i>=0 && i<(int)items.size()){sel=i;render();}}

protected:
    std::vector<String> items;
    std::vector<String> rows() override { return items; }
    bool selectable(int) override { return true; }
    void choose(int) override { fire(&SELECT_COMMAND); }
};

class Item {
public:
    explicit Item(const String& label) : label(label) {}
    virtual ~Item() {}
    String label;
};
typedef std::shared_ptr<Item> ItemRef;

class ChoiceGroup : public Item {
public:
    ChoiceGroup(const String& label, int type) : Item(label) {}
    int append(const String& s, const ImageRef& icon) {
        items.push_back(s);
        return (int)items.size() - 1;
    }
    bool isSelected(int i) const { return selected == i; }
    void setSelectedIndex(int i, bool sel) {
        if (sel) selected = i;
    }
    std::vector<String> items;
    int selected = 0;
};
typedef std::shared_ptr<ChoiceGroup> ChoiceGroupRef;

class Form : public Screen {
public:
    explicit Form(const String& title) : Screen(title) {}
    int append(const String& s);
    int append(const ItemRef& item);
    void setItemStateListener(ItemStateListener* l) { itemListener = l; }

protected:
    std::vector<String> texts;  // per entry: text, or empty when it is an item
    std::vector<ItemRef> entries;
    ItemStateListener* itemListener = nullptr;
    std::vector<ChoiceGroup*> rowGroup;
    std::vector<int> rowOption;
    std::vector<String> rows() override;
    bool selectable(int row) override;
    void choose(int row) override;
};

class MIDlet;

class Display {
public:
    static Display* getDisplay(MIDlet* m);
    DisplayableRef getCurrent() { return current; }
    void setCurrent(const DisplayableRef& d);
    static bool isCurrent(const Displayable* d);
    DisplayableRef current;
};

class Timer {
public:
    void schedule(std::function<void()> task, jlong delay, jlong period);
    void cancel();
};

class MIDlet {
public:
    virtual ~MIDlet() {}
    virtual void startApp() = 0;
    virtual void pauseApp() = 0;
    virtual void destroyApp(bool unconditional) = 0;
    void notifyDestroyed();
};

// Provided by the game.
MIDlet* createMIDlet();
bool gameOnTitle();
bool gameCanPause();
bool gameSound();
bool gameLight();
void gameToggleSetting(bool sound);
bool desktopMenus();
bool extendedMenus();
bool spanishUI();
bool controllerPresent();
void openOptions(bool history = false);

// System services.
InStream getResourceAsStream(const String& name);
String systemLocale();
void setLights(int num, int level);

// PC port help mode (F5): the game reports the current castle so the window can draw a map of it.
bool helpMode();
struct HelpMap {
    int top[16][16];       // [z][x] highest block (-1 = none)
    int topType[16][16];   // its block type 1..6
    struct Item { int x, y, z, kind; };  // kind: 8 note, 16 Secret Key, 24 Shortcut, 32 extra life
    std::vector<Item> items;
    int px, py, pz, face;  // player cell and facing (0..3)
    int notesLeft;
};
bool getHelpMap(HelpMap& m);  // false when no castle is being played

// PC port extras implemented by the game.
void gameReloadTexts();     // language changed (F6): reload the game's strings from systemLocale()
void gameStartLevel(int level); // F7: pick castle 1..30 and start a new game there
