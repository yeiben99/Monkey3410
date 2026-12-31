using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.IO;

// Colour the original title at its native resolution. Only the launcher uses this palette.
static class Cover {
    const int Width=112, Height=107, Left=8, Top=22;
    static readonly byte[] pixels=ReadTitle();
    static readonly Bitmap art;
    static Cover(){art=Render();}
    static byte[] ReadTitle(){
        using(var reader=new BinaryReader(typeof(Cover).Assembly.GetManifestResourceStream("title.lcd"))){
            if(reader.ReadUInt16()!=96 || reader.ReadUInt16()!=65)throw new InvalidDataException();
            return reader.ReadBytes(65*12);
        }
    }
    static bool Ink(int x,int y){
        return x>=0 && x<96 && y>=0 && y<65 && (pixels[y*12+x/8]&(128>>(x%8)))!=0;
    }
    static Color C(int rgb){return Color.FromArgb(unchecked((int)0xff000000)|rgb);}
    static int Fade(int a,int b,int t,int range){
        t=Math.Min(range,Math.Max(0,t));
        int v=0;
        for(int s=0;s<=16;s+=8) v|=((((a>>s)&255)*(range-t)+((b>>s)&255)*t)/range)<<s;
        return v;
    }
    static int Sky(int y){
        if(y<18)return Fade(0x171635,0x443882,y,18);
        if(y<42)return Fade(0x443882,0xb95d99,y-18,24);
        if(y<66)return Fade(0xb95d99,0xffac78,y-42,24);
        return Fade(0xffac78,0xffdb94,y-66,21);
    }
    static bool Text(int x,int y){
        if(y<7 || y>29)return false;
        if(y<=9)return x>=44 && x<=76;
        if(y<=18)return x>=9 && x<=82;
        return x>=31 && x<=84;
    }
    // First interior pixel, measured from either side on rows 34–56 of the sprite.
    static readonly int[] fur={43,43,45,41,39,38,37,37,35,34,34,34,34,35,36,36,36,36,37,37,38,39,41};
    static int Title(int x,int y){
        int u=Math.Min(x,95-x);
        if(Ink(x,y)){
            if(y>=34 && y<=56 && u>=fur[y-34]){
                if((y>=44 && y<=46 && u>=41 && u<=43) || (y>=48 && y<=49 && u>=45) ||
                    (y>=50 && y<=54 && u>=40))
                    return 0x281830;
                return y>=48 ? 0x54243a : y>=42 ? 0x76303a : 0x943d32;
            }
            if(y>=32 && y<57 && u>=21 && u<26)return 0x512847;
            if(y>=31 && y<57 && u>=28 && u<=31)return 0x361f46;
            if(y>0 && y<32 && Text(x,y-1) && !Ink(x,y-1))return 0x852d44;
            return 0x17142f;
        }
        if((y<5 && u>=15 && u<=22 || y<5 && u>=35 && u<=41) || (y>=11 && y<=48 && u<3))
            return Sky(y+Top);
        if(Text(x,y)){
            if(Ink(x,y-1))return 0xfff8bd;
            if(Ink(x,y+1))return 0xff932d;
            return y<=18 ? Fade(0xffeb78,0xffb52c,y-10,7) : Fade(0xffe562,0xffb032,y-21,8);
        }
        if(y>=39 && y<=55 && u>=38){
            if(Ink(x,y-1) && y<=43)return 0xffecad;
            if(y>=48 && y<=50 && u<=41)return 0xf57754;
            return y>=54 ? 0xf59853 : 0xffbf70;
        }
        if(y>=44 && y<=46 && u>=35 && u<=37)return 0xef794e;
        if(y>=33 && y<=56 && u>=31){
            if(y<=35 && u<=39)return 0x8a75be;
            return Ink(x,y-1) ? 0xff9d46 : 0xce5431;
        }
        if(y>=57){
            if(y>=62)return y==62 ? 0xffcd86 : 0xc36a49;
            if(u<29)return y==58 ? 0x958bcc : 0x554580;
            return u>38 ? 0xffbe70 : 0xe77839;
        }
        if(y>=31 && u>=22){
            if(u<26)return 0xffac49;
            return u==26 ? 0xffe590 : 0xd17748;
        }
        // Layered stone courses on the towers. The original gaps form the mortar.
        int tone=(u/7+y/5)%3;
        if(Ink(x,y-1))return y<=2 ? 0xf4bae4 : 0xb99cde;
        if(Ink(x,y+1))return 0x463674;
        if(Ink(x-1,y))return 0x958acb;
        return tone==0 ? 0x7061a8 : tone==1 ? 0x65549a : 0x7c6bb6;
    }
    static Bitmap Render(){
        var b=new Bitmap(Width,Height);
        var rng=new Random(3410);
        using(var g=Graphics.FromImage(b)){
            for(int y=0;y<Height;y++)using(var brush=new SolidBrush(C(Sky(y))))g.FillRectangle(brush,0,y,Width,1);
            for(int i=0;i<53;i++){
                int x=rng.Next(1,Width-1),y=rng.Next(1,Top-1);
                b.SetPixel(x,y,C(i%4==0 ? 0xffde9c : 0x978bd3));
            }
            foreach(var p in new[]{new Point(12,13),new Point(36,7),new Point(73,15),new Point(103,6)}){
                g.FillRectangle(Brushes.PeachPuff,p.X-1,p.Y,3,1);
                g.FillRectangle(Brushes.PeachPuff,p.X,p.Y-1,1,3);
                b.SetPixel(p.X,p.Y,Color.White);
            }
            for(int i=0;i<35;i++){
                int y=rng.Next(27,79);
                using(var brush=new SolidBrush(C(Fade(Sky(y),0xffcfb2,1,3))))
                    g.FillRectangle(brush,i%2==0 ? rng.Next(-6,4) : rng.Next(99,109),y,rng.Next(4,17),rng.Next(1,3));
            }
        }
        for(int y=0;y<65;y++)for(int x=0;x<96;x++)b.SetPixel(x+Left,y+Top,C(Title(x,y)));
        // A broken reflection fills the landscape below the last row of the castle.
        int shore=Top+65;
        for(int y=shore;y<Height;y++){
            int d=y-shore, offset=0;
            for(int x=0;x<Width;x++){
                if(rng.Next(6)==0)offset=rng.Next(-1-d/3,2+d/3);
                int sx=Math.Max(0,Math.Min(Width-1,x+offset));
                int tint=b.GetPixel(sx,shore-1-d).ToArgb();
                if(d%4==2)tint=0x59478c;
                b.SetPixel(x,y,C(Fade(tint,0x17162e,d+7,27)));
            }
        }
        using(var g=Graphics.FromImage(b)){
            for(int i=0;i<34;i++){
                int x=rng.Next(Width),y=rng.Next(shore+1,Height-1);
                int tone=(x<12 || x>99) ? 0xffb276 : (x>35 && x<77) ? 0xe78860 : 0xba96ff;
                using(var brush=new SolidBrush(C(Fade(tone,0x231b46,y-shore+4,26))))
                    g.FillRectangle(brush,x,y,rng.Next(1,7),1);
            }
        }
        return b;
    }
    public static void Paint(Graphics g,float scale){
        var state=g.Save();
        g.InterpolationMode=InterpolationMode.NearestNeighbor;
        g.PixelOffsetMode=PixelOffsetMode.Half;
        g.DrawImage(art,new Rectangle(0,0,(int)Math.Round(528*scale),(int)Math.Round(506*scale)),0,0,Width,Height,GraphicsUnit.Pixel);
        g.Restore(state);
    }
}