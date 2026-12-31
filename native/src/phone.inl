// Mobile Phone Museum front photograph, 800 x 1200. Both crops use the same
// glass opening. Keep the trim separate from the photo and from the LCD pixels.
namespace {
struct PhoneFrame {
    ULONG_PTR token{};
    HBITMAP image{},scaled{};
    int width{},height{},crop{};
    PhoneFrame(){
        HRSRC res=FindResourceW(nullptr,MAKEINTRESOURCEW(2),RT_RCDATA);
        if(!res)return;
        auto bytes=static_cast<const BYTE*>(LockResource(LoadResource(nullptr,res)));
        Gdiplus::GdiplusStartupInput init;
        if(!bytes || Gdiplus::GdiplusStartup(&token,&init,nullptr)!=Gdiplus::Ok)return;
        if(IStream* stream=SHCreateMemStream(bytes,SizeofResource(nullptr,res))){
            {
                Gdiplus::Bitmap photo(stream);
                if(photo.GetWidth()==800 && photo.GetHeight()==1200)
                    photo.GetHBITMAP(Gdiplus::Color(0xff000000|BEZEL),&image);
            }
            stream->Release();
        }
    }
    ~PhoneFrame(){
        if(scaled)DeleteObject(scaled);
        if(image)DeleteObject(image);
        if(token)Gdiplus::GdiplusShutdown(token);
    }
    void trim(HDC dc,int srcH)const{
        using namespace Gdiplus;
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.ScaleTransform(width/454.f,height/float(srcH));
        g.TranslateTransform(-173.f,-float(crop));
        // Follow the arched glass, including the shallow dip above the centre key.
        GraphicsPath glass;
        glass.AddBezier(258,337,352,328,448,328,542,337);
        glass.AddBezier(542,337,555,338,559,344,559,357);
        glass.AddBezier(559,357,560,415,559,483,556,542);
        glass.AddBezier(556,542,556,550,553,553,546,553);
        glass.AddBezier(546,553,478,553,430,551,416,554);
        glass.AddBezier(416,554,407,555,406,558,401,558);
        glass.AddBezier(401,558,396,558,393,555,385,554);
        glass.AddBezier(385,554,367,551,323,553,256,553);
        glass.AddBezier(256,553,249,553,246,550,246,542);
        glass.AddBezier(246,542,243,482,242,418,242,357);
        glass.AddBezier(242,357,242,344,246,338,258,337);
        glass.CloseFigure();
        auto vertical=[](ARGB a,ARGB b){
            return LinearGradientBrush(Point(400,326),Point(400,563),Color(a),Color(b));
        };
        // A soft edge covers the old colour fringe in the enlarged view.
        auto body=vertical(0xffe6e5e3,0xffeeedeb);
        Pen feather(&body,6.f);
        g.DrawPath(&feather,&glass);
        auto lip=vertical(0xfffdfdfb,0xffa4a8a8);
        Pen edge(&lip,3.2f);
        g.DrawPath(&edge,&glass);
        auto recess=vertical(0xff434e52,0xffa3aeac);
        Color shades[]={Color(0xff394347),Color(0xff667276),Color(0xff808d8e),Color(0xffa4aeac)};
        REAL stops[]={0.f,.10f,.62f,1.f};
        recess.SetInterpolationColors(shades,stops,4);
        g.FillPath(&recess,&glass);
        Pen seam(Color(0xff404b4e),1.2f);
        g.DrawPath(&seam,&glass);
        // Keep a narrow, continuous inner seal, with clearance for all 96 x 65 pixels.
        GraphicsPath seal;
        seal.AddArc(253,343,7,7,180,90);
        seal.AddArc(540,343,7,7,270,90);
        seal.AddArc(540,537,7,7,0,90);
        seal.AddArc(253,537,7,7,90,90);
        seal.CloseFigure();
        auto ledge=vertical(0xff30393b,0xffd0d6cf);
        Pen glint(&ledge,1.8f);
        g.DrawPath(&glint,&seal);
        SolidBrush dark(Color(0xff192323));
        g.FillPath(&dark,&seal);
    }
    bool prepare(HDC dc,int w,int h,int srcY,int srcH){
        if(!image)return false;
        if(scaled && w==width && h==height && crop==srcY)return true;
        if(scaled)DeleteObject(scaled);
        scaled=CreateCompatibleBitmap(dc,w,h);
        if(!scaled)return false;
        width=w;height=h;crop=srcY;
        HDC src=CreateCompatibleDC(dc),dst=CreateCompatibleDC(dc);
        auto prevSrc=SelectObject(src,image),prevDst=SelectObject(dst,scaled);
        SetStretchBltMode(dst,HALFTONE);
        SetBrushOrgEx(dst,0,0,nullptr);
        StretchBlt(dst,0,0,w,h,src,173,srcY,454,srcH,SRCCOPY);
        trim(dst,srcH);
        SelectObject(src,prevSrc);SelectObject(dst,prevDst);
        DeleteDC(src);DeleteDC(dst);
        return true;
    }
};
}

static int drawPhone(HDC dc,int cw,int ch,int& x,int& y,int& w,int& h){
    static PhoneFrame phone;
    if(cw<144 || ch<120)return x;
    const bool full=g_frameStyle==2;
    const int srcY=full?76:238,srcH=full?1048:422;
    const double scale=std::min(cw/454.,ch/double(srcH));
    auto px=[scale](int v){return (int)std::lround(v*scale);};
    if(!phone.prepare(dc,px(454),px(srcH),srcY,srcH))return x;
    int left=(cw-phone.width)/2,top=(ch-phone.height)/2;
    HDC src=CreateCompatibleDC(dc);
    auto old=SelectObject(src,phone.scaled);
    BitBlt(dc,left,top,phone.width,phone.height,src,0,0,SRCCOPY);
    SelectObject(src,old);
    DeleteDC(src);
    GdiFlush();
    w=px(288);
    h=px(195);
    x=(cw-w)/2;
    y=top+px(346-srcY);
    return left;
}