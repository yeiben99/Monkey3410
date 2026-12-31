// Shared options for both menu styles. The underlying game waits until this closes.
namespace {
int row=0, homeRow=0, article=0;
bool contents=true, historyEs=false, directPage=false, showPad=false;
constexpr Page categories[]={Page::Game,Page::Video,Page::Radar,Page::Progress,Page::Controls,Page::History};
constexpr int categoryCount=(int)std::size(categories);
const wchar_t* categoryName(Page p){
    switch(p){
        case Page::Video:return tr(L"Display",L"Pantalla");
        case Page::Game:return tr(L"Game & sound",L"Juego y sonido");
        case Page::Radar:return tr(L"Item radar",L"Radar de objetos");
        case Page::Progress:return tr(L"Progress",L"Partida");
        case Page::Controls:return tr(L"Controls",L"Controles");
        default:return tr(L"Game history",L"Historia del juego");
    }
}
const wchar_t* yes(bool value){return value?tr(L"On",L"Sí"):tr(L"Off",L"No");}
struct Entry { String label,value; };
using Entries=std::vector<Entry>;
Entries entries(Page p){
    const wchar_t* frames[]={tr(L"Off",L"No"),tr(L"3410 · Zoom",L"3410 · Ampliado"),tr(L"3410 · Full",L"3410 · Completo")};
    const wchar_t* sizes[]={tr(L"Whole pixels",L"Escala entera"),tr(L"LCD grid",L"Cuadrícula LCD"),tr(L"Fit window",L"Ajustar a la ventana")};
    switch(p){
        case Page::Game:return {
            {tr(L"Language",L"Idioma"),LANGUAGE_NAMES[g_language]},
            {tr(L"Sound",L"Sonido"),yes(gameSound())},
            {tr(L"Menus",L"Menús"),g_modern?tr(L"Enhanced",L"Mejorados"):L"LCD"},
            {tr(L"Button hints",L"Guía de botones"),yes(g_keys)}};
        case Page::Video:return {
            {tr(L"Phone frame",L"Marco del móvil"),frames[g_frameStyle]},
            {tr(L"Scaling",L"Escalado"),sizes[g_mode]},
            {tr(L"Resolution",L"Resolución"),Lcd::res>1?L"HD":L"96 × 65"},
            {tr(L"3D colours",L"Paleta de colores"),paletteName()},
            {tr(L"Fullscreen",L"Pantalla completa"),yes(g_fullscreen)},
            {tr(L"Backlight",L"Luz de fondo"),yes(gameLight())},
            {tr(L"Restore graphics",L"Restaurar gráficos"),L"↺"}};
        case Page::Radar:return {
            {tr(L"Show radar",L"Mostrar radar"),yes(g_help)},
            {tr(L"Orientation",L"Orientación"),g_rotate?tr(L"Follow player",L"Seguir al jugador"):tr(L"North up",L"Norte arriba")},
            {tr(L"See through walls",L"Objetos tras muros"),yes(g_reveal)}};
        case Page::Progress:return {
            {tr(L"Level select",L"Elegir nivel"),L"01 – 30   ›"},
            {tr(L"Reset progress",L"Borrar progreso"),L"…"}};
        case Page::Confirm:return {
            {tr(L"Cancel",L"Cancelar"),L""},
            {tr(L"Erase saves, scores and settings",L"Borrar partidas, récords y ajustes"),L""}};
        case Page::History:return {{tr(L"Contents",L"Ver índice"),tr(L"12 pages  ›",L"12 páginas  ›")}};
        case Page::Controls:return {
            {tr(L"Walk / turn",L"Caminar / girar"),showPad?tr(L"D-pad / stick",L"Cruceta / stick"):L"↑ ↓   /   ← →"},
            {tr(L"Select / push",L"Elegir / empujar"),showPad?L"A":L"Enter"},
            {tr(L"Back",L"Volver"),showPad?L"B":L"Esc"},
            {tr(L"Hit",L"Golpear"),showPad?L"X":L"Z"},
            {tr(L"Look",L"Mirar"),showPad?L"Y":L"C"},
            {tr(L"Pause",L"Pausa"),showPad?L"Start":L"P"},
            {tr(L"Options",L"Opciones"),showPad?tr(L"R3 · Click right stick",L"R3 · Pulsa el stick derecho"):L"Tab"},
            {tr(L"Fullscreen",L"Pantalla completa"),showPad?L"View":L"F11"}};
        default:return {};
    }
}
void redrawUI(){g_osd.clear();InvalidateRect(g_hwnd,nullptr,FALSE);}
void closeOptions(){page=Page::Closed;directPage=false;redrawUI();}
void changeMenus(){
    g_modern=!g_modern;
    saveSettings();
    gameReloadTexts();
    if(auto d=g_display.current)d->redraw();
}
void changeFrame(int direction){
    g_frameStyle=(g_frameStyle+3+direction)%3;
    saveSettings();
    redrawUI();
}
void changeCategory(int delta){
    homeRow=(homeRow+categoryCount+delta)%categoryCount;
    if(page!=Page::Home || delta==0)page=categories[homeRow];
    row=article=0;
    directPage=false;
    contents=true;
    historyEs=spanishUI();
    showPad=g_padSlot>=0;
    redrawUI();
}
void backPage(){
    if(page==Page::History && !contents){contents=true;redrawUI();return;}
    if(page==Page::Home || directPage){closeOptions();return;}
    if(page==Page::Confirm || page==Page::Levels){
        row=page==Page::Confirm?1:0;
        page=Page::Progress;
    }else{page=Page::Home;row=0;}
    redrawUI();
}
void openDirect(Page target){
    if(g_replay || gameOnTitle())return;
    if(page!=Page::Closed){closeOptions();return;}
    page=target;
    directPage=target!=Page::Home;
    row=homeRow=article=0;
    for(int i=0;i<categoryCount;i++)if(target==categories[i])homeRow=i;
    contents=true;
    historyEs=spanishUI();
    showPad=g_padSlot>=0;
    redrawUI();
}
}

void openOptions(bool history){openDirect(history?Page::History:Page::Home);}

static void optionKey(int code){
    bool accept=code==-5 || code=='5';
    if(code==-7){backPage();return;}
    if(code=='*'){closeOptions();return;}
    int vertical=code==-1||code=='2'?-1:code==-2||code=='8'?1:0;
    int side=code==-3||code=='4'?-1:code==-4||code=='6'?1:0;
    if(page==Page::History){
        if(code=='#')historyEs=!historyEs;
        int n=(int)std::size(readings);
        if(contents){
            if(accept)contents=false;
            else article=(article+n+vertical+side*(n/2))%n;
        }else article=(article+n+vertical+side+(accept?1:0))%n;
    }else if(page==Page::Home){
        if(vertical)changeCategory(vertical);
        else if(accept || side>0)changeCategory(0);
    }else if(page==Page::Controls){
        if(accept || side)showPad=!showPad;
    }else if(page==Page::Levels){
        row=(row+30+vertical*6+side)%30;
        if(accept){
            int level=row+1;
            closeOptions();
            try{gameStartLevel(level);}catch(JavaException&){}
        }
    }else if(vertical){
        int count=(int)entries(page).size();
        row=(row+count+vertical)%count;
    }else if(accept || side){
        int dir=side?side:1;
        switch(page){
            case Page::Video:
                switch(row){
                    case 0:changeFrame(dir);break;
                    case 1:g_mode=(g_mode+3+dir)%3;break;
                    case 2:toggleHD();break;
                    case 3:g_palette=(g_palette+PALETTE_COUNT+dir)%PALETTE_COUNT;break;
                    case 4:toggleFullscreen();break;
                    case 5:gameToggleSetting(false);break;
                    case 6:if(accept)resetGraphics();break;
                }
                saveSettings();
                break;
            case Page::Game:
                switch(row){
                    case 0:cycleLanguage(dir);break;
                    case 1:gameToggleSetting(true);break;
                    case 2:changeMenus();break;
                    case 3:toggleKeys();break;
                }
                break;
            case Page::Radar:
                if(!row)toggleHelp();
                if(row==1)g_rotate=!g_rotate;
                if(row==2)g_reveal=!g_reveal;
                saveSettings();
                break;
            case Page::Progress:
                if(accept || side>0){page=row?Page::Confirm:Page::Levels;row=0;}
                break;
            case Page::Confirm:
                if(accept){if(!row)backPage();else factoryReset();}
                break;
            default:break;
        }
    }
    redrawUI();
}

static void drawOptions(HDC dc,int cw,int ch){
    if(cw<100 || ch<100)return;
    constexpr COLORREF bg=RGB(20,28,24),panel=RGB(29,42,33),tile=RGB(43,60,46),
        paper=RGB(243,247,226),accent=RGB(190,222,113),muted=RGB(168,195,161);
    int saved=SaveDC(dc);
    SetBkMode(dc,TRANSPARENT);
    auto box=[&](int x,int y,int w,int h,COLORREF color){
        RECT r{x,y,x+w,y+h};
        SetDCBrushColor(dc,color);
        FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));
    };
    auto label=[&](const String& s,int x,int y,int width,int h,int size,bool bold,COLORREF c,UINT flags=DT_LEFT){
        if(width<=0 || h<=0)return;
        RECT rect{x,y,x+width,y+h};
        bool wrap=flags&DT_WORDBREAK;
        UINT style=flags|DT_NOPREFIX|(wrap?0:DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
        SetTextColor(dc,c);
        for(;;--size){
            HFONT font=uiFont(std::max(7,size),bold);
            auto old=SelectObject(dc,font);
            RECT measure=rect;
            DrawTextW(dc,s.c_str(),-1,&measure,(style&~DT_END_ELLIPSIS)|DT_CALCRECT);
            bool fits=size<=8 || (measure.right<=rect.right && measure.bottom<=rect.bottom);
            if(fits)DrawTextW(dc,s.c_str(),-1,&rect,style);
            SelectObject(dc,old);
            DeleteObject(font);
            if(fits)break;
        }
    };
    int h=std::min(ch,cw*4/5),w=std::min(cw,h*19/10);
    int x=(cw-w)/2,y=(ch-h)/2,p=h/17,u=h/24;
    bool pad=g_padSlot>=0;
    box(0,0,cw,ch,bg);
    box(x,y,w,h,panel);
    int left=x+p,width=w-2*p;
    bool reading=page==Page::History;
    bool grid=page==Page::Levels, confirm=page==Page::Confirm;
    String title=tr(L"Options",L"Opciones");
    if(grid)title=tr(L"Level select",L"Elegir nivel");
    if(confirm)title=tr(L"Erase progress and exit?",L"¿Borrar el progreso y salir?");
    if(reading){
        auto& section=chapters[article/perChapter];
        title=contents?(historyEs?L"Historia del juego":L"Game history"):(historyEs?section.es:section.en);
    }
    int count=(int)std::size(readings);
    label(title,left,y+h/30,width*3/4,h/10,h/15,true,paper);
    String marker=reading?(contents?(historyEs?L"Índice":L"Contents"):std::to_wstring(article+1)+L"   /   "+std::to_wstring(count)):
        grid?tr(L"New game",L"Nueva partida"):confirm?L"":
        page==Page::Controls?(showPad?tr(L"Controller",L"Mando"):tr(L"Keyboard",L"Teclado")):
        pad?tr(L"LB   /   RB     Category",L"LB   /   RB     Categoría"):L"";
    label(marker,left+width*3/4,y+h/30,width/4,h/10,h/30,true,accent,DT_RIGHT);
    box(left,y+h/6,width,2,tile);
    box(left,y+h/6,reading && !contents?width*(article+1)/count:2*p,2,accent);
    int top=y+h/5;
    String hint=pad?tr(L"↑ ↓   Move      A   Select      B   Back",L"↑ ↓   Mover      A   Elegir      B   Volver"):
        tr(L"↑ ↓   Move      Enter   Select      Esc   Back",L"↑ ↓   Mover      Intro   Elegir      Esc   Volver");
    if(page==Page::Video || page==Page::Game || page==Page::Radar)
        hint=pad?tr(L"↑ ↓   Move      ← →   Change      A   Select      B   Back",L"↑ ↓   Mover      ← →   Cambiar      A   Elegir      B   Volver"):
            tr(L"↑ ↓   Move      ← →   Change      Enter   Select      Esc   Back",L"↑ ↓   Mover      ← →   Cambiar      Intro   Elegir      Esc   Volver");
    if(reading){
        auto local=[&](int i)->const ArticleText&{return historyEs?readings[i].es:readings[i].en;};
        String language=pad?L"Y   ":L"C   ";
        language+=historyEs?L"English":L"Español";
        if(contents){
            int col=(width-u)/2,step=h*65/100/8;
            for(int i=0;i<count;++i){
                int group=i/perChapter,xx=left+(group/2)*(col+u);
                int yy=top+(group%2)*4*step;
                if(i%perChapter==0)
                    label(historyEs?chapters[group].es:chapters[group].en,xx,yy,col,step,h/26,true,accent);
                yy+=(1+i%perChapter)*step;
                bool on=article==i;
                box(xx,yy,col,step-step/10,on?accent:tile);
                label((i<9?L"0":L"")+std::to_wstring(i+1),xx+u/2,yy,u*2,step-step/10,h/30,true,on?bg:muted);
                label(local(i).heading,xx+u*2,yy,col-u*5/2,step-step/10,h/27,on,on?bg:paper);
            }
            hint=historyEs?(pad?L"Cruceta   Elegir      A   Leer      ":L"↑ ↓ ← →   Elegir      Intro   Leer      "):
                           (pad?L"D-pad   Select      A   Read      ":L"↑ ↓ ← →   Select      Enter   Read      ");
            hint+=language+(historyEs?(pad?L"      B   Volver":L"      Esc   Volver"):(pad?L"      B   Back":L"      Esc   Back"));
        }else{
            const auto& a=local(article);
            label(a.when,left,top,width,h/18,h/28,true,accent);
            label(a.heading,left,top+h/18,width,h/11,h/17,true,paper);
            // Fit both paragraphs at the same size, including on narrow windows.
            int bodyY=top+h/6,limit=top+h*57/100;
            int fs=h/23,firstH=0,secondH=0;
            for(;;--fs){
                auto font=uiFont(std::max(fs,8),false);
                auto old=SelectObject(dc,font);
                auto measure=[&](const wchar_t* text){
                    RECT r{0,0,width,0};
                    DrawTextW(dc,text,-1,&r,DT_NOPREFIX|DT_WORDBREAK|DT_CALCRECT);
                    return r.bottom;
                };
                firstH=measure(a.first);secondH=measure(a.second);
                SelectObject(dc,old);DeleteObject(font);
                if(bodyY+firstH+secondH+fs*2/3<=limit || fs<=8)break;
            }
            label(a.first,left,bodyY,width,firstH,fs,false,paper,DT_WORDBREAK);
            label(a.second,left,bodyY+firstH+fs*2/3,width,secondH,fs,false,paper,DT_WORDBREAK);
            label(String(historyEs?L"Fuentes  ·  ":L"Sources  ·  ")+a.source,left,limit,width,h/14,h/32,false,muted);
            hint=historyEs?L"← →   Cambiar de página      ":L"← →   Turn page      ";
            hint+=language+(historyEs?(pad?L"      B   Índice":L"      Esc   Índice"):(pad?L"      B   Contents":L"      Esc   Contents"));
        }
    }else if(grid){
        int step=h/10, col=width/6;
        for(int i=0;i<30;++i){
            int xx=left+(i%6)*col,yy=top+(i/6)*step;
            box(xx,yy,col-step/10,step-step/10,row==i?accent:tile);
            String n=(i<9?L"0":L"")+std::to_wstring(i+1);
            label(n,xx,yy,col-step/10,step-step/10,u,true,row==i?bg:i>=25?accent:paper,DT_CENTER);
        }
        label(tr(L"Choosing a castle starts a new game. Castles 26–30 are secret.",
                 L"Elegir un castillo inicia una partida nueva. Los castillos 26–30 son secretos."),
              left,top+step*5,width,h/8,h/27,false,muted,DT_WORDBREAK);
        hint=pad?tr(L"D-pad   Move      A   Start      B   Back",L"Cruceta   Mover      A   Jugar      B   Volver"):
            tr(L"↑ ↓ ← →   Move      Enter   Start      Esc   Back",L"↑ ↓ ← →   Mover      Intro   Jugar      Esc   Volver");
    }else{
        bool home=page==Page::Home;
        Page shown=home?categories[homeRow]:page;
        int inset=h/40;
        if(!confirm){
            int nav=width*33/100, step=h*65/100/categoryCount;
            for(int i=0;i<categoryCount;i++){
                bool on=i==homeRow;
                int yy=top+i*step;
                if(on){
                    box(left,yy,nav,step-inset/2,home?accent:tile);
                    box(left,yy,inset/3,step-inset/2,accent);
                }
                label(categoryName(categories[i]),left+inset,yy,nav-2*inset,step-inset/2,u,on,on?(home?bg:accent):paper);
            }
            left+=nav+2*inset;
            width-=nav+2*inset;
        }
        auto rows=entries(shown);
        int step=std::min(h/10,h*65/100/(int)rows.size());
        for(int i=0;i<(int)rows.size();++i){
            bool on=!home && i==row && shown!=Page::Controls;
            int yy=top+i*step,ht=step-step/10;
            box(left,yy,width,ht,on?accent:tile);
            int split=rows[i].value.empty()?width:width*54/100;
            label(rows[i].label,left+inset,yy,split-2*inset,ht,h/26,on,on?bg:paper);
            String value=rows[i].value;
            if(on && (page==Page::Radar || page==Page::Game || (page==Page::Video && i!=6)))
                value=L"‹  "+value+L"  ›";
            label(value,left+split,yy,width-split-inset,ht,h/27,true,on?bg:muted,DT_RIGHT);
        }
        const wchar_t* note=nullptr;
        if(confirm)note=tr(L"All saves, scores, unlocked castles and settings will be erased. This also affects the earlier Windows port.",
                          L"Se borrarán las partidas, los récords, los castillos desbloqueados y los ajustes. Esto también afecta al port anterior.");
        if(shown==Page::Progress)note=tr(L"Start a new game in any castle or manage your saved progress.",
                                         L"Empieza una partida en cualquier castillo o gestiona los datos guardados.");
        if(shown==Page::Radar)note=tr(L"The arrow shows your position and direction. The radar counts the items left in the castle.",
                                      L"La flecha indica tu posición y hacia dónde miras. El radar cuenta los objetos que quedan en el castillo.");
        if(shown==Page::History)note=tr(L"From the Nokia 3410 to the recovery of the original game. Includes credits and sources.",
                                       L"Conoce a los autores, descubre cómo funcionaban los gráficos en 3D y sigue la pista de las copias recuperadas.");
        if(shown==Page::Game)note=tr(L"Open Options from the main menu or the pause menu.",
                                    L"Puedes abrir Opciones desde el menú principal y desde la pausa.");
        if(note)label(note,left,top+(int)rows.size()*step+inset,width,h*63/100-(int)rows.size()*step-inset,h/28,false,muted,DT_WORDBREAK);
        if(page==Page::Controls)hint=pad?tr(L"A   Switch layout      B   Back",L"A   Cambiar guía      B   Volver"):
              tr(L"Enter   Switch layout      Esc   Back",L"Intro   Cambiar guía      Esc   Volver");
        left=x+p;width=w-2*p;
    }
    box(left,y+h*87/100,width,1,tile);
    label(hint,left,y+h*89/100,width,h/12,h/28,true,muted);
    RestoreDC(dc,saved);
}