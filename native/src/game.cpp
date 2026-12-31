// Munkiki's Castles (Nokia 3410, 2002) game logic, translated statement by statement from the
// original MIDlet's bytecode (classes KKM, c, d). Names are the original obfuscated ones; fields carry a
// trailing '_' because Java lets a field and a method share a name. Java evaluates operands left to
// right, so expressions with several stream reads are split into separate statements.
#include "platform.h"
#include <algorithm>

class KKM;

static Arr<jbyte> ah_ = {7, 8, 9, -90, 10, -91, 11, -92, 12, -93, 13, -94, 14, -95, 15, 16};
static Arr<jbyte> ao_, ap_;
static ImageRef aq_, ar_, as_;
static Arr<Arr<jbyte>> at_;
static Arr<TextureRef> a1_;
static Arr<jbyte> a6_, a7_, a8_, a9_, ba_, bb_, bc_, bd_, be_, bf_, bg_, bh_, bi_, bj_, bk_, bl_;
static Arr<Arr<jbyte>> cf_;
static Arr<jbyte> cg_;
static Arr<jshort> ch_;
static int cp_;
static Arr<jbyte> cy_;
static Arr<jshort> cz_;
static Arr<jbyte> c3_;

// class c: the game's FullCanvas.
class GameCanvas : public Canvas {
public:
    Arr<jbool> a_;
    KKM* b_;
    explicit GameCanvas(KKM* var1);
    static void a(Graphics& var0, int var1, int var2, int var3, int var4) { var0.setClip(var1, var2, var3, var4); }
    void paint(Graphics& var1) override;
    void a();
    void keyPressed(int var1) override { a(var1, true); }
    void keyReleased(int var1) override { a(var1, false); }
    void a(int var1, bool var2);
};

class KKM : public MIDlet, public CommandListener, public ItemStateListener {
public:
    Font* a_[3] = {};
    Arr<String> b_;
    Arr<jbool> c_ = Arr<jbool>(13);
    Display* d_ = nullptr;
    std::shared_ptr<GameCanvas> e_;
    jbyte f_ = -1;
    jbyte g_ = 0;
    Arr<ImageRef> h_ = Arr<ImageRef>(4);
    int i_ = 0;
    bool j_ = false;
    bool k_ = false;
    int l_ = 0;
    bool m_ = false;
    int n_ = 0;
    bool o_ = false;
    Timer q_;
    int r_ = 1;
    bool s_ = false;
    Command t_{L"", 2, 1};
    Command u_{L"", 4, 1};
    int v_ = 0, w_ = 0, x_ = 0, y_ = 0, z_ = 0, aa_ = 0;
    Arr<std::shared_ptr<Sound>> ab_;
    bool ac_ = true;
    bool ad_ = true;
    ChoiceGroupRef ae_;
    ChoiceGroupRef af_;
    ScreenRef ag_;
    bool ai_ = false;
    std::shared_ptr<M3D> aj_;
    jbyte ak_ = 0;
    bool al_ = false, am_ = false;
    int an_ = 0;
    int au_ = 0, av_ = 0, aw_ = 0;
    int ax_ = 0;
    Arr<int> ay_;
    int az_ = 0;
    Arr<int> a0_;
    int a2_ = 0, a3_ = 0, a4_ = 0, a5_ = 0;
    bool bn_ = false, bo_ = false;
    int bp_ = 0, bq_ = 0, br_ = 0, bs_ = 0, bt_ = 0, bu_ = 0, bv_ = 0, bw_ = 0, bx_ = 0;
    int by_ = 0, bz_ = 0, b0_ = 0, b1_ = 0, b2_ = 0, b3_ = 0, b4_ = 0, b5_ = 0, b6_ = 0, b7_ = 0, b8_ = 0, b9_ = 0;
    int ca_ = 0;
    int cb_ = 0;
    jlong cc_ = 0;
    int cd_ = 0;
    int ce_ = 0;
    jbyte ci_ = 0, cj_ = 0, ck_ = 0, cl_ = 0, cm_ = 0, cn_ = 0, co_ = 0;
    int cq_ = 0, cr_ = 0;
    jshort cs_ = 0;
    bool ct_ = false;
    int cu_ = 0, cv_ = 0;
    jbyte cw_ = 0, cx_ = 0;
    Arr<int> c0_;
    int c1_ = 0;
    bool c2_ = false;

    void startApp() override {
        try {
            try {
                auto var3 = RecordStore::openRecordStore(L"OPT", false);
                Arr<jbyte> var4 = var3->getRecord(1);
                var3->closeRecordStore();
                ac_ = var4[0] == 1;
                ad_ = var4[1] == 1;
                r_ = var4[2];
            } catch (JavaException&) {
                ac_ = true;
                ad_ = true;
                r_ = 1;
            }

            setLights(0, ad_ ? 100 : 0);
            InStream var7 = c(0);
            ab_ = Arr<std::shared_ptr<Sound>>(12);

            for (int var2 = 0; var2 < ab_.length(); ++var2) {
                jshort var8 = (jshort)var7->read();
                var8 = (jshort)(var8 | ((jshort)var7->read() & 255) << 8);
                Arr<jbyte> var11(var8);
                var7->read(var11);
                ab_[var2] = std::make_shared<Sound>(var11, 1);
                ab_[var2]->setGain(100);
            }

            var7->close();
            d_ = Display::getDisplay(this);
            e_ = std::make_shared<GameCanvas>(this);
            c((jbyte)0);
            if (!o_) d_->setCurrent(e_);

            e_->a();
            o_ = false;
            q_.schedule([this] { e(); }, 0, 100);  // class d: TimerTask calling e()
        } catch (JavaException&) {
        }
    }

    void a() {
        try {
            InStream var19;
            try {
                String var29 = systemLocale();
                var19 = getResourceAsStream(L"/" + var29);
                if (var19 == nullptr && var29.length() > 2) var19 = getResourceAsStream(L"/" + substring(var29, 0, 2));
                if (var19 == nullptr) var19 = getResourceAsStream(L"/en");
            } catch (JavaException&) {
                var19 = getResourceAsStream(L"/en");
            }

            b_ = Arr<String>(27);
            for (int var3 = 0; var3 < 27; ++var3) b_[var3] = readUTF(*var19);
            var19->close();

            try {
                InStream var20 = c(1972);
                cf_ = Arr<Arr<jbyte>>(var20->read());
                for (int var26 = 0; var26 < cf_.length(); ++var26) {
                    cf_[var26] = Arr<jbyte>(var20->read());
                    var20->read(cf_[var26]);
                }
                var20->close();
            } catch (JavaException&) {
            }

            cg_ = Arr<jbyte>(2048);
            ch_ = Arr<jshort>(2048);

            try {
                InStream var21 = getResourceAsStream(L"/MBF");
                cy_ = Arr<jbyte>(13);
                var21->read(cy_);
                int var8 = var21->read();
                cz_ = Arr<jshort>(var8);
                for (int var27 = 0; var27 < cz_.length(); ++var27) cz_[var27] = (jshort)var21->read();
                int var9 = 14 + var8;
                c3_ = Arr<jbyte>(1314 - var9);
                var21->read(c3_);
                var21->close();
            } catch (JavaException&) {
            }

            InStream var22 = getResourceAsStream(L"/i");
            var22->read(ao_ = Arr<jbyte>(8200));
            var22->close();
            var22 = getResourceAsStream(L"/a");
            var22->read(ap_ = Arr<jbyte>(8200));
            var22->close();
            var22 = c(554);
            var22->read(a6_ = Arr<jbyte>(6));
            var22->read(bh_ = Arr<jbyte>(12));
            var22->read(bg_ = Arr<jbyte>(8));
            var22->read(bf_ = Arr<jbyte>(12));
            var22->read(bk_ = Arr<jbyte>(12));
            var22->read(a8_ = Arr<jbyte>(36));
            var22->read(bc_ = Arr<jbyte>(6));
            var22->read(a7_ = Arr<jbyte>(24));
            var22->read(bb_ = Arr<jbyte>(12));
            var22->read(ba_ = Arr<jbyte>(72));
            var22->read(be_ = Arr<jbyte>(12));
            var22->read(a9_ = Arr<jbyte>(60));
            var22->read(bd_ = Arr<jbyte>(18));
            var22->read(bj_ = Arr<jbyte>(8));
            var22->read(bi_ = Arr<jbyte>(12));
            var22->read(bl_ = Arr<jbyte>(9));
            aq_ = a(var22);
            at_ = Arr<Arr<jbyte>>(23);

            for (int var28 = 0; var28 < 23; ++var28) {
                jbyte var30 = (jbyte)var22->read();
                var22->read();
                jbyte var31 = (jbyte)var22->read();
                var22->read();
                var22->read(at_[var28] = Arr<jbyte>((var30 >> 3) * var31));
            }

            ar_ = a(var22);
            as_ = a(var22);
            var22->close();
            aj_ = M3D::createInstance();
            aj_->setupBuffers(1 | 32, 96, 65);
            aj_->clearColor4ub(-1, -1, -1, -1);
            aj_->enable(2929);
            aj_->enable(2884);
            aj_->cullFace(1029);
            aj_->viewport(0, 0, 96, 65);
            aj_->matrixMode(5889);
            aj_->frustumxi(-196608, 196608, -133120, 133120, 196608, 65536000);
            aj_->enableClientState(32888);
            aj_->matrixMode(5888);
            aj_->enableClientState(32884);

            try {
                auto var10 = RecordStore::openRecordStore(L"MKK", false);
                Arr<jbyte> var11 = var10->getRecord(1);
                var10->closeRecordStore();
                ByteArrayInputStream var12(var11);
                int hi = var12.read() << 8;
                z_ = hi + var12.read();
                hi = var12.read() << 8;
                aa_ = hi + var12.read();
            } catch (JavaException&) {
            }

            a_[0] = Font::getFont(64, 0, 8);
            a_[1] = Font::getFont(64, 0, 0);
            a_[2] = Font::getFont(64, 0, 16);
            a1_ = Arr<TextureRef>(4);
            var22 = c(4095);

            try {
                a1_[0] = std::make_shared<Texture>(3553, 32832, a(var22));
                a1_[1] = std::make_shared<Texture>(3553, 32832, a(var22));
                a1_[2] = std::make_shared<Texture>(3553, 32832, a(var22));
                a1_[3] = std::make_shared<Texture>(3553, 32832, a(var22));
            } catch (JavaException&) {
            }

            var22->close();
        } catch (JavaException&) {
        }
    }

    void b() {
        ae_ = nullptr;
        af_ = nullptr;
        if (ag_ != nullptr) {
            try {
                ag_->removeCommand(&t_);
            } catch (JavaException&) {
            }
            try {
                ag_->removeCommand(&u_);
            } catch (JavaException&) {
            }
        }

        if (d_->getCurrent().get() == e_.get()) {
            k_ = true;
            e_->a();
        }

        ag_ = nullptr;
    }

    String instruction(int i) const {
        if(!spanishUI() || !desktopMenus())return b_[i];
        bool pad=controllerPresent();
        switch(i){
            case 8:return pad?L"Usa la cruceta o el stick izquierdo. Arriba y abajo para avanzar y retroceder. Izquierda y derecha para girar."
                             :L"Usa las flechas arriba y abajo para avanzar y retroceder. Gira con las flechas izquierda y derecha.";
            case 10:return pad?L"Ponte frente al bloque y pulsa A para empujarlo.":L"Ponte frente al bloque y pulsa Intro para empujarlo.";
            case 11:return pad?L"Pulsa X para golpear con el palo. Los bloques frágiles se rompen.":L"Pulsa Z para golpear con el palo. Los bloques frágiles se rompen.";
            case 15:return pad?L"Si te atascas, pulsa Start y elige Reiniciar nivel.":L"Si te atascas, pulsa P y elige Reiniciar nivel.";
            case 16:return pad?L"Pulsa Y para mirar en primera persona. Vuelve a pulsar Y para salir.":L"Pulsa C para mirar en primera persona. Vuelve a pulsar C para salir.";
            default:return b_[i];
        }
    }

    void a(jbyte var1) {
        if (g_ == 27) l();
        if (var1 == 24) i();

        g_ = var1;
        b();
        switch (var1) {
            case 24: {
                auto var9 = std::make_shared<List>(a(b_[17], valueOf(bu_)), 3);
                var9->append(b_[18], nullptr);
                if (desktopMenus()) var9->append(b_[22], nullptr);
                var9->append(b_[bu_ == 0 ? 21 : 19], nullptr);
                var9->append(b_[20], nullptr);
                ag_ = var9;
                break;
            }
            case 25:
            default: {
                f_ = -1;
                auto var11 = std::make_shared<List>(L"Munkiki's Castles", 3);
                try {
                    auto var14 = RecordStore::openRecordStore(L"KKM", false);
                    var14->closeRecordStore();
                    var11->append(b_[0], nullptr);
                    j_ = true;
                } catch (JavaException&) {
                    j_ = false;
                }
                var11->append(b_[1], nullptr);
                var11->append(b_[2], nullptr);
                var11->append(b_[3], nullptr);
                var11->append(b_[22], nullptr);
                if (extendedMenus()) var11->append(spanishUI() ? L"Historia del juego" : L"Game history", nullptr);
                ag_ = var11;
                break;
            }
            case 26: {
                l_ = 0;
                ++i_;
                m_ = false;
                if (i_ > ah_.length()) {
                    a((jbyte)25);
                } else {
                    jbyte var8;
                    if ((var8 = ah_[i_ - 1]) < 0) {
                        l_ = 1;
                        c((jbyte)5);
                        b((jbyte)2);
                        k(-var8);
                        m_ = true;
                        if (var8 != -95) bo_ = true;
                    } else {
                        g_ = 26;
                        f_ = 4;
                        auto var3 = std::make_shared<Form>(b_[3]);
                        var3->append(instruction(var8));
                        ag_ = var3;
                        ag_->addCommand(&u_);
                    }
                }
                break;
            }
            case 27: {
                f_ = -1;
                auto var6 = std::make_shared<Form>(b_[22]);
                ae_ = std::make_shared<ChoiceGroup>(b_[24], 1);
                ae_->append(b_[25], nullptr);
                ae_->append(b_[26], nullptr);
                ae_->setSelectedIndex(ac_ ? 1 : 0, true);
                var6->append(ae_);
                af_ = std::make_shared<ChoiceGroup>(b_[23], 1);
                af_->append(b_[25], nullptr);
                af_->append(b_[26], nullptr);
                af_->setSelectedIndex(ad_ ? 1 : 0, true);
                var6->append(af_);
                var6->setItemStateListener(this);
                ag_ = var6;
                break;
            }
            case 28: {
                auto var2 = std::make_shared<List>(b_[1], 3);
                var2->append(a(b_[4], L"1"), nullptr);
                var2->append(a(b_[4], valueOf(r_)), nullptr);
                ag_ = var2;
                break;
            }
        }

        if (ag_ != nullptr) {
            ag_->addCommand(&t_);
            ag_->setCommandListener(this);
            d_->setCurrent(ag_);
        }
    }

    void itemStateChanged(Item* var1) override {
        ChoiceGroup* var2 = (ChoiceGroup*)var1;
        bool var3 = false;
        if (var2->isSelected(1)) var3 = true;

        if (var1 == ae_.get()) {
            ac_ = var3;
            if (ac_) b(0);
        }

        if (var1 == af_.get()) {
            ad_ = var3;
            setLights(0, ad_ ? 100 : 0);
        }
    }

    void commandAction(Command* var1, Displayable* var2) override {
        if (var1 == &t_) {
            if (g_ == 24 && desktopMenus()) {b((jbyte)2);return;}
            if (g_ == 25) {
                s_ = true;
                a(false, false);
                destroyApp(true);
                notifyDestroyed();
            } else {
                a((jbyte)25);
            }
        }

        if (var1 == &u_) a((jbyte)26);

        if (var1 == &List::SELECT_COMMAND) {
            List* var3 = (List*)var2;
            int var4 = var3->getSelectedIndex();
            switch (g_) {
                case 24:
                    if (desktopMenus() && var4>0) {
                        if (var4==1) {openOptions();return;}
                        --var4;
                    }
                    switch (var4) {
                        case 0: b((jbyte)2); return;
                        case 1: d(); return;
                        case 2: a((jbyte)25); return;
                        default: return;
                    }
                case 25:
                    if (j_) --var4;

                    switch (var4) {
                        case -1:
                            if (bt_ < 1) bt_ = 1;
                            l_ = 0;
                            c((jbyte)2);
                            b((jbyte)2);
                            break;
                        case 0:
                            if (r_ > 1) {
                                a((jbyte)28);
                            } else {
                                l_ = 1;
                                c((jbyte)2);
                                b((jbyte)0);
                            }
                            break;
                        case 1: c((jbyte)3); break;
                        case 2:
                            i_ = 0;
                            a((jbyte)26);
                            break;
                        case 3:
                            if (desktopMenus()) openOptions();
                            else a((jbyte)27);
                            break;
                        case 4: openOptions(true); break;
                    }
                    [[fallthrough]];
                case 26:
                case 27:
                default: break;
                case 28:
                    if (var4 == 0) r_ = 1;
                    l_ = 1;
                    c((jbyte)2);
                    b((jbyte)0);
            }
        }
    }

    void pauseApp() override {
        if (!o_ && f_ == 2) {
            i();
            if (n_ == 2) a((jbyte)24);
        }
        o_ = true;
    }

    void destroyApp(bool var1) override {
        pauseApp();
        a(false, true);
        q_.cancel();
    }

    void b(jbyte var1) {
        if (g_ != 0) {
            g_ = 0;
            b();
            d_->setCurrent(e_);
        }

        n_ = var1;
        switch (var1) {
            case 0:
                k_ = true;
                h_[0] = a(L"(" + instruction(15) + L")", 0);
                l_ = -(65 - h_[0]->getHeight() >> 1);
                if (l_ > 0) l_ = 0;
                bt_ = r_ - 1;
                break;
            case 1:
                k_ = true;
                h_[1] = a(a(b_[4], valueOf(bt_)), 1);
                h_[0] = a(a(b_[bt_ % 5 == 0 && bt_ < 25 ? 6 : 5], valueOf(bs_)), 0);
                l_ = -(65 - h_[0]->getHeight() - 14 >> 1);
                if (l_ > 0) l_ = 0;
                [[fallthrough]];
            case 2:
            case 3:
            case 6:
            default: break;
            case 4:
                r_ = bt_ + 1;
                if (bt_ > 30) r_ = 30;
                l();
                h_[0] = d(2143);
                k_ = true;
                l_ = 0;
                break;
            case 5:
                try {
                    int var4 = 25 + bw_;
                    h_[0] = d(2143);
                    h_[1] = Image::createImage(96, 65);
                    Graphics var5 = h_[1]->getGraphics();
                    var5.drawLine(3, 51, 6, 54);
                    var5.drawLine(7, 54, 10, 51);
                    int var3 = var4 > 25 ? 3 : 2;
                    GameCanvas::a(var5, 0, 0, var4 == 26 ? 65 : 96, 9);

                    for (int var11 = 0; var11 < var3; ++var11) {
                        var5.drawArc(3 + 26 * var11, 1, 20, 20, 0, 180);
                        var5.drawArc(10 + 26 * var11, 6, 6, 6, 0, 180);
                    }

                    GameCanvas::a(var5, 0, 42, 96, 51);

                    for (int var12 = 0; var12 < 2; ++var12) {
                        var5.drawArc(16 + 26 * var12, 29, 20, 20, 180, 180);
                        var5.drawArc(23 + 26 * var12, 38, 6, 6, 180, 180);
                    }

                    GameCanvas::a(var5, 0, 0, 96, 65);

                    for (int var13 = 0; var13 < 5; ++var13) {
                        var3 = var13 == 0 ? 51 : 41;
                        var5.drawLine(3 + var13 * 13, 9, 3 + var13 * 13, var3);
                        var5.drawLine(10 + var13 * 13, 9, 10 + var13 * 13, var3);
                    }

                    if (var4 == 25) {
                        var5.drawLine(55, 9, 55, 1);
                        var5.drawLine(62, 9, 62, 1);
                        var5.drawLine(55, 1, 62, 1);
                    } else if (var4 == 26) {
                        var5.drawLine(64, 1, 75, 1);
                        var5.drawLine(64, 6, 75, 6);
                        var5.drawLine(75, 1, 75, 6);
                    } else {
                        int var6 = var4 * 10 - 251;
                        var5.drawLine(68, 9, 68, var6);
                        var5.drawLine(75, 9, 75, var6);
                        var5.drawLine(68, var6, 75, var6);
                    }

                    for (int var14 = bt_ - 1; var14 >= 0; --var14) {
                        int var8 = var14 % 5;
                        int var17 = var14 / 5 * 13 + 2;
                        int var7 = 42 - var8 * 10;
                        if (var14 % 10 > 4) var7 = 44 - var7;

                        if (var8 == 4 && var8 != 29) {
                            ++var17;
                        } else if (var8 == 0 && var14 != 0) {
                            --var17;
                        }

                        GameCanvas::a(var5, var17, var7, 11, 9);
                        var5.drawImage(h_[0], var17, var7 - 53, 20);
                    }

                    for (int var15 = 0; var15 < bw_; ++var15) {
                        int var18 = 1 + var15 * 10;
                        GameCanvas::a(var5, 80, var18, 14, 10);
                        var5.drawImage(h_[0], 80 - (bt_ < 26 + var15 ? 0 : 13), var18 - 13, 20);
                    }
                } catch (JavaException&) {
                }

                k_ = true;
                l_ = 0;
                break;
            case 7: {
                r_ = bt_;
                l();
                b(6);
                l_ = bu_ < 0 ? 0 : 20;
                int var2 = bt_;
                if (bu_ < 0) --var2;
                var2 = var2 * 90 / 30 + bv_ / 1000;
                h_[0] = d(2659);
                h_[1] = a(valueOf(var2) + L"%", 2);
            }
        }
    }

    void c(jbyte var1) {
        if (f_ == 2 || f_ == 5) a(false, false);

        if (g_ != 0) {
            g_ = 0;
            b();
            d_->setCurrent(e_);
        }

        f_ = var1;
        k_ = true;
        switch (f_) {
            case 0:
                h_[0] = d(3311);
                b(10);
                [[fallthrough]];
            case 1:
            case 4:
            default: break;
            case 2:
            case 5:
                a(l_ == 1);
                if (l_ == 1) br_ = 0;
                f();
                break;
            case 3:
                l_ = 0;
                h_[0] = d(2143);
        }
    }

    bool c() {
        bool var1 = false;
        for (int var2 = 0; var2 < 13; ++var2) {
            var1 |= c_[var2] != 0;
            c_[var2] = false;
        }
        return var1;
    }

    void d() {
        if (bu_ > 0) {
            --bu_;
            ++br_;
            if (c2_) {
                try {
                    auto var1 = RecordStore::openRecordStore(L"KLP", true);
                    Arr<jbyte> var2 = {(jbyte)bt_};
                    var1->addRecord(var2, 0, var2.length());
                    var1->closeRecordStore();
                } catch (JavaException&) {
                }
            }

            k(bt_);
            b((jbyte)1);
        } else {
            --bu_;
            b((jbyte)7);
        }
    }

    // The 100 ms game tick (TimerTask d).
    void e() {
        if (s_ || o_ || g_ != 0) return;

        if (c_[12]) {
            if (f_ != 2) {
                c_[12] = false;
                a((jbyte)25);
                return;
            }
            if (n_ == 2) {
                c_[12] = false;
                a((jbyte)24);
                return;
            }
        }

        switch (f_) {
            case 0:
                if (l_ == 0) a();
                if (c() || ++l_ > 25) a((jbyte)25);
                [[fallthrough]];
            case 1:
            case 4:
            default: break;
            case 3:
                if (c() || ++l_ == 64) a((jbyte)25);
                break;
            case 5:
                if (m_) {
                    l_ = 1;
                    m_ = false;
                }

                ++l_;
                if (c_[5] || l_ > 50) {
                    c_[5] = false;
                    a((jbyte)26);
                    break;
                } else {
                    for (int var1 = 0; var1 < 12; ++var1) c_[var1] = false;

                    if (l_ == 15) {
                        Arr<jbyte> var2 = {-1, -1, -1, 2, -1, 5, -1, 0, -1, 2, -1, 5, -1, 3, -1, -1};
                        c_[var2[i_ - 1]] = true;
                    }
                }
                [[fallthrough]];
            case 2:
                if (n_ == 0 || n_ == 1) {
                    int var8 = n_ == 1 ? 14 : 0;
                    if (h_[0]->getHeight() > 65 - var8) {
                        if (c_[2]) {
                            k_ = true;
                            l_ -= 8;
                            if (l_ < 0) l_ = 0;
                            c_[2] = false;
                        }

                        if (c_[8]) {
                            int var3 = h_[0]->getHeight() + var8 - 65;
                            k_ = true;
                            l_ += 8;
                            if (l_ > var3) l_ = var3;
                            c_[8] = false;
                        }
                    }
                }

                switch (n_) {
                    case 0:
                        if (c()) b((jbyte)5);
                        break;
                    case 1:
                        if (c()) {
                            b((jbyte)2);
                            j();
                        }
                        break;
                    case 2:
                        j();
                        if (f_ == 5) c_[5] = false;

                        if (bx_ == 1) {
                            d();
                        } else if (bx_ != 0 && bt_ < 90) {
                            l_ = 0;
                            b((jbyte)3);
                            y_ = bx_ == 16 ? 500 : 0;
                            w_ = bx_ == 24 ? (5 - bt_ % 5) * 400 : 0;
                            if (w_ + y_ == 0 && cs_ < bq_) {
                                v_ = 190 * cs_ / (2 * bq_ - cs_) + 10;
                            } else {
                                v_ = 200;
                            }

                            while (br_ > 0) {
                                v_ = v_ * 3 >> 2;
                                --br_;
                            }

                            if (bt_ < 26) v_ >>= 1;
                            x_ = bt_ == 30 ? 400 : 0;
                        }
                        break;
                    case 3: {
                        jbyte var10 = 38;
                        if (25 + bw_ == bt_) {
                            a4_ = l_;
                            a5_ = bt_ == 30 ? 2 : 1;
                            var10 = 58;
                        }

                        ce_ = 11;
                        j();
                        if (ad_) setLights(0, (l_ & 4) * 5);
                        if (++l_ > var10) b((jbyte)4);
                        break;
                    }
                    case 4:
                        k_ = true;
                        if (++l_ > 8) {
                            if (v_ > 0) {
                                if ((v_ = a(v_)) == 0) l_ = 0;
                            } else if (y_ > 0) {
                                if ((y_ = a(y_)) == 0) l_ = 0;
                            } else if (w_ > 0) {
                                if ((w_ = a(w_)) == 0) {
                                    l_ = 0;
                                    w_ = -100;
                                }
                            } else if (x_ > 0) {
                                if ((x_ = a(x_)) == 0) l_ = 0;
                            } else if (l_ > 20) {
                                if (bt_ < 25 + bw_) {
                                    b((jbyte)5);
                                } else {
                                    b((jbyte)7);
                                }
                            }
                        }
                        break;
                    case 5:
                        if (c() || ++l_ > 50) {
                            ++bt_;
                            if (w_ == -100 && bt_ % 5 != 0) {
                                w_ = 100;
                                b((jbyte)4);
                            } else {
                                k(bt_);
                                br_ = 0;
                                b((jbyte)1);
                            }
                        }
                        [[fallthrough]];
                    case 6:
                    default: break;
                    case 7:
                        k_ = true;
                        if (++l_ > 50) {
                            if (bv_ > z_) {
                                aa_ = z_;
                                z_ = bv_;
                            } else {
                                aa_ = bv_;
                            }

                            try {
                                try {
                                    RecordStore::deleteRecordStore(L"KKM");
                                } catch (JavaException&) {
                                }
                                try {
                                    RecordStore::deleteRecordStore(L"MKK");
                                } catch (JavaException&) {
                                }

                                auto var9 = RecordStore::openRecordStore(L"MKK", true);
                                ByteArrayOutputStream var11;
                                var11.write(z_ >> 8);
                                var11.write(z_ & 255);
                                var11.write(aa_ >> 8);
                                var11.write(aa_ & 255);
                                var11.close();
                                Arr<jbyte> var4 = var11.toByteArray();
                                var9->addRecord(var4, 0, var4.length());
                                var9->closeRecordStore();
                            } catch (JavaException&) {
                            }

                            a((jbyte)25);
                        }
                }
        }

        if (g_ == 0) e_->a();
    }

    int a(int var1) {
        jbyte var2 = 1;
        if (var1 >= 100) {
            var2 = 100;
        } else if (var1 >= 10) {
            var2 = 10;
        }
        bv_ += var2;
        return var1 - var2;
    }

    void a(Graphics& var1, int var2, int var3, int var4, bool var5) {
        if (var2 != 0 || var5) {
            var1.setFont(a_[2]);
            for (int var6 = 0; var6 < 5; ++var6) {
                var1.drawString(valueOf(var2 % 10), var3 - var6 * 10, var4, 20);
                var2 /= 10;
                if (var2 == 0 && !var5) return;
            }
        }
    }

    void a(Graphics& var1) {
        GameCanvas::a(var1, 0, 0, 96, 65);
        if (k_) {
            var1.setColor(-1);
            var1.fillRect(0, 0, 96, 65);
            k_ = false;
        }

        var1.setColor(0);
        if (g_ == 0) {
            switch (f_) {
                case 0:
                    var1.drawImage(h_[0], 0, 0, 20);
                    [[fallthrough]];
                case 1:
                default: break;
                case 2:
                    switch (n_) {
                        case 0:
                        case 1:
                            var1.drawImage(h_[0], 0, (n_ == 1 ? 14 : 0) - l_, 20);
                            if (n_ == 1) {
                                var1.setColor(-1);
                                var1.fillRect(0, 0, 96, 13);
                                var1.drawImage(h_[1], 0, 0, 20);
                                var1.setColor(0);
                                var1.drawLine(0, 12, 100, 12);
                            }
                            return;
                        case 2:
                            if (c_[11]) {
                                c_[11] = false;
                                a((jbyte)24);
                            }
                            return;
                        case 3:
                        case 6:
                        default: return;
                        case 4: {
                            ImageRef var16 = a(a(b_[4], valueOf(bt_)), 1);
                            var1.drawImage(var16, 0, 96 - var16->getWidth() >> 1, 20);
                            var1.drawLine(0, 12, 100, 12);
                            var1.drawRect(20, 48, 53, 16);
                            a(var1, bv_, 63, 50, true);
                            int var15 = 0;
                            if (v_ > 0) {
                                var15 = v_;
                                GameCanvas::a(var1, 3, 20, 28, 22);
                                var1.drawImage(h_[0], -23, 2, 20);
                            } else if (y_ > 0) {
                                var15 = y_;
                                GameCanvas::a(var1, 16, 23, 15, 16);
                                var1.drawImage(h_[0], -34, -26, 20);
                            } else if (w_ > 0) {
                                var15 = w_;
                                GameCanvas::a(var1, 9, 20, 22, 22);
                                var1.drawImage(h_[0], -17, -20, 20);
                            } else if ((var15 = x_) != 0) {
                                GameCanvas::a(var1, 5, 22, 26, 18);
                                var1.drawImage(h_[0], -21, 22, 20);
                            }

                            GameCanvas::a(var1, 0, 0, 96, 65);
                            a(var1, var15, 63, 24, false);
                            return;
                        }
                        case 5: {
                            int var2 = bt_;
                            int var13 = var2 % 5;
                            int var4 = var2 / 5 * 13;
                            int var5 = 39 - var13 * 10;
                            if (var2 % 10 > 4) {
                                var5 = 39 - var5;
                                --var4;
                            }

                            if (l_ < 19) {
                                int var8 = l_ > 8 ? l_ - 8 : 0;
                                var1.drawImage(h_[1], 0, 0, 20);
                                --var2;
                                var13 = var2 % 5;
                                int var6 = var2 / 5 * 13;
                                int var7 = 39 - var13 * 10;
                                if (var2 % 10 > 4) {
                                    var7 = 39 - var7;
                                    --var6;
                                }

                                int var9 = (var4 - var6) * var8 / 10 + var6;
                                int var10 = (var5 - var7) * var8 / 10 + var7;
                                GameCanvas::a(var1, var9, var10, 15, 13);
                                var1.drawImage(h_[0], var9, var10, 20);
                            } else if (l_ < 39 && bt_ > 24) {
                                if (l_ < 35) {
                                    GameCanvas::a(var1, var4, var5, 15, 13);
                                    var1.drawImage(h_[0], var4, var5, 20);
                                }

                                if (l_ < 26) {
                                    GameCanvas::a(var1, l_ + 51, var5 + 4, 34 - l_, 7);
                                    var1.drawImage(h_[0], l_ + 37, var5 + 1, 20);
                                } else {
                                    int var17 = l_ < 35 ? (l_ - 1) % 3 : 0;
                                    if (l_ > 34) {
                                        var2 = l_ - 35;
                                        GameCanvas::a(var1, 80, var5 + 1, 14, 5);
                                        var1.drawImage(h_[0], 80 - (var2 == 3 ? 13 : 0), var5 - 12 - (var2 + 1 & 3) * 10, 20);
                                    }

                                    GameCanvas::a(var1, 78, var5 + 4, 7, 7);
                                    var1.drawImage(h_[0], 65, var5 - 22 - var17 * 10, 20);
                                }
                                return;
                            }
                            return;
                        }
                        case 7:
                            if (l_ < 20) {
                                var1.drawImage(h_[0], 0, 5 - (l_ < 10 ? (10 - l_) * 6 : 0), 20);
                            } else {
                                var1.drawRect(20, 10, 53, 16);
                                a(var1, bv_, 63, 12, true);
                                var1.drawImage(h_[1], 0, 40, 20);
                            }
                            return;
                    }
                    [[fallthrough]];
                case 3: {
                    var1.drawRect(20, 0, 53, 16);
                    a(var1, z_, 63, 2, true);
                    k_ = true;
                    if (aa_ != 0) {
                        var1.drawRect(20, 48, 53, 16);
                        a(var1, aa_, 63, 50, true);
                    }

                    int var3 = (l_ << 1) - 24;
                    GameCanvas::a(var1, var3, 25, 16, 14);
                    var1.drawImage(h_[0], var3, 25, 20);
                }
            }
        }
    }

    void b(int var1) {
        if (ac_) ab_[var1]->play(1);
    }

    void l() {
        try {
            try {
                RecordStore::deleteRecordStore(L"OPT");
            } catch (JavaException&) {
            }

            auto var1 = RecordStore::openRecordStore(L"OPT", true);
            Arr<jbyte> var2(3);
            var2[0] = ac_ ? 1 : 0;
            var2[1] = ad_ ? 1 : 0;
            var2[2] = (jbyte)r_;
            var1->addRecord(var2, 0, var2.length());
            var1->closeRecordStore();
        } catch (JavaException&) {
        }
    }

    InStream c(int var1) {
        try {
            InStream var2 = getResourceAsStream(L"/d");
            var2->skip(var1);
            return var2;
        } catch (JavaException&) {
            return nullptr;
        }
    }

    void b(Graphics& var1) {
        try {
            if (ai_ && (n_ == 2 || n_ == 3)) {
                c(var1);
                if (bs_ != 0 && bx_ == 0) {
                    GameCanvas::a(var1, 0, 0, 25, 14);
                    var1.drawImage(aq_, 0, 0, 20);
                    int var2 = bs_ < 10 ? 11 : 16;
                    jbyte var3 = 3;
                    int var4 = bs_;
                    int var5 = 0;

                    do {
                        int var6 = var2 - var5++ * 5;
                        GameCanvas::a(var1, var6, var3, 5, 7);
                        var1.drawImage(aq_, var6 - 24 - var4 % 10 * 4, var3, 20);
                        var4 /= 10;
                    } while (var4 > 0);
                }

                if (bo_) {
                    var1.drawImage(ar_, 73, 2, 20);
                    if (bp_ != -1) {
                        int var8 = bp_;
                        if (var8 == 11) var8 = 12;
                        if (var8 == 0) var8 = 11;
                        --var8;
                        int var10 = var8 % 3;
                        int var11 = var8 / 3;
                        var1.drawImage(as_, 75 + 6 * var10, 4 + 5 * var11, 20);
                    }
                }
            }

            a(var1);
        } catch (JavaException&) {
        }
    }

    ImageRef a(const String& var1, int var2) {
        int var5 = (int)var1.length();
        Font* var6 = a_[var2];
        Arr<String> var7(var5 * var6->charWidth(L'W') / 94 + 1);
        int var4 = 0;
        if (var6->stringWidth(var1) > 94) {
            int var12 = var6->charWidth(L' ');
            Arr<jchar> var13 = toCharArray(var1);
            int var11 = 0;
            int var9 = 0;
            int var10 = 0;

            for (int var3 = 0; var3 < var5; ++var3) {
                if (var13[var3] != L' ') var11 += var6->charWidth(var13[var3]);

                if (var3 == var5 - 1 || var13[var3] == L' ') {
                    if (var9 == 0) {
                        var7[var4] = String();
                    } else if (var9 + var11 + var12 <= 94) {
                        var7[var4] = var7[var4] + L" ";
                        var9 += var12;
                    } else {
                        ++var4;
                        var9 = 0;
                        var7[var4] = String();
                    }

                    var7[var4] = var7[var4] + substring(var1, var10, var3 == var5 - 1 ? var3 + 1 : var3);
                    var9 += var11;
                    var10 = var3 + 1;
                    var11 = 0;
                }
            }
        } else {
            var7[0] = var1;
        }

        int var8 = var6->getHeight();
        ImageRef var15 = Image::createImage(96, (var8 + 1) * (var4 + 1) + 1);
        Graphics var16 = var15->getGraphics();
        var16.setFont(var6);

        for (int var14 = 0; var14 <= var4; ++var14)
            var16.drawString(var7[var14], 96 - var6->stringWidth(var7[var14]) >> 1, var14 * (var8 + 1), 20);

        return var15;
    }

    String a(const String& var1, const String& var2) {
        int var3 = indexOf(var1, L"%N");
        String var4 = substring(var1, 0, var3) + var2;
        if (var3 != (int)var1.length() - 2) var4 = var4 + substring(var1, var3 + 2);
        return var4;
    }

    void a(bool var1, bool var2) {
        ai_ = var1;
        if (!var1) {
            ay_ = nullptr;
            a0_ = nullptr;
            if (var2) aj_->removeBuffers();
        }
    }

    ImageRef d(int var1) {
        ImageRef var2;
        try {
            InStream var3 = c(var1);
            var2 = a(var3);
            var3->close();
        } catch (JavaException&) {
        }
        return var2;
    }

    ImageRef a(const InStream& var1) {
        ImageRef var7;
        try {
            if (var1 == nullptr) throw JavaException{"NullPointerException"};
            int var2 = var1->read();
            var2 += var1->read() << 8;
            int var3 = var1->read();
            var3 += var1->read() << 8;
            Arr<jbyte> var6;
            var1->read(var6 = Arr<jbyte>(((var2 + 7 & -8) >> 3) * var3));
            ImageRef var8 = Image::createImage(var2, var3);
            Graphics var4 = var8->getGraphics();
            var4.drawPixels(var6, nullptr, 0, var2 + 7 & -8, 0, 0, var2, var3, 0, 1);
            var7 = Image::createImage(var8);
        } catch (JavaException&) {
        }
        return var7;
    }

    void f() {
        try {
            aj_->loadIdentity();
            aj_->clear(16384 | 256);
            if (a4_ < 16) {
                aj_->color4ub(-32, -32, -32, -1);
                if (an_ > 0) {
                    aj_->scalexi(655360, 655360 + an_, 655360);
                } else {
                    aj_->scalexi(655360, 655360, 655360);
                    aj_->translatexi(0, an_ << 1, 0);
                }

                aj_->vertexPointerub(3, 0, bl_);
                aj_->material(M3D::MAT_FLOOR);
                aj_->drawArrays(4, 0, 3);
                aj_->material(M3D::MAT_GREY);
                aj_->loadIdentity();
            }
        } catch (JavaException&) {
        }
    }

    void a(int var1, int var2) {
        ay_ = nullptr;
        a0_ = nullptr;
        ay_ = Arr<int>(var1 << 3);
        a0_ = Arr<int>(var2 << 2);
        al_ = false;
        ax_ = 0;
        az_ = 0;
        an_ = 0;
        av_ = 0;
        aw_ = 0;
        a5_ = 0;
        a4_ = 0;
        a2_ = -1;
        a3_ = -1;
        am_ = true;
    }

    void a(int var1, int var2, int var3, int var4) {
        a0_[var1 << 2] += var2;
        a0_[(var1 << 2) + 1] += var3;
        a0_[(var1 << 2) + 2] += var4;
    }

    void b(int var1, int var2, int var3, int var4) {
        ay_[var1 << 3] += var2;
        ay_[(var1 << 3) + 1] += var3;
        ay_[(var1 << 3) + 2] += var4;
    }

    int e(int var1) { return ay_[var1 << 3]; }
    int f(int var1) { return ay_[(var1 << 3) + 1]; }
    int g(int var1) { return ay_[(var1 << 3) + 2]; }

    void h(int var1) {
        ay_[(var1 << 3) + 3] = 0;
        a2_ = 0;
    }

    int c(int var1, int var2, int var3, int var4) {
        int var5 = ax_ << 3;
        ay_[var5++] = var1;
        ay_[var5++] = var2;
        ay_[var5++] = var3;
        ay_[var5++] = var4;
        ay_[var5++] = 1;
        ay_[var5++] = 1;
        ay_[var5] = 1;
        ++ax_;
        if (ax_ == ay_.length() >> 3) {
            int var8 = 0;

            for (int var6 = 0; var6 < ax_; ++var6) {
                if (ay_[var8 + 3] == 5) {
                    int var10 = ay_[var8];
                    int var11 = ay_[var8 + 1];
                    int var12 = ay_[var8 + 2];
                    int var13 = ay_[var8 + 4];
                    int var14 = ay_[var8 + 5];
                    int var15 = ay_[var8 + 6];
                    int var16 = 0;

                    while (var16 != 3) {
                        if (var16 == 0) {
                            ++var13;
                        } else if (var16 == 1) {
                            ++var14;
                        } else {
                            ++var15;
                        }

                        var5 = 0;
                        int var7 = var6 + 1;

                        for (int var9 = var7 << 3; var7 < ax_; ++var7) {
                            if (ay_[var9 + 3] == 5 && ay_[var9] < var10 + (var13 << 16) && ay_[var9] >= var10 &&
                                ay_[var9 + 1] < var11 + (var14 << 16) && ay_[var9 + 1] >= var11 &&
                                ay_[var9 + 2] < var12 + (var15 << 16) && ay_[var9 + 2] >= var12) {
                                ++var5;
                            }
                            var9 += 8;
                        }

                        if (var5 != var13 * var14 * var15 - 1) {
                            if (var16 == 0) {
                                --var13;
                            } else if (var16 == 1) {
                                --var14;
                            } else {
                                --var15;
                            }
                            ++var16;
                        }
                    }

                    if (var13 != 1 || var14 != 1 || var15 != 1) {
                        int var24 = var6 + 1;
                        for (int var25 = var24 << 3; var24 < ax_; ++var24) {
                            if (ay_[var25 + 3] == 5 && ay_[var25] < var10 + (var13 << 16) && ay_[var25] >= var10 &&
                                ay_[var25 + 1] < var11 + (var14 << 16) && ay_[var25 + 1] >= var11 &&
                                ay_[var25 + 2] < var12 + (var15 << 16) && ay_[var25 + 2] >= var12) {
                                ay_[var25 + 3] = 0;
                            }
                            var25 += 8;
                        }

                        ay_[var8 + 4] = var13;
                        ay_[var8 + 5] = var14;
                        ay_[var8 + 6] = var15;
                    }

                    ay_[var8] += var13 - 1 << 15;
                    ay_[var8 + 2] += var15 - 1 << 15;
                }
                var8 += 8;
            }
        }

        return ax_ - 1;
    }

    int d(int var1, int var2, int var3, int var4) {
        a0_[az_ << 2] = var1;
        a0_[(az_ << 2) + 1] = var2;
        a0_[(az_ << 2) + 2] = var3;
        a0_[(az_ << 2) + 3] = var4;
        ++az_;
        return az_ - 1;
    }

    void i(int var1) { a0_[(var1 << 2) + 3] = 0; }

    // 3D view.
    void c(Graphics& var1) {
        int var3 = j((ak_ & 15) * 205887 >> 3) >> 3;
        Graphics* var4 = &var1;
        bool var5 = am_;
        ++ak_;
        if (a4_ < 16) {
            if (al_) aj_->translatexi(0, -var3 * 20, 0);

            for (int var2 = 0; var2 < ax_; ++var2) {
                jbyte var6 = (jbyte)ay_[(var2 << 3) + 3];
                if (var6 != 0) {
                    aj_->pushMatrix();
                    aj_->translatexi(ay_[var2 << 3] * 20, ay_[(var2 << 3) + 1] * 20, ay_[(var2 << 3) + 2] * 20);
                    bool var7 = ay_[(var2 << 3) + 1] == 0;
                    bool var8 = var7;
                    if (var7) {
                        if (var6 == 2 && var3 > 0) {
                            var8 = false;
                        } else if (var6 == 5 && ay_[(var2 << 3) + 5] > 1) {
                            var8 = false;
                        }

                        if (!var8) aj_->translatexi(0, 1310720, 0);
                    }

                    if (var6 == 2 && !var8) {
                        aj_->scalexi(65536, (var7 ? 0 : 65536) + var3, 65536);
                    } else if (var6 == 5) {
                        aj_->scalexi(ay_[(var2 << 3) + 4] << 16,
                                     var8 ? 65536 : (ay_[(var2 << 3) + 5] << 16) - (var7 ? 65536 : 0),
                                     ay_[(var2 << 3) + 6] << 16);
                    } else if (ay_[(var2 << 3) + 1] < 65536 && !var8) {
                        aj_->translatexi(0, 1310720 - ay_[(var2 << 3) + 1] * 20, 0);
                        aj_->scalexi(65536, ay_[(var2 << 3) + 1], 65536);
                    }

                    int type = var6;  // PC port: block type, for the colour palettes
                    aj_->material(M3D::MAT_EDGE);
                    aj_->color4ub(0, 0, 0, -1);
                    var6 = a6_[var6 - 1];
                    if (var8) {
                        aj_->vertexPointerub(3, 0, bd_);
                        aj_->drawElementsub(4, 12, be_);
                        aj_->material(M3D::MAT_BLOCK - 1 + type);
                        aj_->color4ub(var6, var6, var6, -1);
                        aj_->vertexPointerub(3, 0, bb_);
                        aj_->drawElementsub(4, 6, bc_);
                    } else {
                        aj_->vertexPointerub(3, 0, a9_);
                        aj_->drawElementsub(4, 72, ba_);
                        aj_->material(M3D::MAT_BLOCK - 1 + type);
                        aj_->color4ub(var6, var6, var6, -1);
                        aj_->vertexPointerub(3, 0, a7_);
                        aj_->drawElementsub(4, 36, a8_);
                    }

                    aj_->popMatrix();
                }
            }

            aj_->color4ub(-1, -1, -1, -1);
            aj_->enable(3553);
            aj_->enableClientState(32888);
            aj_->material(M3D::MAT_ITEM);
            bool reveal = helpMode();  // PC port help: notes and items visible through walls
            if (reveal) aj_->disable(2929);

            for (int var10 = 0; var10 < az_; ++var10) {
                int var17 = a0_[(var10 << 2) + 3];
                if (var17 != 0) {
                    aj_->pushMatrix();
                    aj_->translatexi(a0_[var10 << 2] * 20, a0_[(var10 << 2) + 1] * 20, a0_[(var10 << 2) + 2] * 20);
                    aj_->rotatexi((ak_ & 31) * 45 << 14, 0, 65536, 0);
                    aj_->bindTexture(3553, a1_[(var17 >> 3) - 1]);
                    if (var17 == 24) {
                        aj_->translatexi(0, 655360, 0);
                        aj_->rotatexi((ak_ & 15) * 45 << 15, 0, 0, 65536);
                        aj_->vertexPointerub(3, 0, bi_);
                        aj_->texCoordPointerub(2, 0, bj_);
                        aj_->drawElementsub(4, 12, bk_);
                    } else {
                        aj_->vertexPointerub(3, 0, bf_);
                        aj_->texCoordPointerub(2, 0, bg_);
                        aj_->drawElementsub(4, 12, bh_);
                    }

                    aj_->popMatrix();
                }
            }

            if (reveal) aj_->enable(2929);
            aj_->material(M3D::MAT_GREY);
            aj_->disableClientState(32888);
            aj_->disable(3553);
            aj_->blit(var1, 0, 0, 96, 65);
            if (a2_ != -1) {
                for (int var11 = 0; var11 < 9; ++var11) {
                    int var28 = var11 % 3 - 1;
                    int var9 = var11 / 3 - 1;
                    int var18 = 40 + (var28 << 1) * (6 + (a2_ * (var9 == 0 ? 3 : 2) >> 1));
                    int var22 = 20 + var9 * (12 + (a2_ * (var28 == 0 ? 15 : 10) >> 3)) + (a2_ * a2_ >> 2);
                    if (var22 < 40) var4->drawPixels(at_[5], at_[16], 0, 16, var18, var22, 16, 14, 0, 1);
                }

                if (++a2_ == 20) a2_ = -1;
            }

            if (a3_ != -1) {
                for (int var12 = 0; var12 < 8; ++var12) {
                    bool var23 = var12 % 3 != 0;
                    int var19 = ((a3_ + var12) % 5 << 1) + (var23 ? 8 - (var12 * 5 & 7) : 0);
                    if (var19 < a3_ << 1 && var19 > (a3_ << 2) - 28) {
                        var4->drawPixels(at_[var23 ? 1 : 2], at_[var23 ? 12 : 13], 0, var23 ? 8 : 16, 26 + var12 * 5,
                                         48 - var19, var23 ? 8 : 16, var23 ? 8 : 16, 0, 1);
                    }

                    if (var12 == 3) {
                        a(var1, var4);
                        var5 = false;
                    }
                }
            }
        } else {
            var1.setColor(-1);
            var1.fillRect(0, 0, 96, 65);
        }

        if (a5_ != 0) {
            int var31 = a4_ > 16 ? 16 : a4_;
            var1.setColor(-1);
            var1.fillRect(0, 65 - a4_, 96, 65);

            for (int var13 = 0; var13 < 3; ++var13) {
                int var24;
                if (var13 == 2) {
                    var24 = var31 < 8 ? var31 << 1 : 16;
                } else if (var13 == 1) {
                    var24 = var31 < 12 ? var31 * 8 / 3 : 32;
                } else {
                    var24 = var31 * 3;
                }

                var4->drawPixels(at_[0], nullptr, 0, 16, var24 - 16, var13 == 0 ? -1 : 0, 16, 53, 0, 1);
                var4->drawPixels(at_[0], nullptr, 0, 16, 96 - var24, var13 == 0 ? -1 : 0, 16, 53, 8192, 1);
            }

            if (a5_ == 1) {
                for (int var14 = 0; var14 < 8; ++var14) {
                    int var25 = var14 * 17 % 80 + 4;
                    int var29 = (var14 * 29 + a4_ * 3) % (76 + (var14 << 1)) - 20;
                    int var20 = (a4_ + var14) % 12;
                    if (var20 > 6) var20 = 12 - var20;

                    if (var29 < 45 && var29 < a4_ * 3)
                        var4->drawPixels(at_[5 + var20], at_[16 + var20], 0, 16, var25, var29, 16, 14, 0, 1);
                }
            } else {
                for (int var15 = 0; var15 < 8; ++var15) {
                    int var21 = var15;
                    if (var15 == 2 || var15 == 4) var21 = 6 - var15;

                    int var26 = var21 * 17 % 80 + 4;
                    int var30 = (var21 * 29 + a4_ * 2) % (76 + (var21 << 1)) - 20;
                    if (var15 < 3) {
                        if (a4_ > 20 && var30 < a4_ * 2 - 40)
                            var30 = (a4_ + var21) * (a4_ + var21) * (a4_ + var21) % 3 + 63;

                        var4->drawPixels(at_[3], at_[14], 0, 24, var26, 65 - var30, 24, 26, 0, 1);
                    } else if (var30 < 53 && var30 < a4_ * 3) {
                        if (var26 < 38) {
                            var26 = (var26 - 4 >> 1) + 4;
                        } else {
                            var26 = 84 - (84 - var26 >> 1);
                        }

                        GameCanvas::a(var1, var26, var30, 25, 15);
                        var4->drawPixels(at_[4], at_[15], 0, 24, var26, var30 / 14 * 14, 24, 14, 0, 1);
                        var4->drawPixels(at_[4], at_[15], 0, 24, var26, (var30 / 14 + 1) * 14, 24, 14, 0, 1);
                    }

                    if (var15 == 2) {
                        a(var1, var4);
                        var5 = false;
                    }
                }
            }
        }

        if (var5) a(var1, var4);
        f();
    }

    // Munkiki's sprite.
    void a(Graphics& var1, Graphics* var2) {
        int var3 = 28 + av_;
        int var4 = 22 + aw_;
        int var5 = aw_ > 0 ? 2 + aw_ : 0;
        int var6 = var4 < 0 ? -var4 : 0;
        var5 += var6;
        if (var4 < 0) var4 = 0;

        if (40 - var5 >= 0) {
            if ((au_ & 64) == 0) {
                var2->drawPixels(ao_, ap_, (au_ & 63) * 40 * 40 + var6 * 40, 40, var3, var4, 40, 40 - var5,
                                 (au_ & -128) != 0 ? 8192 : 0, -1);
            } else {
                var2->drawPixels(ao_, ap_, 43200 + (au_ & 63) * 20 * 40 + var6 * 20, 20, var3, var4, 20, 40 - var5, 0, -1);
                var2->drawPixels(ao_, ap_, 43200 + (au_ & 63) * 20 * 40 + var6 * 20, 20, var3 + 20, var4, 20, 40 - var5,
                                 8192, -1);
            }

            GameCanvas::a(var1, 0, 0, 96, 65);
        }
    }

    // Fixed-point sine.
    static int j(int var0) {
        jbyte var1 = 1;
        if (var0 > 308830) {
            var0 = 411774 - var0;
            var1 = -1;
        } else if (var0 > 205887) {
            var0 -= 205887;
            var1 = -1;
        } else if (var0 > 102943) {
            var0 = 205887 - var0;
        }

        int var2 = (var0 >> 8) * (var0 >> 8);
        return var1 * ((1 * (var2 >> 8) - 10882 >> 8) * (var2 >> 8) + 65536 >> 8) * (var0 >> 8);
    }

    void a(bool var1) {
        bo_ = false;
        bp_ = -1;
        a(true, false);
        if (var1) {
            try {
                RecordStore::deleteRecordStore(L"KLP");
            } catch (JavaException&) {
            }

            bu_ = 3;
            bv_ = bw_ = 0;
            if (r_ > 25) bw_ = r_ - 25;
        } else {
            h();
        }

        g();
    }

    void g() {
        c();
        b5_ = b6_ = b7_ = b8_ = b9_ = 0;
        ca_ = 0;
        bx_ = 0;
        by_ = -1;
        aw_ = -64;
        cd_ = 0;
        cb_ = 17;
        ce_ = 15;
        ca_ = cf_[ce_].length();
    }

    bool h() {
        try {
            auto var1 = RecordStore::openRecordStore(L"KKM", false);
            Arr<jbyte> var2 = var1->getRecord(1);
            var1->closeRecordStore();
            ByteArrayInputStream var3(var2);
            bq_ = var3.read();
            bq_ |= var3.read() << 8;
            br_ = var3.read();
            bs_ = var3.read();
            bt_ = var3.read();
            bu_ = var3.read();
            bv_ = var3.read();
            bv_ |= var3.read() << 8;
            bw_ = var3.read();
            b((InputStream&)var3);
            var3.close();
            b1_ = (ci_ & 255) << 16;
            b2_ = (cj_ & 255) << 16;
            b3_ = (ck_ & 255) << 16;
            b4_ = (cl_ & 255) << 16;
            return true;
        } catch (JavaException&) {
            try {
                k(bt_);
                return true;
            } catch (JavaException&) {
                return false;
            }
        }
    }

    void i() {
        if (f_ != 5) {
            try {
                try {
                    RecordStore::deleteRecordStore(L"KKM");
                } catch (JavaException&) {
                }

                auto var1 = RecordStore::openRecordStore(L"KKM", true);
                ByteArrayOutputStream var2;
                var2.write(bq_ & 255);
                var2.write(bq_ >> 8 & 255);
                var2.write(br_ & 255);
                var2.write(bs_);
                var2.write(bt_);
                var2.write(bu_);
                var2.write(bv_ & 255);
                var2.write(bv_ >> 8 & 255);
                var2.write(bw_);
                cl_ = (jbyte)(b4_ >> 16);
                a(var2);
                var2.close();
                Arr<jbyte> var3 = var2.toByteArray();
                var1->addRecord(var3, 0, var3.length());
                var1->closeRecordStore();
            } catch (JavaException&) {
            }
        }
    }

    void k(int var1) {
        bt_ = var1;
        c2_ = false;

        try {
            auto var2 = RecordStore::openRecordStore(L"KLP", true);
            int var3 = var2->getNumRecords();

            for (int var4 = 0; var4 < var3; ++var4) {
                Arr<jbyte> var5 = var2->getRecord(var4 + 1);
                if (var5[0] == bt_) {
                    c2_ = true;
                    break;
                }
            }

            var2->closeRecordStore();
        } catch (JavaException&) {
        }

        l(bt_);
        b1_ = ci_ << 16;
        b2_ = cj_ << 16;
        b3_ = ck_ << 16;
        b4_ = cl_ << 16;
        bs_ = cr_;
        bq_ = 0;
        bx_ = 0;
        i();
        g();
    }

    // Player movement, camera and level physics; runs every tick while playing.
    void j() {
        k();
        if (by_ == -1) {
            aw_ += 8;
            if (aw_ >= 0) {
                aw_ = 0;
                by_ = 0;
            }
        }

        if (by_ == 1) {
            if (c_[10]) {
                by_ = 0;
                am_ = true;
                an_ = 0;
                f();
                c_[10] = false;
            } else {
                bool var1 = true;
                if (c_[6] && bz_ < 2949120) {
                    bz_ += 327680;
                } else if (c_[4] && bz_ > -2949120) {
                    bz_ -= 327680;
                }

                if (c_[8] && b0_ < 2949120) {
                    b0_ += 327680;
                } else if (c_[2] && b0_ > -2949120) {
                    b0_ -= 327680;
                } else {
                    var1 = false;
                }

                an_ = b0_;
                if (var1) f();
            }

            c_[5] = c_[0] = false;
        } else {
            an_ = 0;
        }

        if (bo_ && bp_ == -1) {
            for (int var12 = 0; var12 < c_.length(); ++var12)
                if (c_[var12]) bp_ = var12;
        }

        int var13 = b4_ >> 16;
        int var2 = (var13 & 1) == 1 ? 2 - var13 : 0;
        int var3 = (var13 & 1) == 0 ? var13 - 1 : 0;
        int var4 = b1_ + 32768 >> 16;
        int var5 = b2_ + 32768 >> 16;
        int var6 = b3_ + 32768 >> 16;
        bool var7 = false;

        for (int var8 = 0; var8 < 12; ++var8) var7 |= c_[var8] != 0;

        if (var7 && (cb_ & 64) != 0) ca_ = 0;

        if (ca_ == 0 && by_ == 0 && bx_ == 0) {
            int var9 = cb_;
            cb_ = 0;
            b5_ = b6_ = b7_ = b8_ = b9_ = 0;
            int var10 = b(var4, var5, var6);
            if (var10 == 8) {
                --bs_;
                if (bs_ == 0) {
                    b(8);
                    bx_ = 2;
                } else {
                    b(0);
                }
            } else if (var10 == 32) {
                c2_ = true;
                b(9);
                ++bu_;
            } else if (var10 == 16) {
                ++bw_;
                b(1);
                bx_ = var10;
            } else if (var10 == 24) {
                b(2);
                bx_ = var10;
            }

            a(var4, var5, var6);
            cb_ = e(var4, var5, var6);
            if ((cb_ & -128) == 0 && bx_ == 0) {
                if (c_[10]) {
                    by_ = 1;
                    am_ = false;
                    f();
                    bz_ = b0_ = 0;
                    c_[10] = false;
                } else if (c_[2]) {
                    cb_ = c(var4, var5, var6, var2, var3);
                } else if (c_[6]) {
                    cb_ = 6;
                } else if (c_[4]) {
                    cb_ = 7;
                } else if (c_[5]) {
                    jbyte var11 = a(var4 + var2, var5, var6 + var3, var2, var3);
                    if (var11 == 1) cb_ = 8;
                    if (var11 == 2) cb_ = 16;
                } else if (c_[0]) {
                    cb_ = 9;
                } else if (c_[8] && !m(var4 - var2 + (var6 - var3 << 4) + (var5 << 8))) {
                    if (ct_) {
                        cb_ = c(var4, var5, var6, -var2, -var3);
                    } else {
                        cb_ = 10;
                    }
                }
            }

            if (cb_ == 0) {
                ce_ = 0;
                b4_ = b4_ + 32768 & 196608;
                if (!ct_) {
                    b1_ = b1_ + 32768 & -65536;
                    b2_ = b2_ + 32768 & -65536;
                    b3_ = b3_ + 32768 & -65536;
                }
            } else if (cb_ == 1) {
                ++bq_;
                ce_ = 1;
                b7_ = 65536;
            } else if (cb_ == 2) {
                b(5);
                ++bq_;
                ce_ = 4;
                b7_ = 65536;
                b6_ = 65536;
            } else if (cb_ == 3) {
                b(5);
                b7_ = 131072;
                ++bq_;
                ce_ = 4;
            } else if (cb_ == 14) {
                ++bq_;
                ce_ = 4;
            } else if (cb_ == 15) {
                b(5);
                if (cv_ > 0) {
                    b8_ = e(cv_ - 1) - b1_;
                    b9_ = g(cv_ - 1) - b3_;
                    b6_ = 65536 + f(cv_ - 1) - b2_;
                } else {
                    b7_ = 131072;
                    b6_ = -1;
                }

                if (b6_ < 0 && cv_ > 0) {
                    int var14 = 65536 + f(cv_ - 1) - b2_;
                    if (var14 >= 0) {
                        b6_ = 65536 - (var14 & 65535);
                    } else {
                        b6_ = var14 & 65535;
                    }
                }

                ++bq_;
                ce_ = 4;
            } else if (cb_ == 4) {
                b(5);
                ++bq_;
                ce_ = 4;
                b7_ = 65536;
                b6_ = 131072;
            } else if (cb_ == 5) {
                b(5);
                ++bq_;
                ce_ = 4;
                b7_ = 131072;
                b6_ = 65536;
            } else if (cb_ == 6) {
                ce_ = 3;
                b5_ = 65536;
            } else if (cb_ == 7) {
                ce_ = 2;
                b5_ = -65536;
            } else if (cb_ == 8) {
                ++bq_;
                ce_ = 5;
                b7_ = 65536;
                b(4);
            } else if (cb_ == 16) {
                ++bq_;
                ce_ = 14;
                b7_ = 65536;
                b(4);
            } else if (cb_ == 9) {
                ++bq_;
                ce_ = 6;
            } else if (cb_ == 10) {
                ++bq_;
                ce_ = 13;
                b7_ = -65536;
            } else if (cb_ == -117) {
                ce_ = 12;
                b6_ = -98304;
            } else if (cb_ == -111) {
                if (var9 == -117) {
                    b6_ = -65536;
                    ce_ = 16;
                } else {
                    b6_ = -98304;
                    ce_ = 16;
                }
                b(11);
            } else if (cb_ == -115) {
                if (var9 != -115) b(7);
                ce_ = 8;
                b6_ = -65536;
            } else if (cb_ == -116) {
                if (var9 == -115) {
                    ce_ = 9;
                } else {
                    ce_ = 7;
                }
                b6_ = -65536;
            }

            if (cb_ != 0) {
                cc_ = 0;
                ca_ = cf_[ce_].length();
                if (b7_ != 0) {
                    b8_ = var2 * b7_;
                    b9_ = var3 * b7_;
                }

                b6_ /= ca_;
                b5_ /= ca_;
                b8_ /= ca_;
                b9_ /= ca_;
            } else if (cc_++ >= 40) {
                cc_ = 0;
                ce_ = 10;
                ca_ = cf_[ce_].length();
                cb_ = 82;
            }

            if (var9 != cb_) cd_ = 0;
        }

        if (ct_ && (cb_ == 6 || cb_ == 7 || cb_ == 0 || cb_ == 82 || cb_ == 9)) {
            b1_ = e(cu_ - 1);
            b2_ = 65536 + f(cu_ - 1);
            b3_ = g(cu_ - 1);
        }

        if (ca_ > 0) {
            if (cb_ == 14) {
                b8_ = e(cu_ - 1) - b1_;
                b6_ = 65536 + f(cu_ - 1) - b2_;
                b9_ = g(cu_ - 1) - b3_;
                if (b6_ < 0 && (b8_ == 0 && b9_ != 0 || b8_ != 0 && b9_ == 0)) b6_ = 0;

                b8_ /= ca_;
                b6_ /= ca_;
                b9_ /= ca_;
            }

            if (cb_ == 9 && ca_ == 2 && d(var4 + var2, var5, var6 + var3)) b(3);

            if (cb_ == -111) ++a3_;

            b1_ += b8_;
            b2_ += b6_;
            b3_ += b9_;
            if (b2_ < 65536) aw_ += -b6_ >> 11;

            b4_ = b4_ + b5_ + 262144 & 262143;
            --ca_;
            if (ca_ == 0) {
                b4_ = b4_ + 32768 & 196608;
                if (cb_ == -111) {
                    bx_ = 1;
                    ce_ = 0;
                }
            }
        }

        if (cd_ >= cf_[ce_].length()) cd_ = 0;

        au_ = cf_[ce_][cd_++];
        al_ = c(var4, var5 - 1, var6);
        aj_->translatexi(0, -32768, -(by_ != 1 ? 1310720 : 131072));
        if (by_ != 1) {
            aj_->rotatexi(1310720, 65536, 0, 0);
        } else {
            aj_->rotatexi(b0_, 65536, 0, 0);
            aj_->rotatexi(bz_, 0, 65536, 0);
            aj_->translatexi(0, 0, b0_ >> 3);
        }

        if (b2_ < 65536) b2_ = 65536;

        aj_->rotatexi(b4_ * 90, 0, 65536, 0);
        aj_->translatexi(-b1_ * 20, (-b2_ - 32768) * 20, -b3_ * 20);
    }

    // Bit stream reader / writer for levels and saves.
    int a(InputStream& var1, int var2) {
        int var3 = 0;
        for (int var4 = 0; var4 < var2; ++var4) {
            if (cw_ == 8) {
                cx_ = (jbyte)var1.read();
                cw_ = 0;
            }
            if ((cx_ & 1 << cw_) != 0) var3 |= 1 << var4;
            ++cw_;
        }
        return var3;
    }

    void a(OutputStream& var1, int var2, int var3) {
        for (int var4 = 0; var4 < var3; ++var4) {
            if (cw_ == 8) {
                var1.write(cx_);
                cx_ = 0;
                cw_ = 0;
            }
            cx_ = (jbyte)(cx_ | (var2 & 1) << cw_);
            var2 >>= 1;
            ++cw_;
        }
    }

    bool l(int var1) {
        try {
            ByteArrayInputStream var2(c3_);
            int var3;
            for (var3 = 0; var3 < cz_.length() && var1 != var2.read(); ++var3) var2.skip(cz_[var3] - 1);

            if (var3 == cz_.length()) {
                return false;
            } else {
                b((InputStream&)var2);
                var2.close();
                return true;
            }
        } catch (JavaException&) {
            return false;
        }
    }

    void a(OutputStream& var1) {
        bn_ = true;

        bool var7;
        do {
            var7 = false;
            for (int var2 = 0; var2 < c1_; ++var2)
                if (c0_[(var2 << 3) + 4] != 0) var7 = true;
            if (var7) j();
        } while (var7);

        for (int var15 = 0; var15 < c1_; ++var15) c0_[(var15 << 3) + 4] = 1;

        bn_ = false;
        cw_ = 0;
        cx_ = 0;
        a(var1, cl_, 2);
        a(var1, cs_, 16);

        for (int var16 = 0; var16 < 13; ++var16) {
            jshort var8 = 0;
            jbyte var9 = cy_[var16];

            for (int var6 = 0; var6 < 2048; ++var6)
                if ((cg_[var6] & var9) == var9) ++var8;

            if (var8 == 0) {
                a(var1, 0, 1);
            } else {
                a(var1, 1, 1);
                if ((480 & 1 << var16) != 0) {
                    bool var25 = false;
                    int var19 = 0;

                    for (int var24 = 0; !var25 && var19 < 8; ++var19) {
                        for (int var21 = 0; !var25 && var21 < 16; ++var21) {
                            for (int var18 = 0; !var25 && var18 < 16; ++var24) {
                                if ((cg_[var24] & var9) == var9) {
                                    if (ct_ && var9 == 40) ++var19;
                                    a(var1, var18, 4);
                                    a(var1, var19, 3);
                                    a(var1, var21, 4);
                                    var25 = true;
                                }
                                ++var18;
                            }
                        }
                    }
                } else {
                    for (int var4 = 0; var4 < 8; ++var4) {
                        bool var10 = false;
                        int var11 = 10000;
                        int var12 = 0;
                        int var13 = 10000;
                        int var14 = 0;

                        for (int var5 = 0; var5 < 16; ++var5) {
                            for (int var3 = 0; var3 < 16; ++var3) {
                                int var22 = var3 + (var5 << 4) + (var4 << 8);
                                if ((cg_[var22] & var9) == var9) {
                                    var10 = true;
                                    var11 = std::min(var11, var5);
                                    var12 = std::max(var12, var5);
                                    var13 = std::min(var13, var3);
                                    var14 = std::max(var14, var3);
                                }
                            }
                        }

                        if (!var10) {
                            a(var1, 0, 1);
                        } else {
                            a(var1, 1, 1);
                            a(var1, var13, 4);
                            a(var1, var14 - var13, 4);
                            a(var1, var11, 4);
                            a(var1, var12 - var11, 4);
                            if (var14 - var13 + (var12 - var11) >= 2) {
                                for (int var20 = var11; var20 <= var12; ++var20) {
                                    for (int var17 = var13; var17 <= var14; ++var17) {
                                        int var23 = var17 + (var20 << 4) + (var4 << 8);
                                        if ((cg_[var23] & var9) == var9) {
                                            a(var1, 1, 1);
                                        } else {
                                            a(var1, 0, 1);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        var1.write(cx_);
    }

    void a(int var1, int var2, int var3) {
        if (cm_ != var1 || co_ != var3 || cn_ != var2) {
            int var4 = cm_ + (cn_ << 8) + (co_ << 4);
            cg_[var4] &= -57;
            if (m(var4 + 256)) e(var4 + 256, var1, var2, var3);

            cm_ = (jbyte)var1;
            cn_ = (jbyte)var2;
            co_ = (jbyte)var3;
            int var10001 = cm_ + (cn_ << 8) + (co_ << 4);
            cg_[var10001] = (jbyte)(cg_[var10001] | 40);
        }
    }

    // Level parser.
    void b(InputStream& var1) {
        for (int var2 = 0; var2 < cg_.length(); ++var2) {
            cg_[var2] = 0;
            ch_[var2] = 0;
        }

        c0_ = nullptr;
        cp_ = 0;
        cq_ = 0;
        cr_ = 0;
        c1_ = 0;
        cw_ = 0;
        cx_ = 0;
        cx_ = (jbyte)var1.read();
        cl_ = (jbyte)a(var1, 2);
        cs_ = (jshort)a(var1, 16);

        for (int var16 = 0; var16 < 13; ++var16) {
            if (a(var1, 1) != 0) {
                jbyte var8 = cy_[var16];
                if ((480 & 1 << var16) != 0) {
                    int var17 = a(var1, 4);
                    int var19 = a(var1, 3);
                    int var21 = a(var1, 4);
                    if (!c2_ || var8 != 32) {
                        int var7 = var17 + (var19 << 8) + (var21 << 4);
                        cg_[var7] |= var8;
                        if (var8 == 40) {
                            cm_ = ci_ = (jbyte)var17;
                            cn_ = cj_ = (jbyte)var19;
                            co_ = ck_ = (jbyte)var21;
                        } else {
                            if ((var8 & 7) != 0) ++cp_;
                            if ((var8 & 56) != 0) ++cq_;
                        }
                    }
                } else {
                    for (int var4 = 0; var4 < 8; ++var4) {
                        if (a(var1, 1) != 0) {
                            int var9 = a(var1, 4);
                            int var10 = var9 + a(var1, 4);
                            int var11 = a(var1, 4);
                            int var12 = var11 + a(var1, 4);
                            int var13 = var4 << 8;
                            bool var14 = false;
                            if (var10 - var9 + (var12 - var11) < 2) var14 = true;

                            for (int var5 = var11; var5 <= var12; ++var5) {
                                int var15 = var13 + (var5 << 4);

                                for (int var3 = var9; var3 <= var10; ++var3) {
                                    if (var14 || a(var1, 1) == 1) {
                                        cg_[var15 + var3] |= var8;
                                        if ((var8 & 7) != 0) ++cp_;

                                        if ((var8 & 56) != 0) {
                                            ++cq_;
                                            if (var8 == 8) ++cr_;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        c0_ = Arr<int>(cp_ << 3);
        a(cp_, cq_);
        int var20 = 0;

        for (int var23 = 0; var20 < 8; ++var20) {
            for (int var22 = 0; var22 < 16; ++var22) {
                for (int var18 = 0; var18 < 16; ++var23) {
                    jbyte var6 = cg_[var23];
                    if ((var6 & 56) != 40) {
                        if ((var6 & 7) != 0) {
                            ch_[var23] = (jshort)(1 + c(var18 << 16, var20 << 16, var22 << 16, var6 & 7));
                        } else if ((var6 & 56) != 0) {
                            ch_[var23] = (jshort)(1 + d(var18 << 16, var20 << 16, var22 << 16, var6 & 56) | 4096);
                        }

                        if ((var6 & -64) == -64) {
                            int var24 = c1_ << 3;
                            c0_[var24] = ch_[var23];
                            c0_[var24 + 4] = 1;
                            c0_[var24 + 5] = var18;
                            c0_[var24 + 6] = var20;
                            c0_[var24 + 7] = var22;
                            ++c1_;
                        }
                    }
                    ++var18;
                }
            }
        }
    }

    int b(int var1, int var2, int var3) {
        int var4 = (var2 << 8) + (var3 << 4) + var1;
        int var5 = cg_[var4];
        var5 &= 56;
        if (var5 == 40) var5 = 0;

        if (var5 != 0) {
            if ((ch_[var4] & 4096) != 0) i((ch_[var4] & 2047) - 1);
            cg_[var4] &= -57;
            ch_[var4] = 0;
        }

        return var5;
    }

    bool c(int var1, int var2, int var3) {
        if (var1 >= 0 && var1 < 16 && var2 >= 0 && var2 < 8 && var3 >= 0 && var3 < 16) {
            return (cg_[(var2 << 8) + (var3 << 4) + var1] & 7) == 2;
        } else {
            return false;
        }
    }

    bool m(int var1) { return (jbyte)(cg_[var1] & 7) != 0; }

    jbyte a(int var1, int var2, int var3, int var4, int var5) {
        int var6 = var1 + (var3 << 4) + (var2 << 8);
        if (!m(var6)) {
            return 0;
        } else if ((cg_[var6] & 7) == 6) {
            return 0;
        } else if ((cg_[var6] & 7) == 5) {
            return 0;
        } else if ((ch_[var6] & 2048) != 0) {
            return 0;
        } else {
            int var7 = var4 + 16 * var5;
            if (m(var6 + var7)) {
                return 0;
            } else if ((cg_[var6 + var7] & 56) != 0) {
                return 0;
            } else if ((cg_[var6 + 256] & 56) != 0) {
                return 0;
            } else if (m(var6 + 256) && (cg_[var6 + 256] & 7) != 5 && (cg_[var6 + 256] & -64) != -64) {
                return 0;
            } else {
                cg_[var6 + var7] = (jbyte)(cg_[var6 + var7] | cg_[var6] & 127);
                ch_[var6 + var7] = (jshort)(ch_[var6] | 2048);
                jbyte var8 = 0;
                int var9 = c1_ << 3;
                c0_[var9++] = ch_[var6 + var7] & 2047;
                if ((cg_[var6] & 7) == 4) {
                    c0_[var9++] = var4 << 13;
                    c0_[var9++] = 0;
                    c0_[var9++] = var5 << 13;
                    c0_[var9++] = 8;
                    var8 = 2;
                } else {
                    c0_[var9++] = var4 << 12;
                    c0_[var9++] = 0;
                    c0_[var9++] = var5 << 12;
                    c0_[var9++] = 16;
                    var8 = 1;
                }

                c0_[var9++] = var1 + var4;
                c0_[var9++] = var2;
                c0_[var9] = var3 + var5;
                ++c1_;
                return var8;
            }
        }
    }

    void e(int var1, int var2, int var3, int var4) {
        int var5 = cg_[var1] & 7;
        if (var5 != 5 && var5 != 6 && (cg_[var1] & -64) != -64) b(var1, var2, var3, var4, 0);
    }

    void b(int var1, int var2, int var3, int var4, int var5) {
        int var6 = c1_ << 3;
        ++c1_;
        c0_[var6++] = ch_[var1] & 2047 | var5;
        c0_[var6++] = 0;
        c0_[var6++] = -16384;
        c0_[var6++] = 0;
        c0_[var6++] = 4;
        c0_[var6++] = var2;
        c0_[var6++] = var3;
        c0_[var6] = var4;
        cg_[var1 - 256] &= -128;
        cg_[var1 - 256] = (jbyte)(cg_[var1 - 256] | cg_[var1] & 127);
        ch_[var1 - 256] = (jshort)(ch_[var1] | 2048 | var5);
        ch_[var1 - 256] = (jshort)(ch_[var1] | 2048);
        cg_[var1] &= -128;
        ch_[var1] = 0;
    }

    bool d(int var1, int var2, int var3) {
        int var4 = var1 + (var3 << 4) + (var2 << 8);
        if ((cg_[var4] & 7) != 3) {
            return false;
        } else if ((ch_[var4] & -2048) == 2048) {
            return false;
        } else {
            int var5 = (ch_[var4] & 2047) - 1;
            ch_[var4] = 0;
            cg_[var4] &= -8;
            int var6 = cg_[var4] & 56;
            if (var6 != 0) {
                ch_[var4] = (jshort)(1 + d(var1 << 16, var2 << 16, var3 << 16, var6) | 4096);
            } else {
                for (int var7 = var2 + 1; var7 < 8; ++var7) {
                    var4 += 256;
                    if (m(var4)) {
                        e(var4, var1, var7 - 1, var3);
                    } else if ((cg_[var4] & 56) != 0) {
                        b(var4, var1, var7 - 1, var3, 4096);
                    }
                }
            }

            h(var5);
            return true;
        }
    }

    int e(int var1, int var2, int var3) {
        ct_ = false;
        if (var2 <= 0) {
            return -111;
        } else {
            int var4 = var1 + (var3 << 4) + (var2 - 1 << 8);
            if (!m(var4)) {
                if (var2 <= 1) {
                    return -111;
                } else if (var2 == 2 && !m(var4 - 256)) {
                    return -117;
                } else {
                    return var2 > 2 && !m(var4 - 256) ? -115 : -116;
                }
            } else {
                if ((cg_[var4] & -64) == -64) {
                    cu_ = ch_[var4] & 2047;
                    ct_ = true;
                }
                return 0;
            }
        }
    }

    int d(int var1, int var2, int var3, int var4, int var5) {
        int var6 = var1 + (var3 << 4) + (var2 << 8);
        int var7 = var4 + var5 * 16;
        int var8 = var6 + var7;
        int var9 = var6 + var7 + var7;
        if (var2 > 0 && (cg_[var6 - 256] & 7) == 2) {
            if (m(var8) && m(var8 + 256) && !m(var8 + 256 + 256)) {
                cv_ = var8 + 256;
                return 4;
            }

            if (m(var9) && !m(var8 - 256) && !m(var9 + 256)) {
                cv_ = var9;
                return 5;
            }
        }

        if (m(var8)) {
            if (!m(var8 + 256) && !m(var6 + 256)) {
                cv_ = var8;
                return 2;
            } else {
                cv_ = var6 - 256;
                return 0;
            }
        } else if (var2 <= 0) {
            cv_ = var8 - 256;
            return 1;
        } else if (m(var9)) {
            cv_ = var8 - 256;
            return 1;
        } else {
            while (var9 > 0 && !m(var9)) var9 -= 256;
            while (var8 > 0 && !m(var8)) var8 -= 256;

            if (var9 < 0 && var8 < 0) {
                cv_ = -1;
                return 1;
            } else {
                int var10 = var9 >> 8;
                int var11 = var8 >> 8;
                if (var11 >= var10) {
                    if (ct_ && (ch_[var8] & 2047) == (ch_[var6 - 256] & 2047)) {
                        cv_ = var9;
                        return 3;
                    } else {
                        cv_ = var8;
                        return 1;
                    }
                } else if (var2 > 1 && var10 == var2 - 1 && var11 == var2 - 2) {
                    cv_ = var8;
                    return 1;
                } else {
                    cv_ = var9;
                    return 3;
                }
            }
        }
    }

    int c(int var1, int var2, int var3, int var4, int var5) {
        int var6 = d(var1, var2, var3, var4, var5);
        bool var7 = ct_;
        ct_ = false;
        if (cv_ > 0 && (cg_[cv_] & -64) == -64) {
            ct_ = true;
            cu_ = ch_[cv_] & 2047;
            var6 = 14;
        }

        if (var7 && var6 != 14) {
            if (cv_ > 0) cv_ = ch_[cv_] & 2047;
            var6 = 15;
        }

        return var6;
    }

    // Moving blocks.
    void k() {
        for (int var1 = 0; var1 < c1_; ++var1) {
            int var6 = var1 << 3;
            int var7 = c0_[var6 + 1];
            int var8 = c0_[var6 + 2];
            int var9 = c0_[var6 + 3];
            int var10 = (c0_[var6] & 2047) - 1;
            if ((c0_[var6] & 4096) == 0) {
                b(var10, var7, var8, var9);
            } else {
                a(var10, var7, var8, var9);
            }

            c0_[var6 + 4]--;
            if (c0_[var6 + 4] == 0) {
                int var2 = c0_[var6 + 5];
                int var3 = c0_[var6 + 6];
                int var4 = c0_[var6 + 7];
                int var5 = var2 + (var4 << 4) + (var3 << 8);
                ch_[var5] &= -2049;
                bool var11 = true;
                if (var7 != 0) var7 = var7 > 0 ? 1 : -1;

                if (var8 != 0) {
                    if (var8 > 0) {
                        var8 = 1;
                    } else {
                        if (var8 == -16384) var11 = false;
                        var8 = -1;
                    }
                }

                if (var9 != 0) var9 = var9 > 0 ? 1 : -1;

                int var12 = var7 + var9 * 16 + var8 * 256;
                if (var11 && var12 != 0) {
                    ch_[var5 - var12] = 0;
                    cg_[var5 - var12] &= -128;
                }

                if (!bn_) {
                    if ((cg_[var5] & -64) == -64) {
                        int var35 = 0;
                        jbyte var14 = 0;
                        jbyte var15 = 0;
                        int var16 = 0;
                        if (cg_[var5 + 1] == -128) var35 |= 1;
                        if (cg_[var5 - 1] == -128) var35 |= 2;
                        if (cg_[var5 + 16] == -128) var35 |= 16;
                        if (cg_[var5 - 16] == -128) var35 |= 32;
                        if (cg_[var5 + 256] == -128 || cg_[var5 + 256] == -88) var35 |= 4;
                        if (var3 > 0 && cg_[var5 - 256] == -128) var35 |= 8;

                        if (var35 == 0) {
                            c0_[var6 + 1] = 0;
                            c0_[var6 + 2] = 0;
                            c0_[var6 + 3] = 0;
                            c0_[var6 + 4] = 1;
                        } else {
                            if (var7 == -1) var14 = 1;
                            if (var7 == 1) var14 = 2;
                            if (var8 == -1) var14 = 4;
                            if (var8 == 1) var14 = 8;
                            if (var9 == -1) var14 = 16;
                            if (var9 == 1) var14 = 32;

                            var15 = 3;
                            if (var8 != 0) var15 = 12;
                            if (var9 != 0) var15 = 48;

                            var9 = 0;
                            var8 = 0;
                            var7 = 0;
                            var35 &= ~var14;
                            if (var35 == 0) {
                                var16 = var14;
                            } else {
                                var16 = var35 & var15;
                                if (var16 == 0) var16 = var35 & ~var15;
                            }

                            if ((var16 & 1) != 0) {
                                var7 = 1;
                            } else if ((var16 & 2) != 0) {
                                var7 = -1;
                            } else if ((var16 & 16) != 0) {
                                var9 = 1;
                            } else if ((var16 & 32) != 0) {
                                var9 = -1;
                            } else if ((var16 & 4) != 0) {
                                var8 = 1;
                            } else if ((var16 & 8) != 0) {
                                var8 = -1;
                            }

                            var12 = var7 + var9 * 16 + var8 * 256;
                            if (var12 != 0) {
                                cg_[var5 + var12] = (jbyte)(cg_[var5 + var12] | cg_[var5] & 127);
                                ch_[var5 + var12] = (jshort)(ch_[var5] | 2048);
                                ch_[var5] = (jshort)(ch_[var5] | 2048);
                            }

                            ++var6;
                            c0_[var6++] = var7 << 13;
                            c0_[var6++] = var8 << 13;
                            c0_[var6++] = var9 << 13;
                            c0_[var6++] = 8;
                            c0_[var6++] = var2 + var7;
                            c0_[var6++] = var3 + var8;
                            c0_[var6] = var4 + var9;
                        }
                    } else if (var3 > 0 && (cg_[var2 + (var4 << 4) + (var3 - 1 << 8)] & 63) == 0) {
                        cg_[var5 - 256] = (jbyte)(cg_[var5 - 256] | cg_[var5] & 127);
                        cg_[var5] &= -128;
                        ch_[var5 - 256] = (jshort)(c0_[var6] | 2048);
                        ch_[var5] = 0;
                        ++var6;
                        c0_[var6++] = 0;
                        c0_[var6++] = -16384;
                        c0_[var6++] = 0;
                        c0_[var6++] = 4;
                        ++var6;
                        c0_[var6++]--;
                    } else if ((cg_[var5] & 7) == 4 && (var9 != 0 || var7 != 0) && !m(var5 + var12)) {
                        cg_[var5 + var12] = (jbyte)(cg_[var5 + var12] | cg_[var5] & 127);
                        ch_[var5 + var12] = (jshort)(c0_[var6] | 2048);
                        c0_[var6 + 4] = 8;
                        c0_[var6 + 5] += var7;
                        c0_[var6 + 7] += var9;
                    } else {
                        --c1_;
                        for (int var13 = var1; var13 < c1_; ++var13) arraycopy(c0_, var13 + 1 << 3, c0_, var13 << 3, 8);
                        --var1;
                    }
                }
            }
        }
    }
};

// ---- class c ----

GameCanvas::GameCanvas(KKM* var1) : a_(13), b_(var1) {}

void GameCanvas::paint(Graphics& var1) { b_->b(var1); }

void GameCanvas::a() {
    for (int var1 = 0; var1 < 13; ++var1)
        if (a_[var1]) b_->c_[var1] = false;
    repaint();
    serviceRepaints();
}

void GameCanvas::a(int var1, bool var2) {
    int var3 = -1;
    if (var1 == -7) {
        var3 = 12;
    } else if (var1 == 48) {
        var3 = 0;
    } else if (var1 == 49) {
        var3 = 1;
    } else if (var1 == 50) {
        var3 = 2;
    } else if (var1 == 51) {
        var3 = 3;
    } else if (var1 == 52) {
        var3 = 4;
    } else if (var1 != 53 && var1 != -6) {
        if (var1 == 54) {
            var3 = 6;
        } else if (var1 == 55) {
            var3 = 7;
        } else if (var1 == 56) {
            var3 = 8;
        } else if (var1 == 57) {
            var3 = 9;
        } else if (var1 == 42) {
            var3 = 11;
        } else if (var1 == 35) {
            var3 = 10;
        } else {
            var1 = getGameAction(var1);
            if (var1 == 1) {
                var3 = 2;
            } else if (var1 == 2) {
                var3 = 4;
            } else if (var1 == 5) {
                var3 = 6;
            } else if (var1 == 6) {
                var3 = 8;
            } else if (var1 == 8) {
                var3 = 5;
            }
        }
    } else {
        var3 = 5;
    }

    if (var3 != -1) {
        if (var2) b_->c_[var3] = true;
        a_[var3] = !var2;
    }
}

static KKM* g_game;

bool gameCanPause() {
    return g_game && g_game->g_==0 && g_game->f_==2 && g_game->n_==2 && Display::isCurrent(g_game->e_.get());
}
bool gameSound() { return g_game->ac_; }
bool gameLight() { return g_game->ad_; }
void gameToggleSetting(bool sound) {
    auto k = g_game;
    if (sound) {
        k->ac_ = !k->ac_;
        if (k->ac_) k->b(0);
        if (k->ae_) k->ae_->setSelectedIndex(k->ac_ ? 1 : 0, true);
    } else {
        k->ad_ = !k->ad_;
        setLights(0, k->ad_ ? 100 : 0);
        if (k->af_) k->af_->setSelectedIndex(k->ad_ ? 1 : 0, true);
    }
    k->l();
    if (k->g_ == 27 && k->ag_) k->ag_->redraw();
}

bool gameOnTitle() {
    return g_game && g_game->g_ == 0 && g_game->f_ == 0 && Display::isCurrent(g_game->e_.get());
}

MIDlet* createMIDlet() { return g_game = new KKM(); }

// PC port help mode: the castle grid is cg_[y << 8 | z << 4 | x]; low 3 bits = block type,
// bits 8..32 = item (8 note, 16 Secret Key, 24 Shortcut, 32 extra life; 40 marks the player start).
bool getHelpMap(HelpMap& m) {
    KKM* k = g_game;
    if (!k || !k->ai_ || k->g_ != 0 || (k->n_ != 2 && k->n_ != 3) || cg_ == nullptr) return false;
    m.items.clear();
    for (int z = 0; z < 16; z++)
        for (int x = 0; x < 16; x++) {
            m.top[z][x] = -1;
            m.topType[z][x] = 0;
            for (int y = 0; y < 8; y++) {
                int v = cg_[(y << 8) + (z << 4) + x];
                if (v & 7) {
                    m.top[z][x] = y;
                    m.topType[z][x] = v & 7;
                }

            }
        }
    // Use the same live list as the 3D renderer, including moving and collected objects.
    for(int i=0;i<k->az_;++i){
        int j=4*i,kind=k->a0_[j+3];
        if(kind>=8 && kind<=32)m.items.push_back({(k->a0_[j]+32768)>>16,(k->a0_[j+1]+32768)>>16,(k->a0_[j+2]+32768)>>16,kind});
    }
    m.px = k->b1_ + 32768 >> 16;
    m.py = k->b2_ + 32768 >> 16;
    m.pz = k->b3_ + 32768 >> 16;
    m.face = k->b4_ >> 16 & 3;
    m.notesLeft = k->bs_;
    return true;
}

// PC port, F6: the game reads its 27 strings once at startup (in a()); this repeats that part with the
// newly selected language, then rebuilds the menu on screen so the change shows at once.
void gameReloadTexts() {
    KKM* k = g_game;
    if (!k || k->b_ == nullptr) return;  // not loaded yet: startup will pick the language up
    String loc = systemLocale();
    InStream in = getResourceAsStream(L"/" + loc);
    if (in == nullptr && loc.length() > 2) in = getResourceAsStream(L"/" + substring(loc, 0, 2));
    if (in == nullptr) in = getResourceAsStream(L"/en");
    for (int i = 0; i < 27; ++i) k->b_[i] = readUTF(*in);
    if(k->g_==24 || k->g_==25 || k->g_==27){
        auto list=std::dynamic_pointer_cast<List>(k->d_->getCurrent());
        int selected=list?list->getSelectedIndex():-1;
        k->a(k->g_);
        if(auto next=std::dynamic_pointer_cast<List>(k->d_->getCurrent()))next->restoreSelection(selected);
    }
}

void gameStartLevel(int level){
    KKM* k=g_game;
    if(!k || k->b_==nullptr || level<1 || level>30)return;
    k->r_=level;
    k->l_=1;
    k->c((jbyte)2);
    k->b((jbyte)0);
}
