// Standalone test only. Drive the production XInput decoder with synthetic packets.
#include "../native/src/platform.cpp"
#include "../native/src/game.cpp"
#define CHECK(v) do { if(!(v)){printf("Failed line %d: %s\n",__LINE__,#v);return 1;} } while(0)
int main(int argc,char** argv){
    CHECK(argc==2 && !strncmp(argv[1],"qa\\pad-",7));
    CHECK(_putenv_s("APPDATA",argv[1])==0);
    g_hwnd=CreateWindowW(L"STATIC",L"Input test",WS_POPUP,0,0,960,512,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    CHECK(g_hwnd);
    loadSettings();
    g_padSlot=0;
    WORD prev=0;
    std::set<int> down;
    auto tap=[&](WORD mask,SHORT ly=0) {
        XINPUT_GAMEPAD pad{};
        pad.wButtons=mask;
        pad.sThumbLY=ly;
        handlePad(true,pad,down,prev);
        handlePad(true,{},down,prev);
    };
    constexpr WORD A=XINPUT_GAMEPAD_A, B=XINPUT_GAMEPAD_B, Y=XINPUT_GAMEPAD_Y, up=1, dn=2, left=4, right=8;
    constexpr WORD start=XINPUT_GAMEPAD_START, R3=XINPUT_GAMEPAD_RIGHT_THUMB;
    g_midlet=createMIDlet();
    g_replay=true; // silence startup audio
    g_midlet->startApp();
    g_replay=false;
    CHECK(gameOnTitle());
    tap(R3); CHECK(page==Page::Closed);
    for(int i=0;i<26;i++)tick();
    CHECK(menu.rows.size()==5 && menu.selected==0);
    tap(0,23000);tap(A);CHECK(page==Page::History && contents);
    tap(right);CHECK(article==6);tap(left);tap(A);CHECK(!contents);
    for(int i=0;i<(int)std::size(readings);i++){
        CHECK(article==i);
        tap(Y);CHECK(historyEs);
        tap(Y);tap(right);
    }
    CHECK(article==0);
    tap(B);CHECK(contents && page==Page::History);
    tap(B);CHECK(page==Page::Closed);
    tap(up);tap(A);CHECK(page==Page::Home);
    constexpr WORD LB=XINPUT_GAMEPAD_LEFT_SHOULDER, RB=XINPUT_GAMEPAD_RIGHT_SHOULDER;
    tap(A);CHECK(page==Page::Game);
    for(int i=0;i<4;i++)tap(right);
    CHECK(spanishUI() && menu.rows.back()==L"Historia del juego");
    CHECK(g_game->instruction(10).find(L"pulsa A")!=String::npos);
    g_padSlot=-1;
    CHECK(g_game->instruction(10).find(L"pulsa Intro")!=String::npos);
    g_padSlot=0;
    tap(dn);tap(A);CHECK(!gameSound());
    tap(dn);tap(A);CHECK(!g_modern);
    tap(B);tap(B);CHECK(page==Page::Closed && menu.rows.empty());
    tap(A);CHECK(page==Page::Home); // same Options row even on the classic LCD
    tap(A);tap(dn);tap(dn);tap(A);CHECK(g_modern);
    tap(dn);tap(A);CHECK(!g_keys);
    tap(RB);CHECK(page==Page::Video && row==0);
    tap(right);CHECK(g_frameStyle==1);
    tap(right);CHECK(g_frameStyle==2);
    tap(left);CHECK(g_frameStyle==1);
    tap(dn);tap(A);CHECK(g_mode==1);
    tap(dn);tap(A);CHECK(Lcd::res==4);
    tap(dn);tap(A);CHECK(g_palette==1);
    tap(dn);tap(A);CHECK(g_fullscreen);
    tap(A);CHECK(!g_fullscreen);
    tap(dn);tap(A);CHECK(!gameLight());
    tap(dn);tap(A);CHECK(!g_frameStyle && !g_mode && Lcd::res==1 && g_palette==0);
    tap(B);tap(dn);tap(A);CHECK(page==Page::Radar);
    tap(A);CHECK(g_help);
    tap(dn);tap(left);CHECK(!g_rotate);
    tap(dn);tap(A);CHECK(!g_reveal && !helpMode());
    tap(A);CHECK(helpMode());
    tap(B);tap(dn);tap(A);CHECK(page==Page::Progress);
    tap(dn);tap(A);CHECK(page==Page::Confirm && !row);
    tap(B);CHECK(page==Page::Progress && row==1);
    tap(up);tap(A);CHECK(page==Page::Levels);
    tap(left);CHECK(row==29);
    tap(up);CHECK(row==23);
    tap(dn);tap(right);CHECK(row==0);
    tap(B);CHECK(page==Page::Progress && !row);
    tap(RB);CHECK(page==Page::Controls && showPad);
    tap(A);CHECK(!showPad);
    tap(RB);CHECK(page==Page::History && historyEs);
    tap(LB);CHECK(page==Page::Controls);
    tap(B);tap(B);CHECK(page==Page::Closed && menu.selected==3);
    tap(start);CHECK(page==Page::Home);
    tap(R3);CHECK(page==Page::Closed);
    tap(dn);tap(dn);tap(A); // New game
    tap(R3);CHECK(page==Page::Home);
    auto before=g_frame;
    for(int i=0;i<70;i++)tick();
    CHECK(g_frame==before);
    tap(B);CHECK(page==Page::Closed);
    for(int i=0;i<4;i++){
        tap(A);
        for(int j=0;j<35;j++)tick();
    }
    CHECK(gameCanPause());
    HelpMap map{};
    CHECK(getHelpMap(map) && map.items.size()==2 && map.notesLeft==2);
    tap(start);tick();tick();
    CHECK(menu.rows.size()==4);
    tap(dn);tap(A);CHECK(page==Page::Home);
    tap(dn);tap(dn);tap(A);CHECK(page==Page::Radar);
    tap(A);CHECK(!g_help);
    tap(B);tap(B);CHECK(menu.selected==1);
    tap(B);CHECK(page==Page::Closed && menu.rows.empty() && gameCanPause());
    tap(R3);tap(dn);tap(dn);tap(dn);tap(A);tap(A);
    CHECK(page==Page::Levels);
    tap(left);tap(A);CHECK(page==Page::Closed && g_game->r_==30);
    gameStartLevel(15);
    auto advance=[](int steps){for(int i=0;i<steps;i++)tick();};
    advance(5);tap(A);advance(60);tap(A);advance(5);tap(A);advance(30);
    CHECK(gameCanPause() && g_game->bt_==15);
    for(char c:std::string("FFFFRBARARRFFRFRAFRA")){
        tap(c=='F'?up:c=='B'?dn:c=='R'?right:A);
        advance(32);
    }
    advance(340);
    printf("After lift: level %d, keys %d, state %d\n",g_game->bt_,g_game->bw_,g_game->n_);
    CHECK(g_game->bt_==16 && g_game->bw_==1);
    puts("XInput simulation OK: main, LCD, pause, categories, display, radar, levels, cancel reset, controls, history, resume");
}
