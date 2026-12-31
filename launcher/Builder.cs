using System;
using System.IO;
using System.IO.Compression;
using System.Security.Cryptography;
using System.Runtime.InteropServices;
using System.ComponentModel;

static class Builder {
    public const string Digest="43C4C2CBE12381D7D7ABE19BB4C7D80411128F8F81C0CEA1AB407EB4580C326A";
    public static readonly string Home=Path.Combine(
#if TEST
        Path.GetFullPath("qa"),
#else
        Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
#endif
        "MunkikiRecomp");
    public static readonly string Game=Path.Combine(Home,"Munkiki's Castles.exe");
    static readonly string Receipt=Path.Combine(Home,"installed.txt");
    static readonly string[] Names={"d","a","i","MBF","en","hu-HU","pl-PL","ro-RO"};
    static Stream Engine(){return typeof(Builder).Assembly.GetManifestResourceStream("engine");}
    static string Hash(Stream stream){
        using(var sha=SHA256.Create())return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-","");
    }
    static string Fingerprint(){
        using(var engine=Engine())
        using(var game=File.OpenRead(Game))return Hash(engine)+" "+Hash(game);
    }
    public static bool Installed(){
        try{
            return File.Exists(Receipt) && File.Exists(Game) && new FileInfo(Game).Length<8000000 &&
                   File.ReadAllText(Receipt)==Fingerprint();
        }catch(IOException){return false;}catch(UnauthorizedAccessException){return false;}
    }
    public static byte[] Check(string path){
        if(!String.Equals(Path.GetExtension(path),".jar",StringComparison.OrdinalIgnoreCase))return null;
        using(var f=File.OpenRead(path)){
            if(f.Length!=32884)return null;
            byte[] data=new BinaryReader(f).ReadBytes(32884);
            return Hash(new MemoryStream(data))==Digest ? data : null;
        }
    }

    [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
    static extern IntPtr BeginUpdateResource(string file,bool clear);
    [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
    static extern bool UpdateResource(IntPtr update,IntPtr type,IntPtr name,ushort lang,byte[] data,int length);
    [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
    static extern bool EndUpdateResource(IntPtr update,bool discard);
    [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
    static extern IntPtr LoadLibraryEx(string name,IntPtr file,int flags);
    [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
    static extern IntPtr FindResource(IntPtr module,IntPtr name,IntPtr type);
    [DllImport("kernel32.dll")] static extern IntPtr LoadResource(IntPtr module,IntPtr resource);
    [DllImport("kernel32.dll")] static extern IntPtr LockResource(IntPtr data);
    [DllImport("kernel32.dll")] static extern uint SizeofResource(IntPtr module,IntPtr resource);
    [DllImport("kernel32.dll")] static extern bool FreeLibrary(IntPtr module);

    // Check the completed PE as data before replacing an earlier installation.
    static void Verify(string path,byte[][] assets){
        IntPtr module=LoadLibraryEx(path,IntPtr.Zero,2);
        if(module==IntPtr.Zero)throw new Win32Exception();
        try{
            for(int i=0;i<assets.Length;i++){
                IntPtr r=FindResource(module,(IntPtr)(101+i),(IntPtr)10);
                if(r==IntPtr.Zero || SizeofResource(module,r)!=assets[i].Length)throw new InvalidDataException(Names[i]);
                IntPtr ptr=LockResource(LoadResource(module,r));
                if(ptr==IntPtr.Zero)throw new InvalidDataException(Names[i]);
                for(int j=0;j<assets[i].Length;j++)
                    if(Marshal.ReadByte(ptr,j)!=assets[i][j])throw new InvalidDataException(Names[i]);
            }
        }finally{FreeLibrary(module);}
    }
    public static void Build(byte[] jar){
        if(jar==null || Hash(new MemoryStream(jar))!=Digest)throw new InvalidDataException("Expected v1.06");
        Directory.CreateDirectory(Home);
        string temp=Path.Combine(Home,Guid.NewGuid().ToString("N")+".tmp");
        try{
            using(var src=Engine())
            using(var dst=new FileStream(temp,FileMode.CreateNew,FileAccess.Write))src.CopyTo(dst);
            var assets=new byte[Names.Length][];
            using(var zip=new ZipArchive(new MemoryStream(jar),ZipArchiveMode.Read)){
                for(int i=0;i<Names.Length;i++){
                    var e=zip.GetEntry(Names[i]);
                    using(var s=e.Open())assets[i]=new BinaryReader(s).ReadBytes((int)e.Length);
                }
            }
            IntPtr u=BeginUpdateResource(temp,false);
            if(u==IntPtr.Zero)throw new Win32Exception();
            try{
                for(int i=0;i<assets.Length;i++)
                    if(!UpdateResource(u,(IntPtr)10,(IntPtr)(101+i),0,assets[i],assets[i].Length))
                        throw new Win32Exception();
            }catch{EndUpdateResource(u,true);throw;}
            if(!EndUpdateResource(u,false))throw new Win32Exception();
            Verify(temp,assets);
            if(File.Exists(Game))File.Replace(temp,Game,null);
            else File.Move(temp,Game);
            File.WriteAllText(Receipt,Fingerprint());
        }finally{if(File.Exists(temp))File.Delete(temp);}
    }
}