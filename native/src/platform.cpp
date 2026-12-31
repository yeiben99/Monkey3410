// Native Windows implementation of the phone platform: window, LCD, input, 2D/3D drawing, sound,
// storage and menus. Behaviour mirrors the Java port (PC/src) so both render identical frames.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <xinput.h>
#include <objidl.h>
#include <shlwapi.h>
#include <gdiplus.h>
#pragma comment(lib,"gdiplus.lib")
#pragma comment(lib,"shlwapi.lib")

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <set>

#include "assets.h"
#include "platform.h"
#include "history.h"

// ============================================================================ globals

static MIDlet* g_midlet;
static std::function<void()> g_task;  // the game's TimerTask
static bool g_taskActive;
static bool g_replay;                 // --replay: scripted, headless, silent (equivalence tests)
static FILE* g_dump;                  // --dump: every presented frame as 96x65 ink bytes

static String appDataDir() {
    const wchar_t* a = _wgetenv(L"APPDATA");
    String dir = String(a ? a : L".") + L"\\MunkikisCastles";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}

// ============================================================================ system services

// The jar's data files, installed by the launcher under these ids.
InStream getResourceAsStream(const String& name) {
    // Custom translations get names the game's own locale lookup (e.g. "/es-ES", "/es") never matches,
    // so "Auto (Windows)" keeps the original behaviour; F6 picks them explicitly.
    static const wchar_t* FILES[] = {L"/d", L"/a", L"/i", L"/MBF", L"/en", L"/hu-HU", L"/pl-PL", L"/ro-RO",
                                     L"/custom-es", L"/custom-fr", L"/custom-de", L"/custom-it"};
    int id = 0;
    for (int i = 0; i < 12; i++)
        if (name == FILES[i]) id = 101 + i;
    HRSRC r = id ? FindResourceW(nullptr, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10)) : nullptr;  // RT_RCDATA
    if (!r) return nullptr;
    const uint8_t* p = (const uint8_t*)LockResource(LoadResource(nullptr, r));
    return std::make_shared<ByteArrayInputStream>(std::vector<uint8_t>(p, p + SizeofResource(nullptr, r)));
}

// F6: game language; empty = follow Windows among the game's own languages (else English).
// "custom-*" are the port's translations (native\lang).
static const wchar_t* LANGUAGES[] = {L"", L"en", L"hu-HU", L"pl-PL", L"ro-RO",
                                     L"custom-es", L"custom-fr", L"custom-de", L"custom-it"};
static const wchar_t* LANGUAGE_NAMES[] = {L"Auto (Windows)", L"English", L"Magyar", L"Polski", L"Română",
                                          L"Español", L"Français", L"Deutsch", L"Italiano"};
static const int LANGUAGE_COUNT = sizeof LANGUAGES / sizeof LANGUAGES[0];
static int g_language = 1; // English even with settings saved by the old port.
static bool g_modern = true;
bool desktopMenus(){return !g_replay;}
bool extendedMenus() { return g_modern && !g_replay; }
bool spanishUI() { return g_language == 5; }
static const wchar_t* tr(const wchar_t* en,const wchar_t* es){return spanishUI()?es:en;}

String systemLocale() {
    if (g_language) return LANGUAGES[g_language];
    wchar_t buf[LOCALE_NAME_MAX_LENGTH] = L"en";
    GetUserDefaultLocaleName(buf, LOCALE_NAME_MAX_LENGTH);
    return buf;
}

void setLights(int num, int level) { Lcd::setLit(level > 0); }

void Timer::schedule(std::function<void()> task, jlong, jlong) {
    g_task = std::move(task);
    g_taskActive = true;
}
void Timer::cancel() { g_taskActive = false; }

void MIDlet::notifyDestroyed() {
    if (g_dump) fclose(g_dump);
    ExitProcess(0);
}

// ============================================================================ fonts

static Font g_fonts[] = {Font(0), Font(1), Font(2), Font(3), Font(4)};

Font* Font::getFont(int, int, int size) { return &g_fonts[size == SIZE_SMALL ? 0 : size == SIZE_LARGE ? 2 : 1]; }
Font* Font::getDefaultFont() { return &g_fonts[1]; }
Font* Font::menu(int style) { return &g_fonts[(style & STYLE_BOLD) ? 4 : 3]; }

static const AtlasGlyph* findGlyph(int font, jchar c) {
    const AtlasFont& f = ATLAS_FONTS[font];
    const AtlasGlyph* b = ATLAS_GLYPHS + f.first;
    const AtlasGlyph* e = b + f.count;
    const AtlasGlyph* g = std::lower_bound(b, e, c, [](const AtlasGlyph& x, jchar ch) { return x.ch < ch; });
    if (g != e && g->ch == c) return g;
    return c == L'?' ? b : findGlyph(font, L'?');
}

int Font::getHeight() const { return ATLAS_FONTS[idx].height; }
int Font::getBaselinePosition() const { return ATLAS_FONTS[idx].ascent; }
int Font::getDescent() const { return ATLAS_FONTS[idx].descent; }
int Font::charWidth(jchar c) const { return findGlyph(idx, c)->adv; }
int Font::stringWidth(const String& s) const {
    int w = 0;
    for (jchar c : s) w += charWidth(c);
    return w;
}

// ============================================================================ images

ImageRef Image::createImage(int w, int h) {
    if (w <= 0 || h <= 0) throw JavaException{"IllegalArgumentException"};
    return std::make_shared<Image>(w, h, Lcd::res, true);
}

ImageRef Image::createImage(const ImageRef& src) {
    if (!src) throw JavaException{"NullPointerException"};
    auto img = std::make_shared<Image>(src->w, src->h, src->r, false);
    img->px = src->px;
    return img;
}

Graphics Image::getGraphics() {
    if (!mutable_) throw JavaException{"IllegalStateException"};
    return Graphics(this);
}

Graphics::Graphics(Image* target) : t(target) { reset(); }

void Graphics::reset() {
    cx0 = cy0 = 0;
    cx1 = t->w;
    cy1 = t->h;
    gray = 0;
    font = Font::getDefaultFont();
}

void Graphics::setColor(int rgb) { gray = (uint8_t)(((rgb >> 16 & 255) + (rgb >> 8 & 255) + (rgb & 255)) / 3); }
void Graphics::setFont(Font* f) { font = f ? f : Font::getDefaultFont(); }

void Graphics::setClip(int x, int y, int w, int h) {
    if (w < 0) w = 0;
    if (h < 0) h = 0;
    cx0 = std::max(0, x);
    cy0 = std::max(0, y);
    cx1 = std::min(t->w, x + w);
    cy1 = std::min(t->h, y + h);
}

void Graphics::plot(int x, int y) {
    if (x < cx0 || y < cy0 || x >= cx1 || y >= cy1) return;
    int r = t->r, stride = t->w * r;
    for (int j = 0; j < r; j++) std::fill_n(&t->px[(size_t)(y * r + j) * stride + x * r], r, (uint32_t)gray);
}

void Graphics::fillRect(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    int x0 = std::max(x, cx0), y0 = std::max(y, cy0), x1 = std::min(x + w, cx1), y1 = std::min(y + h, cy1);
    int r = t->r, stride = t->w * r;
    for (int yy = y0 * r; yy < y1 * r; yy++)
        if (x1 > x0) std::fill_n(&t->px[(size_t)yy * stride + x0 * r], (x1 - x0) * r, (uint32_t)gray);
}

void Graphics::drawLine(int x1, int y1, int x2, int y2) {
    int dx = std::abs(x2 - x1), dy = -std::abs(y2 - y1), sx = x1 < x2 ? 1 : -1, sy = y1 < y2 ? 1 : -1, err = dx + dy;
    for (;;) {
        plot(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void Graphics::drawRect(int x, int y, int w, int h) {
    if (w < 0 || h < 0) return;
    drawLine(x, y, x + w, y);
    drawLine(x, y + h, x + w, y + h);
    drawLine(x, y, x, y + h);
    drawLine(x + w, y, x + w, y + h);
}

void Graphics::drawArc(int x, int y, int w, int h, int start, int arc) {
    for (const AtlasArc& a : ATLAS_ARCS) {
        if (a.w == w && a.h == h && a.start == start && a.arc == arc) {  // exact AWT rendering
            for (int i = 0; i < a.count; i++) plot(x + ATLAS_ARC_PTS[2 * (a.first + i)], y + ATLAS_ARC_PTS[2 * (a.first + i) + 1]);
            return;
        }
    }
    int steps = 4 * (w + h) + 8;
    for (int i = 0; i <= steps; i++) {
        double a = (start + (double)arc * i / steps) * 3.14159265358979 / 180;
        plot(x + (int)std::lround(w / 2.0 + w / 2.0 * std::cos(a)), y + (int)std::lround(h / 2.0 - h / 2.0 * std::sin(a)));
    }
}

void Graphics::drawString(const String& s, int x, int y, int anchor) {
    if (anchor & HCENTER) x -= font->stringWidth(s) / 2;
    else if (anchor & RIGHT) x -= font->stringWidth(s);
    if (anchor & BOTTOM) y -= font->getDescent();
    else if (!(anchor & BASELINE)) y += font->getBaselinePosition();
    if (t->r > 1) return glyphHD(s, x, y);
    for (jchar c : s) {
        const AtlasGlyph* g = findGlyph(font->idx, c);
        const uint8_t* bits = ATLAS_BITS + g->bits;
        int rowBytes = (g->w + 7) / 8;
        for (int j = 0; j < g->h; j++)
            for (int i = 0; i < g->w; i++)
                if (bits[j * rowBytes + i / 8] >> (7 - i % 8) & 1) plot(x + g->dx + i, y + g->dy + j);
        x += g->adv;
    }
}

// High resolution text: the whole string rendered by GDI (anti-aliased Tahoma) at r times the size,
// starting where the 1x text starts.
struct HDGlyph { int w = 0, h = 0, ox = 0, oy = 0; std::vector<uint8_t> cov; };

static const HDGlyph& hdText(int font, const String& s, int r) {
    static std::map<String, HDGlyph> cache;
    String key = String(1, (wchar_t)(font * 16 + r)) + s;
    auto it = cache.find(key);
    if (it != cache.end()) return it->second;
    if (cache.size() > 4000) cache.clear();  // score digits etc.: keep it bounded
    const AtlasFont& f = ATLAS_FONTS[font];
    int pad = f.px * r, W = (f.px * 2 * (int)s.size() + 2) * r + 2 * pad, H = f.height * r + 2 * pad;
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    HFONT hf = CreateFontW(-f.px * r, 0, 0, 0, f.bold ? FW_BOLD : FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                           ANTIALIASED_QUALITY, 0, L"Tahoma");
    HGDIOBJ oldFont = SelectObject(dc, hf);
    SetBkColor(dc, RGB(0, 0, 0));
    SetTextColor(dc, RGB(255, 255, 255));
    SetTextAlign(dc, TA_BASELINE | TA_LEFT);
    RECT rc = {0, 0, W, H};
    ExtTextOutW(dc, pad, pad + f.ascent * r, ETO_OPAQUE, &rc, s.c_str(), (UINT)s.size(), nullptr);
    GdiFlush();
    HDGlyph g;
    const uint32_t* p = (const uint32_t*)bits;
    int x0 = W, y0 = H, x1 = -1, y1 = -1;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            if (p[y * W + x] & 0xFF00) { x0 = std::min(x0, x); x1 = std::max(x1, x); y0 = std::min(y0, y); y1 = std::max(y1, y); }
    if (x1 >= 0) {
        g.w = x1 - x0 + 1;
        g.h = y1 - y0 + 1;
        g.ox = x0 - pad;
        g.oy = y0 - pad - f.ascent * r;
        g.cov.resize((size_t)g.w * g.h);
        for (int y = 0; y < g.h; y++)
            for (int x = 0; x < g.w; x++) g.cov[(size_t)y * g.w + x] = (uint8_t)(p[(y0 + y) * W + x0 + x] >> 8 & 255);
    }
    SelectObject(dc, oldFont);
    SelectObject(dc, oldBmp);
    DeleteObject(hf);
    DeleteObject(bmp);
    DeleteDC(dc);
    return cache[key] = std::move(g);
}

void Graphics::glyphHD(const String& s, int x, int baseline) {
    if (s.empty()) return;
    int r = t->r, stride = t->w * r;
    const HDGlyph& g = hdText(font->idx, s, r);
    int gx = x * r + g.ox, gy = baseline * r + g.oy;
    for (int j = 0; j < g.h; j++) {
        int yy = gy + j;
        if (yy < cy0 * r || yy >= cy1 * r) continue;
        for (int i = 0; i < g.w; i++) {
            int xx = gx + i;
            if (xx < cx0 * r || xx >= cx1 * r) continue;
            uint32_t& d = t->px[(size_t)yy * stride + xx];
            int a = g.cov[(size_t)j * g.w + i], under = Image::grey(d);
            if (a) d = (uint32_t)(under + (gray - under) * a / 255);
        }
    }
}

void Graphics::drawImage(const ImageRef& im, int x, int y, int anchor) {
    if (!im) throw JavaException{"NullPointerException"};
    if (anchor & HCENTER) x -= im->w / 2;
    else if (anchor & RIGHT) x -= im->w;
    if (anchor & VCENTER) y -= im->h / 2;
    else if (anchor & BOTTOM) y -= im->h;
    int r = t->r, sr = im->r, stride = t->w * r, sstride = im->w * sr;
    int X0 = std::max(x, cx0) * r, Y0 = std::max(y, cy0) * r;
    int X1 = std::min(x + im->w, cx1) * r, Y1 = std::min(y + im->h, cy1) * r;
    for (int Y = Y0; Y < Y1; Y++) {
        int sy = ((2 * (Y - y * r) + 1) * sr) / (2 * r);
        for (int X = X0; X < X1; X++) {
            int sx = ((2 * (X - x * r) + 1) * sr) / (2 * r);
            t->px[(size_t)Y * stride + X] = im->px[(size_t)sy * sstride + sx];
        }
    }
}

void Graphics::drawPixels(const Arr<jbyte>& pix, const Arr<jbyte>& mask, int off, int scan, int x, int y, int w, int h,
                          int manip, int format) {
    if (pix == nullptr) throw JavaException{"NullPointerException"};
    if (w <= 0 || h <= 0) return;
    if (format != 1 && format != -1) throw JavaException{"IllegalArgumentException"};
    bool flipH = (manip & 0x2000) != 0, flipV = (manip & 0x4000) != 0;
    uint8_t keep = gray;
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            int idx, bit;
            if (format == -1) {  // byte = 8 stacked pixels, LSB on top
                int row = off / scan + j;
                idx = row / 8 * scan + off % scan + i;
                bit = row & 7;
            } else {  // packed rows, MSB first
                int p = off + j * scan + i;
                idx = p >> 3;
                bit = 7 - (p & 7);
            }
            bool opaque = mask == nullptr || (mask[idx] >> bit & 1) != 0;
            if (!opaque) continue;
            gray = (pix[idx] >> bit & 1) != 0 ? 0 : 255;
            plot(x + (flipH ? w - 1 - i : i), y + (flipV ? h - 1 - j : j));
        }
    }
    gray = keep;
}

void Graphics::drawRaw(const uint32_t* src, int sw, int sh, int x, int y, int w, int h) {
    int r = t->r, stride = t->w * r;
    int X0 = std::max(x, cx0) * r, Y0 = std::max(y, cy0) * r;
    int X1 = std::min(x + w, cx1) * r, Y1 = std::min(y + h, cy1) * r;
    for (int Y = Y0; Y < Y1; Y++) {
        int sy = (Y - y * r) * sh / (h * r);
        for (int X = X0; X < X1; X++) t->px[(size_t)Y * stride + X] = src[sy * sw + (X - x * r) * sw / (w * r)];
    }
}

// ============================================================================ 3D colour palettes (F4)

static uint32_t mix(uint32_t a, uint32_t b, int t) {  // t: 0 = a .. 255 = b
    int r = (a >> 16 & 255) + ((int)(b >> 16 & 255) - (int)(a >> 16 & 255)) * t / 255;
    int g = (a >> 8 & 255) + ((int)(b >> 8 & 255) - (int)(a >> 8 & 255)) * t / 255;
    int bl = (a & 255) + ((int)(b & 255) - (int)(a & 255)) * t / 255;
    return r << 16 | g << 8 | bl;
}

// Index 0 is the phone's own look: grey levels shown on the LCD.
struct Palette {
    const wchar_t* name;
    uint32_t sky, floor, edge, itemLight, itemDark, block[6];  // block[] by block type 1..6
};
static const Palette PALETTES[] = {
    {L"Original LCD", 0, 0, 0, 0, 0, {}},
    {L"Colour", 0x8EC5F0, 0xD9C98F, 0x262626, 0xFFE066, 0x5A3A10,
     {0xC0583A, 0x4FA35A, 0xD0A35F, 0x4F78C8, 0x9A62C0, 0x8A8A8A}},
    {L"Sunset", 0xF4A25C, 0x8A5876, 0x2B1B2E, 0xFFF2A0, 0x6B2A10,
     {0xD9644A, 0xE8A04F, 0xC98A5E, 0xA8566E, 0x8E4A7A, 0x6E4C5E}},
    {L"Night", 0x0E1A3A, 0x23305C, 0x04060E, 0xFFFFFF, 0x3A5A9A,
     {0x3E6FB0, 0x3FA89C, 0x7A8FC0, 0x5A5FA8, 0x8A6AC0, 0x4A5570}},
};
static const int PALETTE_COUNT = sizeof PALETTES / sizeof PALETTES[0];
static int g_palette;
static const wchar_t* paletteName(){
    constexpr const wchar_t* es[]={L"LCD original",L"Color",L"Atardecer",L"Noche"};
    static_assert(std::size(es)==PALETTE_COUNT);
    return spanishUI()?es[g_palette]:PALETTES[g_palette].name;
}

// ============================================================================ M3D

static const int BAYER[] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

static void identity(float* m) {
    for (int i = 0; i < 16; i++) m[i] = 0;
    m[0] = m[5] = m[10] = m[15] = 1;
}

static void mul(float* a, const float* b) {
    float r[16];
    for (int c = 0; c < 4; c++)
        for (int row = 0; row < 4; row++)
            r[c * 4 + row] = a[row] * b[c * 4] + a[4 + row] * b[c * 4 + 1] + a[8 + row] * b[c * 4 + 2] + a[12 + row] * b[c * 4 + 3];
    memcpy(a, r, sizeof r);
}

static float fx(int v) { return v / 65536.0f; }

M3D::M3D() {
    identity(modelview.m);
    identity(projection.m);
}

void M3D::setupBuffers(int, int width, int height) {
    w = width;
    h = height;
    allocate();
    viewport(0, 0, w, h);
}

void M3D::allocate() {
    r = Lcd::res;
    bw = w * r;
    bh = h * r;
    color.assign((size_t)bw * bh, 0);
    depth.assign((size_t)bw * bh, 0);
}

void M3D::viewport(int x, int y, int ww, int hh) {
    vx = x;
    vy = y;
    vw = ww;
    vh = hh;
}

void M3D::set(int cap, bool on) {
    if (cap == 2929) depthTest = on;
    else if (cap == 2884) cull = on;
    else if (cap == 3553) texturing = on;
}

void M3D::enableClientState(int a) { if (a == 32888) texArray = true; }
void M3D::disableClientState(int a) { if (a == 32888) texArray = false; }

static int lum(jbyte r, jbyte g, jbyte b) { return ((r & 255) + (g & 255) + (b & 255)) / 3; }
void M3D::clearColor4ub(jbyte r_, jbyte g, jbyte b, jbyte) { clearGray = lum(r_, g, b); }
void M3D::color4ub(jbyte r_, jbyte g, jbyte b, jbyte) { curGray = lum(r_, g, b); }

void M3D::clear(int mask) {
    if (r != Lcd::res) allocate();  // switch resolution between frames
    if (mask & 16384) std::fill(color.begin(), color.end(), g_palette ? Image::COLOR | PALETTES[g_palette].sky : (uint32_t)clearGray);
    if (mask & 256) std::fill(depth.begin(), depth.end(), INFINITY);
}

void M3D::matrixMode(int mode) { projMode = mode == 5889; }
void M3D::loadIdentity() { identity(cur().m); }
void M3D::pushMatrix() { (projMode ? projStack : mvStack).push_back(cur()); }
void M3D::popMatrix() {
    auto& s = projMode ? projStack : mvStack;
    if (s.empty()) throw JavaException{"RuntimeException"};
    cur() = s.back();
    s.pop_back();
}

void M3D::frustumxi(int left, int right, int bottom, int top, int nearv, int farv) {
    float l = fx(left), rr = fx(right), b = fx(bottom), t = fx(top), n = fx(nearv), f = fx(farv);
    float m[16] = {};
    m[0] = 2 * n / (rr - l);
    m[5] = 2 * n / (t - b);
    m[8] = (rr + l) / (rr - l);
    m[9] = (t + b) / (t - b);
    m[10] = -(f + n) / (f - n);
    m[11] = -1;
    m[14] = -2 * f * n / (f - n);
    mul(cur().m, m);
}

void M3D::translatexi(int x, int y, int z) {
    float m[16];
    identity(m);
    m[12] = fx(x);
    m[13] = fx(y);
    m[14] = fx(z);
    mul(cur().m, m);
}

void M3D::scalexi(int x, int y, int z) {
    float m[16];
    identity(m);
    m[0] = fx(x);
    m[5] = fx(y);
    m[10] = fx(z);
    mul(cur().m, m);
}

void M3D::rotatexi(int angle, int ax, int ay, int az) {
    double a = (double)fx(angle) * 0.017453292519943295;  // Math.toRadians
    double len = std::sqrt((double)ax * ax + (double)ay * ay + (double)az * az);
    if (len == 0) return;
    float x = (float)(ax / len), y = (float)(ay / len), z = (float)(az / len);
    float c = (float)std::cos(a), s = (float)std::sin(a), k = 1 - c;
    float m[16];
    identity(m);
    m[0] = x * x * k + c;     m[4] = x * y * k - z * s; m[8] = x * z * k + y * s;
    m[1] = y * x * k + z * s; m[5] = y * y * k + c;     m[9] = y * z * k - x * s;
    m[2] = x * z * k - y * s; m[6] = y * z * k + x * s; m[10] = z * z * k + c;
    mul(cur().m, m);
}

void M3D::mvp(float* out) {
    memcpy(out, projection.m, sizeof projection.m);
    mul(out, modelview.m);
}

void M3D::drawArrays(int, int first, int count) {
    float m[16];
    mvp(m);
    for (int i = first; i + 2 < first + count; i += 3) triangle(m, i, i + 1, i + 2);
}

void M3D::drawElementsub(int, int count, const Arr<jbyte>& idx) {
    float m[16];
    mvp(m);
    for (int i = 0; i + 2 < count; i += 3) triangle(m, idx[i] & 255, idx[i + 1] & 255, idx[i + 2] & 255);
}

void M3D::vertex(const float* m, int i, float* o) {
    float x = verts[i * 3], y = verts[i * 3 + 1], z = verts[i * 3 + 2];
    bool tex = texCoords != nullptr && texArray;
    o[0] = m[0] * x + m[4] * y + m[8] * z + m[12];
    o[1] = m[1] * x + m[5] * y + m[9] * z + m[13];
    o[2] = m[2] * x + m[6] * y + m[10] * z + m[14];
    o[3] = m[3] * x + m[7] * y + m[11] * z + m[15];
    o[4] = tex ? (float)texCoords[i * 2] : 0;
    o[5] = tex ? (float)texCoords[i * 2 + 1] : 0;
}

void M3D::triangle(const float* m, int a, int b, int c) {
    // Clip against the near plane (z >= -w); the game's floor triangle starts at the eye.
    float in[3][6], clip[4][6];
    vertex(m, a, in[0]);
    vertex(m, b, in[1]);
    vertex(m, c, in[2]);
    int n = 0;
    for (int i = 0; i < 3; i++) {
        const float* p = in[i];
        const float* q = in[(i + 1) % 3];
        float dp = p[2] + p[3], dq = q[2] + q[3];
        if (dp >= 0) memcpy(clip[n++], p, sizeof in[0]);
        if ((dp >= 0) != (dq >= 0)) {
            float t = dp / (dp - dq);
            for (int k = 0; k < 6; k++) clip[n][k] = p[k] + (q[k] - p[k]) * t;
            n++;
        }
    }
    if (n < 3) return;

    float s[4][6];  // screen space: x, y, z_ndc, 1/w, u/w, v/w
    for (int i = 0; i < n; i++) {
        const float* p = clip[i];
        float iw = 1 / p[3];
        s[i][0] = (vx + (p[0] * iw + 1) * vw / 2) * r;
        s[i][1] = (h - (vy + (p[1] * iw + 1) * vh / 2)) * r;
        s[i][2] = p[2] * iw;
        s[i][3] = iw;
        s[i][4] = p[4] * iw;
        s[i][5] = p[5] * iw;
    }
    // Screen y points down, so a GL front face (counter-clockwise) has negative area here.
    float area = (s[1][0] - s[0][0]) * (s[2][1] - s[0][1]) - (s[2][0] - s[0][0]) * (s[1][1] - s[0][1]);
    if (area == 0) return;
    if (cull && (cullMode == 1028 ? area < 0 : area > 0)) return;
    for (int i = 1; i + 1 < n; i++) raster(s[0], s[i], s[i + 1]);
}

void M3D::raster(const float* a, const float* b, const float* c) {
    float area = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
    if (area == 0) return;
    int x0 = std::max(0, f2i(std::floor((double)std::min(a[0], std::min(b[0], c[0])))));
    int x1 = std::min(bw - 1, f2i(std::ceil((double)std::max(a[0], std::max(b[0], c[0])))));
    int y0 = std::max(0, f2i(std::floor((double)std::min(a[1], std::min(b[1], c[1])))));
    int y1 = std::min(bh - 1, f2i(std::ceil((double)std::max(a[1], std::max(b[1], c[1])))));
    bool tex = texturing && texArray && texture;
    // Flat colour for this triangle: the phone's grey, or the active palette's colour for the material.
    uint32_t flat = (uint32_t)curGray;
    const Palette& pal = PALETTES[g_palette];
    if (g_palette) {
        uint32_t c = mat >= MAT_BLOCK && mat < MAT_BLOCK + 6 ? pal.block[mat - MAT_BLOCK]
                   : mat == MAT_EDGE ? pal.edge : mat == MAT_FLOOR ? pal.floor : mat == MAT_ITEM ? pal.itemLight
                   : (uint32_t)curGray * 0x010101;
        flat = Image::COLOR | c;
    }
    for (int y = y0; y <= y1; y++) {
        float py = y + 0.5f;
        for (int x = x0; x <= x1; x++) {
            float px = x + 0.5f;
            float la = ((b[0] - px) * (c[1] - py) - (c[0] - px) * (b[1] - py)) / area;
            float lb = ((c[0] - px) * (a[1] - py) - (a[0] - px) * (c[1] - py)) / area;
            float lc = 1 - la - lb;
            if (la < 0 || lb < 0 || lc < 0) continue;
            int i = y * bw + x;
            float z = la * a[2] + lb * b[2] + lc * c[2];
            if (depthTest && !(z < depth[i])) continue;
            depth[i] = z;
            if (tex) {
                float iw = la * a[3] + lb * b[3] + lc * c[3];
                float u = (la * a[4] + lb * b[4] + lc * c[4]) / iw, v = (la * a[5] + lb * b[5] + lc * c[5]) / iw;
                int t = texture->sample(u, v) * curGray / 255;
                color[i] = g_palette ? Image::COLOR | mix(pal.itemDark, pal.itemLight, t) : (uint32_t)t;
            } else {
                color[i] = flat;
            }
        }
    }
}

// On the original 1-bit LCD the grey shades are ordered-dithered; in high resolution (or with a colour
// palette) the pixels go through as they are.
void M3D::blit(Graphics& g, int x, int y, int ww, int hh) {
    std::vector<uint32_t> out(color);
    if (r == 1 && !g_palette)
        for (int j = 0; j < bh; j++)
            for (int i = 0; i < bw; i++) {
                uint32_t& c = out[(size_t)j * bw + i];
                c = (int)c > BAYER[(j & 3) * 4 + (i & 3)] * 16 + 8 ? 255 : 0;
            }
    g.drawRaw(out.data(), bw, bh, x, y, w, h);
}

Texture::Texture(int, int, const ImageRef& img) {
    if (!img) throw JavaException{"NullPointerException"};
    w = img->w;
    h = img->h;
    gray.resize((size_t)w * h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) gray[(size_t)y * w + x] = img->sample(x, y);
}

int Texture::sample(float u, float v) const {
    int x = std::min(w - 1, std::max(0, f2i(u * w)));
    int y = std::min(h - 1, std::max(0, f2i(v * h)));
    return gray[(size_t)y * w + x];
}

// ============================================================================ sound

// Nokia Smart Messaging (OTA) ringtone -> square-wave PCM, like the phone's buzzer.
namespace {
struct Bits {
    const Arr<jbyte>& d;
    int pos = 0;
    int read(int n) {
        int v = 0;
        for (; n > 0; n--, pos++) {
            int i = pos >> 3;
            v = v << 1 | (i < d.length() ? d[i] >> (7 - (pos & 7)) & 1 : 0);
        }
        return v;
    }
    void align() { pos = (pos + 7) & ~7; }
};
const int RATE = 22050;
const int BPM[] = {25, 28, 31, 35, 40, 45, 50, 56, 63, 70, 80, 90, 100, 112, 125, 140,
                   160, 180, 200, 225, 250, 285, 320, 355, 400, 450, 500, 565, 635, 715, 800, 900};

void tone(std::vector<int16_t>& out, double hz, double ms, double sounding) {
    int total = (int)(RATE * ms / 1000), on = (int)(total * sounding);
    for (int i = 0; i < total; i++)
        out.push_back(hz > 0 && i < on ? (((int)(2 * hz * i / RATE) & 1) == 0 ? 3000 : -3000) : 0);
}

std::vector<int16_t> synth(const Arr<jbyte>& d) {
    Bits b{d};
    std::vector<int16_t> out;
    b.read(8);
    b.read(7);
    b.align();
    b.read(7);
    b.read(3);
    b.read(8 * b.read(4));
    int bpm = 63, scale = 1, style = 0;
    for (int patterns = b.read(8); patterns > 0; patterns--) {
        b.read(3);
        b.read(2);
        b.read(4);
        for (int n = b.read(8); n > 0; n--) {
            switch (b.read(3)) {
                case 1: {
                    int note = b.read(4), dur = b.read(3), spec = b.read(2);
                    static const double SPEC[] = {1, 1.5, 1.75, 2.0 / 3};
                    double ms = 240000.0 / bpm / (1 << dur) * SPEC[spec];
                    double hz = note == 0 || note > 12 ? 0 : 440 * std::pow(2.0, scale + (note - 10) / 12.0);
                    tone(out, hz, ms, style == 2 ? 0.5 : style == 1 ? 1 : 0.9);
                    break;
                }
                case 2: scale = b.read(2); break;
                case 3: style = b.read(2); break;
                case 4: bpm = BPM[b.read(5)]; break;
                case 5: b.read(4); break;
                default: return out;
            }
        }
    }
    return out;
}

void le(std::vector<uint8_t>& v, uint32_t x, int n) {
    for (int i = 0; i < n; i++) v.push_back((uint8_t)(x >> (8 * i)));
}
}  // namespace

Sound::Sound(const Arr<jbyte>& data, int) {
    std::vector<int16_t> pcm = synth(data);
    uint32_t bytes = (uint32_t)pcm.size() * 2;
    wav.insert(wav.end(), {'R', 'I', 'F', 'F'});
    le(wav, 36 + bytes, 4);
    wav.insert(wav.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
    le(wav, 16, 4);
    le(wav, 1, 2);
    le(wav, 1, 2);
    le(wav, RATE, 4);
    le(wav, RATE * 2, 4);
    le(wav, 2, 2);
    le(wav, 16, 2);
    wav.insert(wav.end(), {'d', 'a', 't', 'a'});
    le(wav, bytes, 4);
    const uint8_t* p = (const uint8_t*)pcm.data();
    wav.insert(wav.end(), p, p + bytes);
}

void Sound::play(int) {
    if (!g_replay) PlaySoundW((LPCWSTR)wav.data(), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);  // one at a time, like the phone
}

// ============================================================================ record stores

static String storePath(const String& name) { return appDataDir() + L"\\" + name + L".rms"; }

std::shared_ptr<RecordStore> RecordStore::openRecordStore(const String& name, bool create) {
    auto rs = std::shared_ptr<RecordStore>(new RecordStore());
    rs->file = storePath(name);
    FILE* f = _wfopen(rs->file.c_str(), L"rb");
    if (f) {
        std::vector<uint8_t> d;
        uint8_t buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof buf, f)) > 0) d.insert(d.end(), buf, buf + n);
        fclose(f);
        size_t p = 0;
        auto readInt = [&]() -> int {  // big-endian, as Java's DataOutputStream wrote it
            if (p + 4 > d.size()) throw JavaException{"RecordStoreException"};
            int v = d[p] << 24 | d[p + 1] << 16 | d[p + 2] << 8 | d[p + 3];
            p += 4;
            return v;
        };
        for (int count = readInt(); count > 0; count--) {
            int len = readInt();
            if (len < 0 || p + len > d.size()) throw JavaException{"RecordStoreException"};
            rs->records.emplace_back(d.begin() + p, d.begin() + p + len);
            p += len;
        }
    } else if (create) {
        rs->save();
    } else {
        throw JavaException{"RecordStoreNotFoundException"};
    }
    return rs;
}

void RecordStore::deleteRecordStore(const String& name) {
    if (!DeleteFileW(storePath(name).c_str())) throw JavaException{"RecordStoreNotFoundException"};
}

int RecordStore::addRecord(const Arr<jbyte>& data, int off, int len) {
    if (off < 0 || len < 0 || off + len > data.length()) throw JavaException{"ArrayIndexOutOfBoundsException"};
    records.emplace_back((const uint8_t*)data.data() + off, (const uint8_t*)data.data() + off + len);
    save();
    return (int)records.size();
}

Arr<jbyte> RecordStore::getRecord(int id) {
    if (id < 1 || id > (int)records.size()) throw JavaException{"InvalidRecordIDException"};
    const auto& r = records[id - 1];
    Arr<jbyte> a((int)r.size());
    if (!r.empty()) memcpy(a.data(), r.data(), r.size());
    return a;
}

void RecordStore::save() {
    std::vector<uint8_t> d;
    auto writeInt = [&](uint32_t v) {
        for (int s = 24; s >= 0; s -= 8) d.push_back((uint8_t)(v >> s));
    };
    writeInt((uint32_t)records.size());
    for (auto& r : records) {
        writeInt((uint32_t)r.size());
        d.insert(d.end(), r.begin(), r.end());
    }
    String tmp = file + L".tmp";
    FILE* f = _wfopen(tmp.c_str(), L"wb");
    if (!f) throw JavaException{"RecordStoreException"};
    bool ok = fwrite(d.data(), 1, d.size(), f) == d.size();
    ok = fclose(f) == 0 && ok;
    if (!ok || !MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw JavaException{"RecordStoreException"};
}

// ============================================================================ LCDUI

void Displayable::addCommand(Command* c) {
    if (std::find(commands.begin(), commands.end(), c) == commands.end()) commands.push_back(c);
}
void Displayable::removeCommand(Command* c) { commands.erase(std::remove(commands.begin(), commands.end(), c), commands.end()); }
void Displayable::fire(Command* c) {
    if (c && listener) listener->commandAction(c, this);
}
Command* Displayable::command(std::initializer_list<int> types) {
    for (Command* c : commands)
        for (int t : types)
            if (c->type == t) return c;
    return nullptr;
}

static Display g_display;

Display* Display::getDisplay(MIDlet*) { return &g_display; }
bool Display::isCurrent(const Displayable* d) { return g_display.current.get() == d; }
void Display::setCurrent(const DisplayableRef& d) {
    current = d;
    if (d) d->shown();
}

Canvas::Canvas() : buf(Image::createImage(Lcd::W, Lcd::H)) {}

int Canvas::getGameAction(int code) {
    switch (code) {
        case -1: case '2': return UP;
        case -2: case '8': return DOWN;
        case -3: case '4': return LEFT;
        case -4: case '6': return RIGHT;
        case -5: case '5': return FIRE;
        default: return 0;
    }
}

void Canvas::serviceRepaints() {
    if (!dirty) return;
    dirty = false;
    if (buf->r != Lcd::res) {  // resolution switched: keep the current picture, rescaled
        ImageRef old = buf;
        buf = Image::createImage(Lcd::W, Lcd::H);
        buf->getGraphics().drawImage(old, 0, 0, Graphics::TOP | Graphics::LEFT);
    }
    Graphics g = buf->getGraphics();
    paint(g);
    if (Display::isCurrent(this)) Lcd::present(*buf);
}

void Canvas::shown() { Lcd::present(*buf); }

void Canvas::key(int code, bool pressed) {
    if (pressed) keyPressed(code);
    else keyReleased(code);
}

static Font* MENU_FONT() { return Font::menu(Font::STYLE_PLAIN); }
static Font* MENU_TITLE() { return Font::menu(Font::STYLE_BOLD); }

void Screen::shown() {
    std::vector<String> r = rows();
    int n = (int)r.size();
    if (sel < 0 || sel >= n || !selectable(sel)) sel = step(n, -1, 1);
    top = 0;
    render();
}

void Screen::key(int code, bool pressed) {
    if (!pressed) return;
    int n = (int)rows().size();
    if (code == -1 || code == '2') move(n, -1);
    else if (code == -2 || code == '8') move(n, 1);
    else if (code == -5 || code == -6 || code == '5') {
        if (sel >= 0) choose(sel);
        else fire(command({Command::OK, Command::SCREEN, Command::ITEM}));
    } else if (code == -7) {
        fire(command({Command::BACK, Command::EXIT, Command::CANCEL, Command::STOP}));
    }
    if (Display::isCurrent(this)) render();
}

int Screen::step(int n, int from, int d) {
    for (int i = 1; i <= n; i++) {
        int r = ((from + d * i) % n + n) % n;
        if (selectable(r)) return r;
    }
    return -1;
}

void Screen::move(int n, int d) {
    if (sel >= 0) sel = step(n, sel, d);
    else top += d;  // plain text: scroll
}

// Draw a higher-resolution menu from the same rows and commands as the phone.
struct DesktopMenu {
    String title;
    std::vector<String> rows;
    std::vector<bool> headings;
    int selected, first;
    bool ok;
};
static DesktopMenu menu;
static constexpr int pageRows = 6;

void Screen::render() {
    static ImageRef buf;
    std::vector<String> rws = rows();
    int n = (int)rws.size();
    if (!buf || buf->r != Lcd::res) buf = Image::createImage(Lcd::W, Lcd::H);
    Graphics g = buf->getGraphics();
    g.setColor(0xFFFFFF);
    g.fillRect(0, 0, Lcd::W, Lcd::H);
    g.setColor(0);
    int y = 0;
    if (!title.empty()) {
        g.setFont(MENU_TITLE());
        g.drawString(title, Lcd::W / 2, 0, Graphics::TOP | Graphics::HCENTER);
        y = MENU_TITLE()->getHeight();
        g.drawLine(0, y, Lcd::W, y);
        y += 2;
    }
    int hgt = MENU_FONT()->getHeight();
    int bottom = Lcd::H - hgt;
    g.setFont(MENU_FONT());
    g.drawString(sel >= 0 ? tr(L"Select",L"Elegir") : command({Command::OK, Command::SCREEN, Command::ITEM}) ? L"OK" : tr(L"Back",L"Volver"),
                 Lcd::W / 2, Lcd::H, Graphics::BOTTOM | Graphics::HCENTER);

    int lcdRows = std::max(1, (bottom - y) / hgt);
    int visible = extendedMenus() ? pageRows : lcdRows;
    if (sel >= 0) {
        if (sel < top) top = sel > 0 && !selectable(sel - 1) ? sel - 1 : sel;  // keep a group's label in view
        if (sel >= top + visible) top = sel - visible + 1;
    }
    top = std::max(0, std::min(top, n - visible));

    // When the small LCD and the readable menu are both visible, scroll each
    // independently to keep the selection on screen in both views.
    int first = std::max(top, sel-lcdRows+1);
    g.setClip(0, y, Lcd::W, bottom - y);
    for (int i = first; i < n && i < first + lcdRows; i++, y += hgt) {
        if (i == sel) {
            g.fillRect(0, y, Lcd::W, hgt);
            g.setColor(0xFFFFFF);
        }
        g.drawString(rws[i], 2, y, Graphics::TOP | Graphics::LEFT);
        g.setColor(0);
    }
    if (first > 0) g.drawString(L"▲", Lcd::W - 1, bottom - lcdRows * hgt, Graphics::TOP | Graphics::RIGHT);
    if (first + lcdRows < n) g.drawString(L"▼", Lcd::W - 1, bottom, Graphics::BOTTOM | Graphics::RIGHT);
    Lcd::present(*buf);
    if (!g_replay && g_modern) {
        std::vector<bool> headings(n);
        for (int i = 0; i < n; ++i) headings[i] = sel >= 0 && !selectable(i);
        menu = {title, std::move(rws), std::move(headings), sel, top,
                command({Command::OK, Command::SCREEN, Command::ITEM}) != nullptr};
    }
}

// Java's String.split(single char): trailing empty strings are dropped, "" gives {""}.
static std::vector<String> split(const String& s, wchar_t sep) {
    std::vector<String> parts;
    if (s.empty()) return {String()};
    size_t start = 0;
    for (size_t i = 0; i <= s.size(); i++)
        if (i == s.size() || s[i] == sep) {
            parts.push_back(s.substr(start, i - start));
            start = i + 1;
        }
    while (!parts.empty() && parts.back().empty()) parts.pop_back();
    return parts;
}

void Screen::wrap(const String& text, std::vector<String>& out) {
    for (const String& para : split(text, L'\n')) {
        String line;
        for (const String& word : split(para, L' ')) {
            String next = line.empty() ? word : line + L" " + word;
            if (MENU_FONT()->stringWidth(next) > Lcd::W - 8 && !line.empty()) {
                out.push_back(line);
                line = word;
            } else {
                line = next;
            }
        }
        out.push_back(line);
    }
}

Command List::SELECT_COMMAND(L"", Command::SCREEN, 0);

int Form::append(const String& s) {
    texts.push_back(s);
    entries.push_back(nullptr);
    return (int)entries.size() - 1;
}

int Form::append(const ItemRef& item) {
    texts.push_back(String());
    entries.push_back(item);
    return (int)entries.size() - 1;
}

std::vector<String> Form::rows() {
    std::vector<String> out;
    rowGroup.clear();
    rowOption.clear();
    auto pad = [&] {
        while (rowGroup.size() < out.size()) {
            rowGroup.push_back(nullptr);
            rowOption.push_back(-1);
        }
    };
    for (size_t e = 0; e < entries.size(); e++) {
        if (auto cg = dynamic_cast<ChoiceGroup*>(entries[e].get())) {
            if (!cg->label.empty()) wrap(cg->label, out);
            pad();
            for (int i = 0; i < (int)cg->items.size(); i++) {
                out.push_back((cg->isSelected(i) ? L"(•) " : L"(  ) ") + cg->items[i]);
                rowGroup.push_back(cg);
                rowOption.push_back(i);
            }
        } else {
            wrap(entries[e] ? entries[e]->label : texts[e], out);
        }
        pad();
    }
    return out;
}

bool Form::selectable(int row) { return row >= 0 && row < (int)rowGroup.size() && rowGroup[row] != nullptr; }

void Form::choose(int row) {
    ChoiceGroup* cg = rowGroup[row];
    cg->setSelectedIndex(rowOption[row], true);
    if (itemListener) itemListener->itemStateChanged(cg);
}

// ============================================================================ LCD window

namespace Lcd {
volatile int res = 4;
}

static const int HD = 4;
static const uint32_t INK = 0x1E2814, LIT = 0xB4D060, DARK = 0x8A967A, BEZEL = 0x141C18;  // 0xRRGGBB
static const wchar_t* MODES[] = {L"Scaling: whole pixels", L"Scaling: LCD grid", L"Scaling: fit to window"};

static HWND g_hwnd;
// Default graphics = the phone's: 96x65 1-bit, whole pixels, LCD colours (F9 restores these).
static const int DEFAULT_MODE = 0;
static int g_mode = DEFAULT_MODE;
static bool g_lit = true;
static int g_fw = Lcd::W, g_fh = Lcd::H;                // presented frame size
static std::vector<uint32_t> g_frame(Lcd::W * Lcd::H, 255);  // presented frame (Image::px format)
static bool g_help;         // radar
static bool g_reveal=true;
static bool g_rotate=true;
static bool g_keys = true;  // F1: the key panel in the side border
static int g_frameStyle;  // 0 bare LCD, 1 close-up, 2 complete Nokia 3410
enum class Page { Closed, Home, Video, Game, Radar, Controls, History, Progress, Confirm, Levels };
static Page page = Page::Closed;
static void drawOptions(HDC dc, int cw, int ch);
static void optionKey(int code);
static int g_padSlot = -1;  // connected Xbox controller, -1 = none
bool controllerPresent(){return g_padSlot>=0;}
static String g_osd;
static DWORD g_osdUntil;
static std::set<int> g_held;
static bool g_fullscreen;
static WINDOWPLACEMENT g_placement = {sizeof(WINDOWPLACEMENT)};

static String configPath() { return appDataDir() + L"\\recomp.properties"; }

static void loadSettings() {
    bool hd = false;
    FILE* f = _wfopen(configPath().c_str(), L"r");
    // Inherit display options on first launch, leaving the old port's preferences intact.
    if (!f) f = _wfopen((appDataDir() + L"\\display.properties").c_str(), L"r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof line, f)) {
            if (!strncmp(line, "hd=", 3)) hd = !strncmp(line + 3, "true", 4);
            if (!strncmp(line, "mode=", 5)) g_mode = ((atoi(line + 5) % 3) + 3) % 3;
            if (!strncmp(line, "palette=", 8)) g_palette = ((atoi(line + 8) % PALETTE_COUNT) + PALETTE_COUNT) % PALETTE_COUNT;
            if (!strncmp(line, "keys=", 5)) g_keys = !strncmp(line + 5, "true", 4);
            if (!strncmp(line, "radar=", 6)) g_help = line[6]=='1';
            if (!strncmp(line, "rotate=", 7)) g_rotate = line[7]=='1';
            if (!strncmp(line, "reveal=", 7)) g_reveal = line[7]=='1';
            if (!strncmp(line, "frame=", 6)) g_frameStyle = std::clamp(atoi(line+6),0,2);
            if (!strncmp(line, "menus=lcd", 9)) g_modern = false;
            if (!strncmp(line, "recompLang=", 11))
                for (int i = 0; i < LANGUAGE_COUNT; i++) {
                    char tag[16];
                    WideCharToMultiByte(CP_ACP, 0, LANGUAGES[i], -1, tag, sizeof tag, nullptr, nullptr);
                    size_t n = strlen(tag);
                    if (!strncmp(line + 11, tag, n) && (line[11 + n] == '\n' || line[11 + n] == '\r' || !line[11 + n])) g_language = i;
                }
        }
        fclose(f);
    }
    Lcd::res = hd ? HD : 1;
}

static void saveSettings() {
    FILE* f = _wfopen(configPath().c_str(), L"w");
    if (!f) return;  // settings are a convenience; never block the game
    fprintf(f, "#Munkiki's Castles PC\nhd=%s\nmode=%d\npalette=%d\nkeys=%s\nrecompLang=%ls\nmenus=%s\nframe=%d\n", Lcd::res > 1 ? "true" : "false",
            g_mode, g_palette, g_keys ? "true" : "false", LANGUAGES[g_language], g_modern ? "enhanced" : "lcd", g_frameStyle);
    fprintf(f,"radar=%d\nrotate=%d\nreveal=%d\n",g_help,g_rotate,g_reveal);
    fclose(f);
}

static void notice(const String& text, DWORD ms) {
    g_osd = text;
    g_osdUntil = GetTickCount() + ms;
    if (g_hwnd) {
        InvalidateRect(g_hwnd, nullptr, FALSE);
        SetTimer(g_hwnd, 1, ms + 50, nullptr);
    }
}

void Lcd::present(const Image& f) {
    menu.rows.clear();
    g_fw = f.w * f.r;
    g_fh = f.h * f.r;
    g_frame = f.px;
    if (g_dump) {  // equivalence tests: ink bits at phone resolution
        uint8_t ink[W * H];
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) ink[y * W + x] = f.sample(x, y) < 128;
        fwrite(ink, 1, sizeof ink, g_dump);
    }
    if (g_hwnd) InvalidateRect(g_hwnd, nullptr, FALSE);
}

void Lcd::setLit(bool on) {
    g_lit = on;
    if (g_hwnd) InvalidateRect(g_hwnd, nullptr, FALSE);
}

// ---- help mode (F5): map of the castle in the top-right corner ----

bool helpMode() { return g_help && g_reveal; }

static HFONT uiFont(int h, bool bold) {
    return CreateFontW(-h, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
}

static int textWidth(HDC dc, int h, bool bold, const String& s) {
    HFONT f = uiFont(h, bold);
    HGDIOBJ old = SelectObject(dc, f);
    SIZE sz = {};
    GetTextExtentPoint32W(dc, s.c_str(), (int)s.size(), &sz);
    SelectObject(dc, old);
    DeleteObject(f);
    return sz.cx;
}

// Item symbols on the map and in the legend share both colour and silhouette.
static void drawRadar(HDC dc,int left,int width,int height,const HelpMap& m){
    if(width<90 || height<165)return;
    int saved=SaveDC(dc);
    SetBkMode(dc,TRANSPARENT);
    int panel=std::min(width-8,height*55/100),pad=std::max(3,panel/20);
    int size=panel-2*pad,line=std::min(panel/6,(height-size-2*pad)/5);
    int x=left+(width-panel)/2,y=(height-size-line*5-2*pad)/2;
    int ox=x+pad,oy=y+pad+line;
    auto box=[&](int a,int b,int w,int h,COLORREF c){
        RECT r{a,b,a+w,b+h};
        SetDCBrushColor(dc,c);FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));
    };
    auto label=[&](const String& s,int a,int b,int w,int sz,COLORREF c,bool right=false){
        while(sz>8 && textWidth(dc,sz,true,s)>w)--sz;
        auto font=uiFont(sz,true);auto old=SelectObject(dc,font);
        SetTextColor(dc,c);
        RECT r{a,b,a+w,b+line};
        DrawTextW(dc,s.c_str(),-1,&r,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|(right?DT_RIGHT:DT_LEFT));
        SelectObject(dc,old);DeleteObject(font);
    };
    constexpr COLORREF dark=RGB(13,22,18),paper=RGB(244,249,230),mint=RGB(190,222,113);
    box(x,y,panel,height-2*y,RGB(30,44,36));
    box(ox,oy,size,size,dark);
    label(L"RADAR",ox,oy-line,size/2,line*55/100,mint);
    label(g_rotate?tr(L"Follow",L"Seguir"):tr(L"North ↑",L"Norte ↑"),ox+size/2,oy-line,size/2,line/2,paper,true);
    int face=g_rotate?m.face:0;
    auto rotate=[&](int x,int z){
        switch(face){
            case 1:return POINT{z,15-x};
            case 2:return POINT{15-x,15-z};
            case 3:return POINT{15-z,x};
            default:return POINT{x,z};
        }
    };
    int x0=16,y0=16,x1=-1,y1=-1;
    auto include=[&](int a,int b){
        auto [i,j]=rotate(a,b);
        x0=std::min(x0,(int)i);x1=std::max(x1,(int)i);
        y0=std::min(y0,(int)j);y1=std::max(y1,(int)j);
    };
    for(int z=0;z<16;z++)for(int a=0;a<16;a++)if(m.top[z][a]>=0)include(a,z);
    for(auto& it:m.items)include(it.x,it.z);
    include(m.px,m.pz);
    int cell=std::max(2,(size-2*pad)/std::max({4,x1-x0+1,y1-y0+1}));
    auto centre=[&](int a,int b){
        auto [i,j]=rotate(a,b);
        return POINT{ox+(size+(2*i-x0-x1)*cell)/2,oy+(size+(2*j-y0-y1)*cell)/2};
    };
    for(int z=0;z<16;z++)for(int a=0;a<16;a++){
        int level=m.top[z][a];
        if(level<0)continue;
        auto [cx,cy]=centre(a,z);
        int l=cx-cell/2,t=cy-cell/2;
        int k=std::clamp(72+(level+1-m.py)*10,43,123);
        box(l,t,cell-1,cell-1,RGB(k-17,k+7,k));
        box(l,t,cell-1,std::max(1,cell/10),RGB(k+5,k+32,k+18));
    }
    const COLORREF colours[]={RGB(255,215,75),RGB(92,233,238),RGB(227,151,255),RGB(255,116,123),paper};
    // Seven rows per icon, MSB first. The arrow rotates on a fixed map.
    static constexpr int shape[][7]={
        {15,15,9,9,57,123,50},{56,68,68,60,8,14,12},
        {0,72,108,54,108,72,0},{54,127,127,127,62,28,8},{8,8,28,28,62,119,65}
    };
    auto icon=[&](int kind,int cx,int cy,int d,int facing=0){
        d=std::clamp(d,7,32);
        for(int pass=1;pass>=0;--pass)for(int j=0;j<7;j++)for(int i=0;i<7;i++){
            if(!(shape[kind][j]&(64>>i)))continue;
            int a=i,b=j;
            for(int r=0;r<facing;r++){int next=6-b;b=a;a=next;}
            int l=cx-d/2+a*d/7,t=cy-d/2+b*d/7;
            box(l-pass,t-pass,(a+1)*d/7-a*d/7+2*pass,(b+1)*d/7-b*d/7+2*pass,pass?dark:colours[kind]);
        }
    };
    int counts[4]={};
    for(auto& it:m.items){
        int kind=it.kind/8-1;
        if(kind<0 || kind>=4)continue;
        ++counts[kind];
        auto [cx,cy]=centre(it.x,it.z);
        icon(kind,cx,cy,cell*4/5);
    }
    auto [cx,cy]=centre(m.px,m.pz);
    icon(4,cx,cy,cell*4/5,g_rotate?0:m.face);
    const wchar_t* names[]={tr(L"Notes",L"Notas"),tr(L"Keys",L"Llaves"),tr(L"Shortcuts",L"Atajos"),tr(L"Lives",L"Vidas")};
    for(int i=0;i<4;i++){
        int yy=oy+size+i*line;
        icon(i,ox+line/2,yy+line/2,line*55/100);
        label(names[i],ox+line,yy,size-2*line,line*52/100,counts[i]?paper:RGB(155,175,161));
        label(std::to_wstring(counts[i]),ox+size-line,yy,line,line*56/100,counts[i]?colours[i]:RGB(155,175,161),true);
    }
    RestoreDC(dc,saved);
}

static int keyPanelWidth(int ch){return std::max(140,ch/3);}

static void drawHints(HDC dc,int left,int h){
    if(!g_keys || left<100 || h<220 || !gameCanPause() || page!=Page::Closed)return;
    const bool pad=g_padSlot>=0;
    constexpr COLORREF ink=RGB(15,26,21),paper=RGB(243,247,226),accent=RGB(190,222,113);
    struct Hint{const wchar_t *key,*name; COLORREF fill;};
    const Hint actions[]={
        {pad?L"A":L"Enter",tr(L"Push",L"Empujar"),RGB(125,224,132)},
        {pad?L"X":L"Z",tr(L"Hit",L"Golpear"),RGB(116,194,255)},
        {pad?L"Y":L"C",tr(L"Look",L"Mirar"),RGB(255,215,95)},
        {pad?L"Start":L"P",tr(L"Pause",L"Pausa"),paper},
        {pad?L"R3":L"Tab",tr(L"Options",L"Opciones"),paper}
    };
    int saved=SaveDC(dc);
    SetBkMode(dc,TRANSPARENT);
    SelectObject(dc,GetStockObject(NULL_PEN));
    SelectObject(dc,GetStockObject(DC_BRUSH));
    int width=std::min(left-8,h*55/100),x=(left-width)/2,inset=width/16;
    int step=std::min(h/7,width*29/100),size=std::min(step/3,width/10);
    int top=(h-6*step)/2,col=width/3;
    auto box=[&](int a,int b,int w,int ht,COLORREF c){
        RECT r{a,b,a+w,b+ht};
        SetDCBrushColor(dc,c);FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));
    };
    auto label=[&](const wchar_t* text,int a,int cy,int w,int fontSize,bool bold,COLORREF color,bool centered){
        while(fontSize>8 && textWidth(dc,fontSize,bold,text)>w)--fontSize;
        auto font=uiFont(fontSize,bold);auto old=SelectObject(dc,font);
        SetTextColor(dc,color);
        RECT r{a,cy-step/2,a+w,cy+step/2};
        DrawTextW(dc,text,-1,&r,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|(centered?DT_CENTER:DT_LEFT));
        SelectObject(dc,old);DeleteObject(font);
    };
    box(x,top,width,6*step,RGB(30,44,36));
    label(pad?tr(L"CONTROLLER",L"MANDO"):tr(L"KEYBOARD",L"TECLADO"),
          x+inset,top+step/2,width-2*inset,size,true,accent,false);
    for(int i=0;i<(int)std::size(actions);++i){
        auto& a=actions[i];
        int cy=top+(i+1)*step+step/2,cx=x+inset+col/2;
        box(x+inset,top+(i+1)*step,width-2*inset,1,RGB(61,82,66));
        bool round=pad && i<3;
        int bh=step*55/100,bw=round?bh:col;
        SetDCBrushColor(dc,round?a.fill:RGB(217,230,212));
        if(round)Ellipse(dc,cx-bw/2,cy-bh/2,cx-bw/2+bw,cy-bh/2+bh);
        else RoundRect(dc,cx-bw/2,cy-bh/2,cx-bw/2+bw,cy-bh/2+bh,bh/3,bh/3);
        label(a.key,cx-bw/2,cy,bw,round?size:size*4/5,true,ink,true);
        int start=x+2*inset+col,space=x+width-inset-start;
        bool stick=pad && i==4 && width>=155;
        label(a.name,start,cy-(stick?size*2/5:0),space,size,true,paper,false);
        if(stick)label(width>=230?tr(L"Click right stick",L"Pulsa el stick derecho"):tr(L"Right stick",L"Stick derecho"),start,cy+size*3/5,space,
                       size*7/10,false,RGB(188,208,182),false);
    }
    RestoreDC(dc,saved);
}

static void drawMenu(HDC dc, int x, int y, int w, int h) {
    const COLORREF night = RGB(22,35,17), panel = RGB(29,42,33), tile = RGB(43,60,46);
    const COLORREF accent = RGB(190,222,113), white = RGB(243,247,226), mint = RGB(178,199,164);
    int saved = SaveDC(dc);
    IntersectClipRect(dc,x,y,x+w,y+h);
    SetBkMode(dc, TRANSPARENT);
    auto fill = [&](int l, int t, int width, int height, COLORREF colour) {
        RECT r{l,t,l+width,t+height};
        SetDCBrushColor(dc, colour);
        FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
    };
    auto label = [&](const String& s, int l, int t, int width, int height, int size, bool bold, COLORREF colour) {
        while (size > 8 && textWidth(dc, size, bold, s) > width) --size;
        HFONT font = uiFont(size, bold);
        auto prev = SelectObject(dc, font);
        SetTextColor(dc, colour);
        RECT r{l,t,l+width,t+height};
        DrawTextW(dc, s.c_str(), (int)s.length(), &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        SelectObject(dc, prev);
        DeleteObject(font);
    };
    int pad = std::max(2,h/19);
    fill(x,y,w,h,panel);
    int left = x+2*pad, width = w-4*pad;
    int step = std::max(1,h/9), n = (int)menu.rows.size(), count = std::min(n,pageRows);
    int top = y+h/5+(pageRows-count)*step/3;
    bool main = menu.title == L"Munkiki's Castles";
    label(menu.title, left,y+h/30,width,h/8,h/15,true,white);
    fill(left,y+h/6,width,std::max(1,h/300),tile);
    fill(left,y+h/6,pad*2,std::max(1,h/200),accent);
    for (int i=0; i<count; ++i) {
        int idx = menu.first+i, row = top+step*i;
        bool on = idx==menu.selected;
        bool plain = menu.selected<0;
        bool group = menu.headings[idx];
        if (!plain && !group) fill(left,row,width,step-step/10,on ? accent : tile);
        int inset = plain || group ? 0 : pad*2/3;
        label(menu.rows[idx],left+inset,row,width-2*inset-(on?pad:0),step-step/10,
              h/(group?24:plain?22:19),on || group,on ? night : group ? mint : white);
        if (on) for (int j=0; j<pad/3; ++j)
            fill(left+width-pad+j,row+step*9/20-pad/3+j,1,2*(pad/3-j),night);
    }
    if (n>count) {
        int track = step*count-step/10;
        fill(left+width+pad/3,top,pad/6,track,tile);
        fill(left+width+pad/3,top+track*menu.first/n,pad/6,track*count/n,accent);
    }
    String hint = g_padSlot >= 0 ? tr(L"A   Select      B   Back",L"A   Elegir      B   Volver")
                                 : tr(L"Enter   Select      Esc   Back",L"Intro   Elegir      Esc   Volver");
    if (main) hint = g_padSlot >= 0 ? tr(L"A   Select      B   Quit      Start   Options",L"A   Elegir      B   Salir      Start   Opciones")
                                     : tr(L"Enter   Select      Esc   Quit      Tab   Options",L"Intro   Elegir      Esc   Salir      Tab   Opciones");
    if (menu.selected<0) hint = menu.ok ? (g_padSlot >= 0 ? L"A   OK" : L"Enter   OK")
                                        : (g_padSlot >= 0 ? tr(L"B   Back",L"B   Volver") : tr(L"Esc   Back",L"Esc   Volver"));
    if (n>count) hint += L"      ↑ ↓";
    label(hint,left,y+h*89/100,width,h/12,h/27,true,mint);
    RestoreDC(dc,saved);
}

#include "phone.inl"

static void paintWindow(HDC hdc, int cw, int ch) {
    if (cw <= 0 || ch <= 0) return;
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), cw, -ch, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, bmp);
    uint32_t* out = (uint32_t*)bits;
    std::fill(out, out + (size_t)cw * ch, BEZEL);

    // Frame in LCD colours.
    uint32_t bg = g_lit ? LIT : DARK;
    int fw = g_fw, fh = g_fh;
    std::vector<uint32_t> lcd((size_t)fw * fh);
    for (size_t i = 0; i < lcd.size(); i++) {
        uint32_t p = g_frame[i];
        lcd[i] = (p & Image::COLOR) ? p & 0xFFFFFF : mix(INK, bg, (int)p);
    }

    HelpMap map{};
    const bool radar=g_help && page==Page::Closed && cw>=320 && ch>=165 && getHelpMap(map);
    int reserve=radar?std::min(cw/3,std::max(108,ch*46/100)):0;
    int viewW=cw;
    if(radar){
        int need=g_frameStyle?(g_frameStyle==2?ch*454/1048:ch*454/422):ch*96/65;
        if((cw-need)/2<reserve)viewW=cw-reserve;
    }
    int dw, dh;
    if (g_mode == 2) {
        double s = std::min(viewW / (double)Lcd::W, ch / (double)Lcd::H);
        dw = (int)(Lcd::W * s);
        dh = (int)(Lcd::H * s);
    } else {
        int s = std::max(1, std::min(viewW / Lcd::W, ch / Lcd::H));
        dw = Lcd::W * s;
        dh = Lcd::H * s;
    }
    dw = std::min(dw, viewW);
    dh = std::min(dh, ch);
    int ox = (viewW - dw) / 2, oy = (ch - dh) / 2;

    // With no phone, share existing free space between both panels when possible.
    // Keep the game at its chosen resolution and never paint over it.
    if(!g_frameStyle && radar && g_keys && gameCanPause() && cw-dw>=300){
        viewW=cw;
        ox=(cw-dw)/2;
    }
    int margin = g_frameStyle ? drawPhone(mem,viewW,ch,ox,oy,dw,dh) : ox;
    int radarLeft=viewW==cw?cw-margin:viewW;
    if (dw % fw == 0 && dh % fh == 0) {  // exact multiple: nearest neighbour
        for (int y = 0; y < dh; y++) {
            const uint32_t* src = &lcd[(size_t)(y * fh / dh) * fw];
            uint32_t* dst = out + (size_t)(oy + y) * cw + ox;
            for (int x = 0; x < dw; x++) dst[x] = src[x * fw / dw];
        }
    } else {
        // Nearest-neighbour up to the closest integer size, then bilinear for the rest.
        int k = std::max(1, dw / fw);
        int uw = fw * k, uh = fh * k;
        auto up = [&](int x, int y) { return lcd[(size_t)(y / k) * fw + x / k]; };
        for (int y = 0; y < dh; y++) {
            double sy = std::max(0.0, (y + 0.5) * uh / dh - 0.5);
            int y0 = std::min((int)sy, uh - 1), y1 = std::min(y0 + 1, uh - 1);
            int ty = (int)((sy - y0) * 256);
            uint32_t* dst = out + (size_t)(oy + y) * cw + ox;
            for (int x = 0; x < dw; x++) {
                double sx = std::max(0.0, (x + 0.5) * uw / dw - 0.5);
                int x0 = std::min((int)sx, uw - 1), x1 = std::min(x0 + 1, uw - 1);
                int tx = (int)((sx - x0) * 256);
                uint32_t a = mix(up(x0, y0), up(x1, y0), tx * 255 / 256), b = mix(up(x0, y1), up(x1, y1), tx * 255 / 256);
                dst[x] = mix(a, b, ty * 255 / 256);
            }
        }
    }

    double cell = dw / (double)Lcd::W;
    if (g_mode == 1 && cell >= 3) {  // gaps between LCD dots
        int t = std::max(1, (int)(cell / 6));
        for (int i = 1; i < Lcd::W; i++)
            for (int y = 0; y < dh; y++)
                for (int k = 0; k < t; k++) {
                    uint32_t& p = out[(size_t)(oy + y) * cw + ox + (int)(i * cell) + k];
                    p = mix(p, bg, 0x90);
                }
        for (int j = 1; j < Lcd::H; j++)
            for (int k = 0; k < t; k++) {
                uint32_t* row = out + (size_t)(oy + (int)(j * dh / (double)Lcd::H) + k) * cw + ox;
                for (int x = 0; x < dw; x++) row[x] = mix(row[x], bg, 0x90);
            }
    }

    // Keep the entire original 96x65 title unobstructed until the MIDlet changes screens.
    bool title = gameOnTitle();
    if (!title) {
        if (!menu.rows.empty()) {
            // Keep the text readable even when the full handset is only a few inches tall.
            if (g_frameStyle==2 && dh<250 && margin>300) {
                int width=std::min(margin-16,ch);
                drawMenu(mem,cw-width-8,(ch-width)/2,width,width);
            } else drawMenu(mem, ox, oy, dw, dh);
        }
        else if(radar)drawRadar(mem,radarLeft,cw-radarLeft,ch,map);
        drawHints(mem,margin,ch);
    }

    if (!title && page != Page::Closed) drawOptions(mem, cw, ch);
    if (!title && page == Page::Closed && !g_osd.empty() && GetTickCount() < g_osdUntil) {
        HFONT font = CreateFontW(-std::max(12, ch / 28), 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                                 CLEARTYPE_QUALITY, 0, L"Segoe UI");
        HGDIOBJ of = SelectObject(mem, font);
        SIZE sz;
        GetTextExtentPoint32W(mem, g_osd.c_str(), (int)g_osd.size(), &sz);
        HBRUSH br = CreateSolidBrush(RGB(20, 20, 20));
        HGDIOBJ ob = SelectObject(mem, br);
        HGDIOBJ op = SelectObject(mem, GetStockObject(NULL_PEN));
        int nx = g_keys ? ox + 10 : 10;  // keep clear of the key panel
        RoundRect(mem, nx, 10, nx + sz.cx + 20, 10 + sz.cy + 10, 10, 10);
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(255, 255, 255));
        TextOutW(mem, nx + 10, 15, g_osd.c_str(), (int)g_osd.size());
        SelectObject(mem, op);
        SelectObject(mem, ob);
        SelectObject(mem, of);
        DeleteObject(br);
        DeleteObject(font);
    }

    BitBlt(hdc, 0, 0, cw, ch, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
}

static void toggleFullscreen() {
    DWORD style = GetWindowLongW(g_hwnd, GWL_STYLE);
    if (!g_fullscreen) {
        MONITORINFO mi = {sizeof mi};
        GetWindowPlacement(g_hwnd, &g_placement);
        GetMonitorInfoW(MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);
        SetWindowLongW(g_hwnd, GWL_STYLE, style & ~WS_OVERLAPPEDWINDOW);
        SetWindowPos(g_hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    } else {
        SetWindowLongW(g_hwnd, GWL_STYLE, style | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(g_hwnd, &g_placement);
        SetWindowPos(g_hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
    g_fullscreen = !g_fullscreen;
}

/** PC key -> Nokia key code. */
static int keyCode(WPARAM vk) {
    switch (vk) {
        case VK_UP: return -1;
        case VK_DOWN: return -2;
        case VK_LEFT: return -3;
        case VK_RIGHT: return -4;
        case VK_RETURN: case VK_SPACE: return -5;
        case VK_ESCAPE: case VK_BACK: return -7;
        case VK_MULTIPLY: case 'P': return '*';
        case VK_DIVIDE: case 'C': return '#';
        case 'Z': return '0';
    }
    if (vk >= '0' && vk <= '9') return (int)vk;
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) return '0' + (int)(vk - VK_NUMPAD0);
    return 0;
}

static void sendKey(int code, bool pressed) {
    if (page != Page::Closed && pressed) {
        optionKey(code);
        return;
    }
    DisplayableRef d = g_display.current;
    try {
        if (d) d->key(code, pressed);
    } catch (JavaException&) {
    }
}

static void cycleScaling() {
    g_mode = (g_mode + 1) % 3;
    saveSettings();
    const wchar_t* es[]={L"Escala entera",L"Cuadrícula LCD",L"Ajustar a la ventana"};
    notice(spanishUI()?es[g_mode]:MODES[g_mode], 2000);
}

static void cyclePalette() {
    g_palette = (g_palette + 1) % PALETTE_COUNT;
    saveSettings();
    notice(String(tr(L"3D colours · ",L"Paleta · ")) + paletteName(), 2000);
}

// F9: graphics settings (resolution, scaling, 3D colours) back to their defaults; nothing else changes.
static void resetGraphics() {
    Lcd::res = 1;
    g_mode = DEFAULT_MODE;
    g_palette = 0;
    g_frameStyle = 0;
    saveSettings();
    DisplayableRef d = g_display.current;
    if (d) d->redraw();
    notice(tr(L"Default graphics",L"Gráficos originales restaurados"), 2000);
}

// F10: factory reset after confirmation. Deletes the game's own files (saved game, high scores, highest
// level, collected extra lives, settings) and closes; exiting without destroyApp keeps the progress still
// in memory from being saved back. Next launch is a first launch.
static void factoryReset() {
    for (const wchar_t* store : {L"KKM", L"MKK", L"OPT", L"KLP"}) {  // the game's record stores
        DeleteFileW(storePath(store).c_str());
        DeleteFileW((storePath(store) + L".tmp").c_str());
    }
    // A blank profile means factory defaults. Absence would import legacy settings again.
    if (FILE* f = _wfopen(configPath().c_str(), L"w")) fclose(f);
    PlaySoundW(nullptr, nullptr, 0);
    ExitProcess(0);  // not destroyApp: that would save the old progress again
}

static void cycleLanguage(int step = 1) {
    g_language = (g_language + LANGUAGE_COUNT + step) % LANGUAGE_COUNT;
    saveSettings();
    try {
        gameReloadTexts();
    } catch (JavaException&) {
    }
    notice(String(tr(L"Language · ",L"Idioma · ")) + LANGUAGE_NAMES[g_language], 2000);
}

static void toggleKeys() {
    g_keys = !g_keys;
    saveSettings();
    notice(g_keys?tr(L"Button hints on",L"Botones visibles"):tr(L"Button hints off",L"Botones ocultos"),1200);
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void toggleHelp() {
    g_help = !g_help;
    saveSettings();
    notice(g_help?tr(L"Radar on",L"Radar activado"):tr(L"Radar off",L"Radar desactivado"),1200);
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void toggleHD() {
    Lcd::res = Lcd::res == 1 ? HD : 1;
    saveSettings();
    notice(Lcd::res == 1 ? tr(L"Original resolution (96x65)",L"Resolución original (96 × 65)") : tr(L"High resolution",L"Alta resolución"), 2000);
    DisplayableRef d = g_display.current;
    if (d) d->redraw();
}

#include "options.inl"

// ---- Xbox controller (XInput 1.4, part of Windows 10 and 11; linked normally) ----

/**
 * D-pad / left stick = arrows, A = 5 (action / select), B = back, X = 0, Y = # (look), Start = * (pause),
 * View = fullscreen, LB = scaling, RB = high resolution. Phone keys are sent like keyboard presses.
 */
static void handlePad(bool ok,const XINPUT_GAMEPAD& pad,std::set<int>& down,WORD& prevButtons) {
    static const struct { WORD button; int code; } BUTTONS[] = {
        {XINPUT_GAMEPAD_A, -5}, {XINPUT_GAMEPAD_B, -7}, {XINPUT_GAMEPAD_X, '0'},
        {XINPUT_GAMEPAD_Y, '#'}, {XINPUT_GAMEPAD_START, '*'}};
    WORD b = ok ? pad.wButtons : 0;
    std::set<int> now;
    if (ok) {
        int lx = pad.sThumbLX, ly = pad.sThumbLY;
        auto stick = [&](int v, int code) { return v > (down.count(code) ? 12000 : 16000); };  // with hysteresis
        if ((b & XINPUT_GAMEPAD_DPAD_UP) || stick(ly, -1)) now.insert(-1);
        if ((b & XINPUT_GAMEPAD_DPAD_DOWN) || stick(-ly, -2)) now.insert(-2);
        if ((b & XINPUT_GAMEPAD_DPAD_LEFT) || stick(-lx, -3)) now.insert(-3);
        if ((b & XINPUT_GAMEPAD_DPAD_RIGHT) || stick(lx, -4)) now.insert(-4);
        for (auto& m : BUTTONS)
            if (b & m.button) now.insert(m.code);
    }
    WORD pressed = b & ~prevButtons;
    prevButtons = b;
    for (int c : down)
        if (!now.count(c)) sendKey(c, false);
    bool modal = page != Page::Closed;
    bool list = dynamic_cast<Screen*>(g_display.current.get()) != nullptr;
    const WORD shoulders=XINPUT_GAMEPAD_LEFT_SHOULDER|XINPUT_GAMEPAD_RIGHT_SHOULDER;
    // Repeat only directions, only in menus. Never repeat a confirmation or a game action.
    static int heldDir=0;
    static ULONGLONG nextMove=0;
    ULONGLONG t=GetTickCount64();
    int dir=(modal || list) && now.size()==1 && *now.begin()>=-4 && *now.begin()<=-1 ? *now.begin():0;
    bool repeat=dir && dir==heldDir && t>=nextMove;
    if(dir!=heldDir || !dir)nextMove=t+380;
    else if(repeat)nextMove=t+115;
    heldDir=dir;
    if (pressed & XINPUT_GAMEPAD_RIGHT_THUMB ||
        ((pressed & XINPUT_GAMEPAD_START) && list && !modal)) {
        openOptions();
    } else if (modal && (pressed & shoulders)) {
        int step=(pressed & XINPUT_GAMEPAD_LEFT_SHOULDER)?-1:1;
        if(page==Page::History && directPage)optionKey(step<0?-3:-4);
        else if(page!=Page::Levels && page!=Page::Confirm && !directPage)changeCategory(step);
    } else {
        for(int c:now){
            if(down.count(c) && !(repeat && c==dir))continue;
            sendKey(c=='*' && !modal && gameCanPause() ? -7 : c,true);
            if(modal || list || page!=Page::Closed)break;
        }
        if(!modal && !gameOnTitle() && page==Page::Closed){
            if(pressed & XINPUT_GAMEPAD_BACK)toggleFullscreen();
            if(!list && (pressed & XINPUT_GAMEPAD_LEFT_SHOULDER))cycleScaling();
            if(!list && (pressed & XINPUT_GAMEPAD_RIGHT_SHOULDER))toggleHD();
        }
    }
    down = now;
}

static void pollPad() {
    static const auto get = XInputGetState;
    int& slot = g_padSlot;
    static DWORD nextScan;
    static WORD prevButtons;
    static std::set<int> down;  // phone keys currently held by the pad
    XINPUT_STATE st = {};
    bool ok = slot >= 0 && get(slot, &st) == ERROR_SUCCESS;
    if (!ok && GetTickCount() >= nextScan) {  // probing empty slots is slow: once a second
        bool startup = nextScan == 0;
        nextScan = GetTickCount() + 1000;
        int was = slot;
        slot = -1;
        for (int i = 0; i < XUSER_MAX_COUNT && !ok; i++)
            if (get(i, &st) == ERROR_SUCCESS) slot = i, ok = true;
        if (ok && was < 0 && !startup) notice(tr(L"Controller connected",L"Mando conectado"), 2000);
        if (ok && was < 0) InvalidateRect(g_hwnd, nullptr, FALSE);
    }
    if (!ok && slot >= 0) InvalidateRect(g_hwnd, nullptr, FALSE);  // controls panel (F8) switches to keyboard
    if (!ok) slot = -1;
    ok = ok && GetForegroundWindow() == g_hwnd;

    // Do not carry the launcher's Play press through to the original title.
    static bool waitingForRelease=true;
    if (waitingForRelease && ok) {
        if (st.Gamepad.wButtons || std::abs((int)st.Gamepad.sThumbLX)>16000 ||
            std::abs((int)st.Gamepad.sThumbLY)>16000) return;
        waitingForRelease=false;
    }
    handlePad(ok,st.Gamepad,down,prevButtons);
}

static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            paintWindow(hdc, rc.right, rc.bottom);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_TIMER:
            KillTimer(hwnd, wp);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (wp == VK_TAB || wp == 'H' || wp == 'N') {
                if (!(lp & (1 << 30)) && !gameOnTitle()) {
                    if (wp == 'N') {if(page==Page::Closed)changeFrame(1);}
                    else openOptions(wp == 'H');
                }
                return 0;
            }
            if (wp >= VK_F1 && wp <= VK_F12 && (gameOnTitle() || page != Page::Closed)) {
                if (wp==VK_F8 && page==Page::Controls && !(lp & (1<<30))) closeOptions();
                return 0;
            }
            if (wp == VK_F12 && !(lp & (1 << 30))) {
                changeMenus();
                notice(g_modern ? tr(L"Enhanced menus",L"Menús mejorados") : tr(L"LCD menus",L"Menús LCD"), 1200);
                return 0;
            }
            if (wp == VK_F11) {
                if (!(lp & (1 << 30))) toggleFullscreen();
                return 0;
            }
            if (wp == VK_F2 && !(lp & (1 << 30))) {
                cycleScaling();
                return 0;
            }
            if (wp == VK_F3 && !(lp & (1 << 30))) {
                toggleHD();
                return 0;
            }
            if (wp == VK_F4 && !(lp & (1 << 30))) {
                cyclePalette();
                return 0;
            }
            if (wp == VK_F10) {
                if (!(lp & (1 << 30))) openDirect(Page::Confirm);
                return 0;
            }
            if (wp == VK_F9 && !(lp & (1 << 30))) {
                resetGraphics();
                return 0;
            }
            if (wp == VK_F6 && !(lp & (1 << 30))) {
                cycleLanguage();
                return 0;
            }
            if (wp == VK_F7 && !(lp & (1 << 30))) {
                openDirect(Page::Levels);
                return 0;
            }
            if (wp == VK_F8 && !(lp & (1 << 30))) {
                openDirect(Page::Controls);
                return 0;
            }
            if (wp == VK_F1 && !(lp & (1 << 30))) {
                toggleKeys();
                return 0;
            }
            if (wp == VK_F5 && !(lp & (1 << 30))) {
                toggleHelp();
                return 0;
            }
            if (int c = keyCode(wp)) {
                if (g_held.insert(c).second) sendKey(c=='*' && page==Page::Closed && gameCanPause() ? -7 : c, true);  // phone keys don't auto-repeat
                return 0;
            }
            break;
        case WM_KEYUP:
        case WM_SYSKEYUP:
            if (wp == VK_F10) return 0;  // F10 would otherwise open the (empty) window menu
            if (int c = keyCode(wp)) {
                if (g_held.erase(c)) sendKey(c, false);
                return 0;
            }
            break;
        case WM_KILLFOCUS:
            for (int c : std::vector<int>(g_held.begin(), g_held.end())) sendKey(c, false);
            g_held.clear();
            return 0;
        case WM_CLOSE:
            try {
                g_midlet->destroyApp(true);  // the game saves here
            } catch (JavaException&) {
            }
            ExitProcess(0);
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void createWindow(HINSTANCE inst) {
    // DPI awareness (per-monitor v2: crisp pixels at any Windows scale) is declared in res\munkiki.manifest.
    WNDCLASSW wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;  // everything is re-centred on resize
    wc.lpfnWndProc = wndProc;
    wc.hInstance = inst;
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"MunkikisCastles";
    RegisterClassW(&wc);

    HDC screen = GetDC(nullptr);
    int dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);
    int scale = std::max(4, 7 * dpi / 96);
    RECT rc = {0, 0, Lcd::W * scale + 2 * keyPanelWidth(Lcd::H * scale), Lcd::H * scale};  // side borders for the key panel
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    g_hwnd = CreateWindowW(L"MunkikisCastles", L"Munkiki's Castles", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, inst, nullptr);
    RECT wr, area;
    GetWindowRect(g_hwnd, &wr);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
    SetWindowPos(g_hwnd, nullptr, area.left + (area.right - area.left - (wr.right - wr.left)) / 2,
                 area.top + (area.bottom - area.top - (wr.bottom - wr.top)) / 2, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    ShowWindow(g_hwnd, SW_SHOW);
}

static void tick() {
    if (!g_taskActive || page != Page::Closed) return;
    try {
        g_task();
    } catch (JavaException&) {  // the phone's Timer thread would die here; keep the game alive instead
    }
}

// ============================================================================ entry point

// Scripted run for the equivalence tests: T = one game tick, K<code> / R<code> = key press / release.
static int replay(const wchar_t* script) {
    FILE* f = _wfopen(script, L"r");
    if (!f) return 2;
    char tok[64];
    while (fscanf(f, "%63s", tok) == 1) {
        if (tok[0] == 'T') tick();
        else if (tok[0] == 'K') sendKey(atoi(tok + 1), true);
        else if (tok[0] == 'R') sendKey(atoi(tok + 1), false);
    }
    fclose(f);
    if (g_dump) fclose(g_dump);
    return 0;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    int argc;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    const wchar_t* script = nullptr;
    for (int i = 1; i + 1 < argc; i++) {
        if (!wcscmp(argv[i], L"--replay")) script = argv[++i];
        else if (!wcscmp(argv[i], L"--dump")) g_dump = _wfopen(argv[++i], L"wb");
    }
    g_replay = script != nullptr;

    for (int id = 101; id <= 108; ++id) {
        if (!FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA)) {
            if (!g_replay) MessageBoxW(nullptr, L"Open Munkiki Recomp and import your original v1.06 JAR.",
                                       L"Missing game data", MB_ICONWARNING);
            return 3;
        }
    }

    if (g_replay) {
        Lcd::res = 1;
    } else {
        loadSettings();
        createWindow(inst);
    }

    g_midlet = createMIDlet();
    try {
        g_midlet->startApp();
    } catch (JavaException&) {
    }
    if (g_replay) return replay(script);

    timeBeginPeriod(1);
    LARGE_INTEGER freq, now, next;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&next);
    const LONGLONG period = freq.QuadPart / 10;  // 100 ms, the game's timer period
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        pollPad();
        QueryPerformanceCounter(&now);
        if (now.QuadPart >= next.QuadPart) {
            tick();
            next.QuadPart += period;
            if (now.QuadPart - next.QuadPart > 5 * period) next.QuadPart = now.QuadPart + period;  // after a stall
        } else {
            // Wake at least every 8 ms to poll the controller.
            LONGLONG ms = (next.QuadPart - now.QuadPart) * 1000 / freq.QuadPart;
            MsgWaitForMultipleObjects(0, nullptr, FALSE, (DWORD)std::max<LONGLONG>(1, std::min<LONGLONG>(ms, 8)), QS_ALLINPUT);
        }
    }
}
