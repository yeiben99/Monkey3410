using System;
using System.Runtime.InteropServices;
using System.Windows.Forms;

sealed partial class Launcher {
    [StructLayout(LayoutKind.Sequential)]
    struct State {
        public uint Packet;
        public ushort Buttons;
        public byte LT,RT;
        public short X,Y,RX,RY;
    }
    [DllImport("xinput1_4.dll")]
    static extern uint XInputGetState(uint index,out State state);
    readonly Timer inputTimer=new Timer();
    uint slot=4;
    int previous=-1;
    ContextMenuStrip languageMenu;
    int languageRow;
    void StartPad(){
        inputTimer.Interval=100;
        inputTimer.Tick+=(sender,e)=>{
            if(busy || (!ContainsFocus && languageMenu==null)){previous=-1;return;}
            State pad=new State();
            if(slot==4 || XInputGetState(slot,out pad)!=0){
                previous=-1;
                for(slot=0;slot<4;slot++)if(XInputGetState(slot,out pad)==0)break;
            }
            inputTimer.Interval=slot==4?1000:25;
            if(slot==4)return;
            int bits=pad.Buttons;
            if(pad.Y>16500)bits|=1;
            if(pad.Y< -16500)bits|=2;
            if(pad.X< -16500)bits|=4;
            if(pad.X>16500)bits|=8;
            int pressed=bits&~previous;
            previous=bits;
            if(pressed!=0)PadAction(pressed);
        };
        FormClosed+=(s,e)=>inputTimer.Dispose();
        Shown+=(s,e)=>{(action.Enabled?action:pick).Focus();inputTimer.Start();};
    }
    void PadAction(int pressed){
        bool accept=(pressed&0x1010)!=0, back=(pressed&0x2000)!=0;
        int dir=(pressed&5)!=0?-1:(pressed&10)!=0?1:0;
        if(languageMenu!=null){
            var menu=languageMenu;
            if(back)menu.Close();
            else if(accept){menu.Items[languageRow].PerformClick();menu.Close();}
            else if(dir!=0){
                languageRow=(languageRow+dir+Languages.Length)%Languages.Length;
                menu.Items[languageRow].Select();
            }
            return;
        }
        if(back){Close();return;}
        if(accept){
            var selected=ActiveControl as Button;
            if(selected!=null)selected.PerformClick();
        } else if(dir!=0){
            SelectNextControl(ActiveControl,dir>0,true,true,true);
        }
    }
}