import java.net.*;
import java.nio.file.*;
import java.lang.reflect.*;
import javax.microedition.midlet.MIDlet;

// Run the original pack N JARs in the Java reference platform. The only setup is an
// isolated OPT record with 15 unlocked. No field writes or changes to the game archive.
public class Castle15 {
    static MIDlet game;
    static Method tick;
    static port.Lcd.Input input;
    static boolean v103;
    static int value(String a,String b)throws Exception{
        var f=game.getClass().getDeclaredField(v103?a:b);
        f.setAccessible(true);
        return f.getInt(game);
    }
    static void report(char command)throws Exception{
        System.out.printf("%c  level %d   (%d,%d,%d) dir=%d  notes=%d keys=%d  state=%d%n",command,
            value("a_","bt"),value("as","b1")>>16,value("ar","b2")>>16,value("aq","b3")>>16,
            value("ap","b4")>>16,value("a0","bs"),value("ax","bw"),value("cv","n"));
    }
    static void run(char c,int steps)throws Exception{
        if(c!='.'){
            int code=-1-"FBLRA".indexOf(c);
            input.key(code,true);input.key(code,false);
        }
        for(int i=0;i<steps;i++)tick.invoke(game);
    }
    public static void main(String[] args)throws Exception{
        System.setProperty("munkiki.mute","true");
        System.setProperty("microedition.locale","en");
        port.Lcd.res=1;
        v103=args[0].equals("1.03");
        Path root=Path.of(System.getenv("APPDATA")).toAbsolutePath().normalize();
        if(!root.startsWith(Path.of("qa").toAbsolutePath()) || !root.getFileName().toString().startsWith("castle15-")) throw new Exception("Test profile required");
        var dir=Files.createDirectories(root.resolve("MunkikisCastles"));
        boolean reopen=args.length>2;
        if(!reopen) Files.write(dir.resolve("OPT.rms"),new byte[]{0,0,0,1,0,0,0,3,1,1,15});
        URLClassLoader cl=new URLClassLoader(new URL[]{Path.of(args[1]).toUri().toURL()});
        game=(MIDlet)cl.loadClass("KKM").getDeclaredConstructor().newInstance();
        Field inputField=port.Lcd.class.getDeclaredField("input");inputField.setAccessible(true);
        synchronized(game){
            try{
                game.launch();
                input=(port.Lcd.Input)inputField.get(null);
                tick=game.getClass().getDeclaredMethod(v103?"ay":"e");
                tick.setAccessible(true);
                run('.',30);
                if (reopen) {
                    if(!Files.isRegularFile(dir.resolve("KKM.rms"))) throw new AssertionError("Missing save");
                    run('A',15);
                    report('>');
                    if(value("a_","bt")!=15 || value("cv","n")!=2) throw new AssertionError("Cannot resume");
                    System.out.println(args[0]+" restarted and resumed saved game");
                    System.exit(0);
                }
                run('A',0);run('B',0);run('A',5);
                run('A',60);run('A',5);run('A',30);report('.');
                input.key(-7,true);input.key(-7,false);run('.',2);
                if(!Files.isRegularFile(dir.resolve("KKM.rms"))) throw new AssertionError("Save failed");
                run('A',5);
                String moves="FFFFRBARARRFFRFRAFRA";
                for(char c:moves.toCharArray())if(c!=' '){run(c,32);report(c);}
                try {
                    run('.',340);
                    report('.');
                    throw new AssertionError("Expected map bounds error after taking the key");
                } catch (InvocationTargetException e) {
                    report('!');
                    if (!(e.getCause() instanceof ArrayIndexOutOfBoundsException error)
                            || value("a_","bt")!=15 || value("ax","bw")!=1 || value("cv","n")!=3
                            || !error.getMessage().contains("2196")) throw e;
                    System.out.println(args[0]+" after taking key: "+error);
                }
                System.exit(0);
            }catch(Throwable t){t.printStackTrace();System.exit(2);}
        }
    }
}