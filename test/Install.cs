using System;
using System.IO;
class Install {
    static void Main(string[] args) {
        foreach(string file in args){
            if(Builder.Check(file)!=null)throw new Exception("Wrong version accepted");
            Console.WriteLine("Rejected "+file);
        }
        byte[] source=Builder.Check(@"..\Munkiki.jar");
        Builder.Build(source);
        if(!Builder.Installed())throw new Exception("Installation failed");
        source[300]^=1;
        try{Builder.Build(source);throw new Exception("Corrupt JAR accepted");}
        catch(InvalidDataException){}
        if(!Builder.Installed())throw new Exception("Invalid JAR replaced installation");
        File.AppendAllText(Builder.Game,"x");
        if(Builder.Installed())throw new Exception("Damaged installation accepted");
        Builder.Build(Builder.Check(@"..\Munkiki.jar"));
        if(!Builder.Installed())throw new Exception("Repair failed");
        Console.WriteLine("Build, negative tests and repair passed");
    }
}