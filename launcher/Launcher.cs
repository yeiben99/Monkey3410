using System;
using System.IO;
using System.Diagnostics;
using System.Drawing;
using System.Windows.Forms;
using System.Threading.Tasks;
using System.Runtime.InteropServices;

[assembly: System.Reflection.AssemblyProduct("Monkey3410")]
[assembly: System.Reflection.AssemblyTitle("Monkey3410 · Munkiki's Castles")]
[assembly: System.Reflection.AssemblyCompany("yeiben99")]
[assembly: System.Reflection.AssemblyDescription("Native Windows recompilation by yeiben99")]
[assembly: System.Reflection.AssemblyVersion("1.0.0.0")]

sealed partial class Launcher : Form {
    static readonly Color Ink=Color.FromArgb(22,21,43), Tile=Color.FromArgb(49,46,80),
        Accent=Color.FromArgb(255,202,91), Paper=Color.FromArgb(255,247,223),
        Muted=Color.FromArgb(194,190,222);
    static readonly string[] Languages={"English","Español","Français","Deutsch","Italiano"};
    static readonly string Preference=Path.Combine(Builder.Home,"language.txt");
    readonly Button pick,action,folder,language;
    readonly Label caption,status,detail;
    readonly float scale;
    int lang;
    byte[] data;
    string name;
    bool installed=Builder.Installed(), invalid, busy;
    int U(int n){return (int)Math.Round(n*scale);}
    string T(string en,string es,string fr,string de,string it){return new[]{en,es,fr,de,it}[lang];}
    TControl Place<TControl>(TControl item,int x,int y,int w,int h,int size,bool bold) where TControl:Control {
        item.SetBounds(U(x),U(y),U(w),U(h));
        item.Font=new Font("Segoe UI",size*scale,bold?FontStyle.Bold:FontStyle.Regular,GraphicsUnit.Pixel);
        Controls.Add(item);
        return item;
    }
    Label Line(string text,int x,int y,int w,int h,int size,Color c,bool bold=false){
        return Place(new Label {Text=text,ForeColor=c,TextAlign=ContentAlignment.MiddleLeft,AutoEllipsis=true,
            UseMnemonic=false},x,y,w,h,size,bold);
    }
    // WinForms forces dark text on a disabled flat button, even on a dark background.
    sealed class LaunchButton : Button {
        protected override void OnPaint(PaintEventArgs e){
            if(Enabled){ base.OnPaint(e); return; }
            e.Graphics.Clear(Tile);
            TextRenderer.DrawText(e.Graphics,Text,Font,ClientRectangle,Muted,
                TextFormatFlags.HorizontalCenter|TextFormatFlags.VerticalCenter|TextFormatFlags.NoPrefix);
        }
    }
    Button ButtonAt(int x,int y,int w,int h,int size,EventHandler click){
        var b=Place(new LaunchButton{FlatStyle=FlatStyle.Flat,ForeColor=Paper,BackColor=Tile,UseMnemonic=false,
            Cursor=Cursors.Hand,UseVisualStyleBackColor=false},x,y,w,h,size,true);
        b.FlatAppearance.BorderSize=0;
        b.FlatAppearance.BorderColor=Paper;
        b.GotFocus+=(s,e)=>b.FlatAppearance.BorderSize=2;
        b.LostFocus+=(s,e)=>b.FlatAppearance.BorderSize=0;
        b.Click+=click;
        return b;
    }
    protected override void OnPaintBackground(PaintEventArgs e){
        base.OnPaintBackground(e);
        if(scale>0 && e.ClipRectangle.Left<U(528))Cover.Paint(e.Graphics,scale);
    }
    public Launcher(){
        Text="Monkey3410  ·  Munkiki's Castles";
        Icon=Icon.ExtractAssociatedIcon(Application.ExecutablePath);
        FormBorderStyle=FormBorderStyle.FixedSingle;
        StartPosition=FormStartPosition.CenterScreen;
        MaximizeBox=false;
        AutoScaleMode=AutoScaleMode.None;
        BackColor=Ink;
        DoubleBuffered=true;
        var area=Screen.FromPoint(Cursor.Position).WorkingArea;
        using(var g=CreateGraphics())scale=Math.Min(g.DpiX/96f,Math.Min((area.Width-32)/1016f,(area.Height-70)/506f));
        ClientSize=new Size(U(1016),U(506));
        try{
            if(File.Exists(Preference))lang=Math.Max(0,Array.IndexOf(Languages,File.ReadAllText(Preference)));
        }catch(IOException){}catch(UnauthorizedAccessException){}
        const int x=564,w=416;
        Line("NOKIA 3410     /     WINDOWS x64",x,19,w,23,13,Muted,true);
        Line("Munkiki's Castles",x-2,40,w+2,54,38,Paper,true);
        Line("Monkey3410   ·   yeiben99",x,95,w,25,16,Accent,true);
        caption=Line("",x,128,w,68,16,Muted);
        pick=ButtonAt(x,207,w,53,17,Pick);
        status=Line("",x,271,w,28,14,Accent,true);
        detail=Line("",x,300,w,24,13,Muted);
        action=ButtonAt(x,350,w,56,18,Run);
        Line("",x,430,w,1,1,Muted).BackColor=Tile;
        folder=ButtonAt(x,446,177,36,14,OpenFolder);
        language=ButtonAt(x+w-157,446,157,36,14,ShowLanguages);
        AllowDrop=true;
        DragEnter+=(s,e)=>{if(!busy && e.Data.GetDataPresent(DataFormats.FileDrop))e.Effect=DragDropEffects.Copy;};
        DragDrop+=(s,e)=>{if(!busy)Import((string[])e.Data.GetData(DataFormats.FileDrop));};
        FormClosing+=(s,e)=>{if(busy)e.Cancel=true;};
        RefreshUI();
        StartPad();
    }
    void RefreshUI(){
        bool ready=installed && data==null;
        caption.Text=ready ?
            T("Choose Options in the main menu or when paused to adjust the game.",
              "Entra en Opciones desde el menú principal o desde la pausa para configurar el juego.",
              "Accédez aux options depuis le menu principal ou le menu de pause.",
              "Öffne die Optionen im Hauptmenü oder im Pausenmenü.",
              "Apri le opzioni dal menu principale o dal menu di pausa.") :
            T("Drop your original JAR here or select it below. The game is built offline on this PC.",
              "Arrastra aquí tu JAR original o selecciónalo abajo. El juego se genera en este PC sin conexión.",
              "Déposez le JAR original ici ou sélectionnez-le ci-dessous. Le jeu est assemblé hors ligne.",
              "Ziehe die Original-JAR hierher oder wähle sie unten aus. Das Spiel wird offline erstellt.",
              "Trascina qui il JAR originale o selezionalo sotto. Il gioco viene creato offline su questo PC.");
        pick.Text=ready ? T("Replace JAR","Cambiar JAR","Remplacer le JAR","JAR ersetzen","Sostituisci JAR") :
            T("Select JAR…","Seleccionar JAR…","Choisir un JAR…","JAR auswählen…","Seleziona JAR…");
        status.ForeColor=invalid?Color.Salmon:Accent;
        status.Text=invalid ? T("Unsupported file. Select the original v1.06 JAR.","Archivo incompatible. Selecciona el JAR original 1.06.",
            "Fichier incompatible. Choisissez le JAR original v1.06.","Bitte wähle die originale JAR v1.06.","File non valido. Seleziona il JAR originale v1.06.") :
            ready ? T("Installed","Instalado","Installé","Installiert","Installato")+"   ·   v1.06" :
            data!=null ? T("Verified","Verificado","Vérifié","Geprüft","Verificato")+"   ·   "+name :
            "Munkiki's Castles   ·   v1.06   ·   32,884 bytes";
        detail.Text=ready ? T("A   Select      B   Back      Start   Pause",
            "A   Elegir      B   Volver      Start   Pausa","A   Choisir      B   Retour      Start   Pause",
            "A   Wählen      B   Zurück      Start   Pause","A   Seleziona      B   Indietro      Start   Pausa") :
            "SHA-256    43C4C2CBE12381D7…AB407EB4580C326A";
        action.Text=busy ? T("Building…","Preparando…","Installation…","Wird erstellt…","Preparazione…") :
            ready ? T("Play","Jugar","Jouer","Spielen","Gioca") :
            T("Build and play","Crear y jugar","Installer et jouer","Erstellen und spielen","Crea e gioca");
        action.Enabled=!busy && (ready || data!=null);
        pick.BackColor=action.Enabled ? Tile : Accent;
        pick.ForeColor=action.Enabled ? Paper : Ink;
        action.BackColor=action.Enabled ? Accent : Tile;
        folder.BackColor=language.BackColor=Ink;
        folder.ForeColor=language.ForeColor=Muted;
        folder.FlatAppearance.MouseOverBackColor=language.FlatAppearance.MouseOverBackColor=Tile;
        action.ForeColor=Ink;
        pick.Enabled=language.Enabled=folder.Enabled=!busy;
        folder.Text=T("Open folder","Abrir carpeta","Ouvrir le dossier","Ordner öffnen","Apri cartella");
        language.Text=Languages[lang]+"    ▾";
        AcceptButton=action.Enabled?action:pick;
    }
    void ShowLanguages(object sender,EventArgs args){
        var menu=new ContextMenuStrip{Font=language.Font,ShowImageMargin=false,ShowCheckMargin=true};
        for(int i=0;i<Languages.Length;i++){
            int index=i;
            var option=new ToolStripMenuItem(Languages[i]){Checked=i==lang};
            option.Click+=(s,e)=>{
                lang=index;
                RefreshUI();
                try{Directory.CreateDirectory(Builder.Home);File.WriteAllText(Preference,Languages[index]);}
                catch(Exception ex){Report(ex);}
            };
            menu.Items.Add(option);
        }
        languageMenu=menu;
        languageRow=lang;
        menu.Closed+=(s,e)=>{languageMenu=null; BeginInvoke((Action)(()=>menu.Dispose()));};
        menu.Show(language,0,language.Height);
        menu.Items[lang].Select();
    }
    void Report(Exception ex){MessageBox.Show(this,ex.Message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);}
    void Pick(object sender,EventArgs args){
        using(var f=new OpenFileDialog{Filter="Java archive (*.jar)|*.jar",Title=pick.Text,RestoreDirectory=true})
            if(f.ShowDialog(this)==DialogResult.OK)Import(f.FileNames);
    }
    public void Import(string[] paths){
        if(busy)return;
        data=null;
        try{
            if(paths!=null && paths.Length==1){
                data=Builder.Check(paths[0]);
                name=Path.GetFileName(paths[0]);
            }
        }catch(Exception e){Report(e);}
        invalid=data==null;
        RefreshUI();
        if(data!=null)action.Focus();
    }
    void OpenFolder(object sender,EventArgs args){
        try{Directory.CreateDirectory(Builder.Home);Process.Start("explorer.exe","\""+Builder.Home+"\"");}
        catch(Exception ex){Report(ex);}
    }
    async void Run(object sender,EventArgs args){
        if(busy)return;
        try{
            if(data!=null){
                busy=true;
                RefreshUI();
                await Task.Run(()=>Builder.Build(data));
                data=null;
            }
            if(!Builder.Installed()){invalid=true;return;}
            using(var game=Process.Start(new ProcessStartInfo(Builder.Game){UseShellExecute=false,WorkingDirectory=Builder.Home})){
                busy=false;
                Close();
            }
        }catch(Exception e){Report(e);}
        finally{
            busy=false;
            if(!IsDisposed){installed=Builder.Installed();RefreshUI();}
        }
    }
    [DllImport("user32.dll")] static extern bool SetProcessDPIAware();
    [STAThread] static void Main(string[] args){
        SetProcessDPIAware();
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        var app=new Launcher();
        if(args.Length>0)app.Shown+=(s,e)=>app.Import(args);
        Application.Run(app);
    }
}