"""Smoke-test the real buttons in qa/Launcher.exe, in a private working directory."""
import ctypes as c
from ctypes import wintypes as w
import os
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

u=c.windll.user32
callback=c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
u.SendMessageW.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM]
u.PostMessageW.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM]
def find(parent=0, prefix='',pid=0):
    found=[]
    @callback
    def check(hwnd,_):
        p=w.DWORD()
        u.GetWindowThreadProcessId(hwnd,c.byref(p))
        if (not pid or pid==p.value) and u.IsWindowVisible(hwnd):
            t=c.create_unicode_buffer(512)
            if parent:
                u.SendMessageW(hwnd,13,512,c.addressof(t))
            else:
                u.GetWindowTextW(hwnd,t,512)
            if t.value.startswith(prefix): found.append(hwnd)
        return True
    for _ in range(75):
        if parent: u.EnumChildWindows(parent,check,0)
        else: u.EnumWindows(check,0)
        if found: return found[0]
        time.sleep(.1)
    raise RuntimeError('No window: '+prefix)
def key(hwnd,code):
    for msg in (256,257):
        u.PostMessageW(hwnd,msg,code,1)
        time.sleep(.13)
def check_title(hwnd,launcher=False):
    # Compare every original LCD cell against the actual window, including uncovered margins.
    import zipfile
    with zipfile.ZipFile(jar) as archive:
        raw=archive.read('d')[3315:3315+780]
    gdi=c.windll.gdi32
    u.GetDC.restype=gdi.CreateCompatibleDC.restype=gdi.CreateCompatibleBitmap.restype=gdi.SelectObject.restype=w.HANDLE
    gdi.CreateCompatibleDC.argtypes=[w.HANDLE]
    gdi.CreateCompatibleBitmap.argtypes=[w.HANDLE,c.c_int,c.c_int]
    gdi.SelectObject.argtypes=[w.HANDLE,w.HANDLE]
    gdi.GetPixel.argtypes=[w.HANDLE,c.c_int,c.c_int]
    gdi.DeleteDC.argtypes=gdi.DeleteObject.argtypes=[w.HANDLE]
    u.PrintWindow.argtypes=[w.HWND,w.HANDLE,c.c_uint]
    u.ReleaseDC.argtypes=[w.HWND,w.HANDLE]
    bounds=w.RECT()
    u.GetClientRect(hwnd,c.byref(bounds))
    width,height=bounds.right,bounds.bottom
    scale=min(width//96,height//65)
    left,top=(width-96*scale)//2,(height-65*scale)//2
    dx=dy=scale
    ink_colours={0x14281e}
    if launcher:
        # GDI GetPixel returns BGR. The launcher recolours each bit of the title.
        dx,dy=round(528*width/1016)/112,height/107
        left,top=8*dx,22*dy
        ink_colours={int.from_bytes(bytes.fromhex(c),'little') for c in
            "281830 54243a 76303a 943d32 512847 361f46 852d44 17142f".split()}
    dc=u.GetDC(hwnd)
    mem=gdi.CreateCompatibleDC(dc)
    bitmap=gdi.CreateCompatibleBitmap(dc,width,height)
    prev=gdi.SelectObject(mem,bitmap)
    try:
        # Let the first paint complete before reading the LCD.
        for _ in range(10):
            if (u.PrintWindow(hwnd,mem,3) and
                gdi.GetPixel(mem,int(left+dx/2),int(top+dy/2)) in ink_colours): break
            time.sleep(.05)
        else: raise AssertionError("Title screen did not appear")
        errors=0
        for y in range(65):
            for x in range(96):
                ink=raw[y*12+x//8] & (128>>(x%8))
                colour=gdi.GetPixel(mem,int(left+(x+.5)*dx),int(top+(y+.5)*dy))
                if launcher:
                    if colour==-1 or bool(ink)!=(colour in ink_colours):errors+=1
                elif colour!=(0x14281e if ink else 0x60d0b4):errors+=1
        assert not errors, str(errors)+' title pixels differ'
        if not launcher: assert gdi.GetPixel(mem,14,37)==0x181c14
        print('Launcher' if launcher else 'Game', 'title 6240/6240 OK')
    finally:
        gdi.SelectObject(mem,prev)
        gdi.DeleteObject(bitmap)
        gdi.DeleteDC(mem)
        u.ReleaseDC(hwnd,dc)
u.SetProcessDPIAware()
exe=Path('qa/Launcher.exe').resolve()
jar=Path('../Munkiki.jar').resolve()
with TemporaryDirectory(dir=Path('qa').resolve()) as tmp:
    profile=Path(tmp)/'MunkikisCastles'
    profile.mkdir()
    (Path(tmp)/'invalid.jar').write_bytes(b'invalid')
    original='hd=true\nmode=0\npalette=3\nkeys=true\nlanguage=custom-es\n'
    legacy=profile/'display.properties'
    legacy.write_text(original)
    for stage,args in [('Invalid',['invalid.jar']),('Build and play',[jar]),('Play',[])]:
        proc=subprocess.Popen([exe,*args],cwd=tmp,env=dict(os.environ,APPDATA=tmp))
        game=None
        try:
            h=find(pid=proc.pid,prefix="Monkey3410")
            find(h,"Monkey3410   ·   yeiben99")
            find(h,'English')
            check_title(h,launcher=True)
            if stage=='Invalid':
                find(h,'Unsupported file')
                assert not u.IsWindowEnabled(find(h,'Build and play'))
                u.PostMessageW(h,16,0,0)
                assert proc.wait(4)==0
                print('Rejected invalid input')
                continue
            if args: find(h,'Verified')
            b=find(h,stage)
            assert u.IsWindowEnabled(b)
            u.PostMessageW(b,245,0,0)
            assert proc.wait(10)==0
            childPath=Path(tmp)/'qa'/'MunkikiRecomp'/"Munkiki's Castles.exe"
            # Limit input and close messages to the child created by this test.
            pid=int(subprocess.check_output(['powershell','-NoProfile','-Command',
                'Get-Process | Where-Object {$_.Path -eq $env:QA_EXE} | Select-Object -ExpandProperty Id'],env=dict(os.environ,QA_EXE=str(childPath))))
            game=find(pid=pid,prefix="Munkiki's Castles")
            time.sleep(.15)
            check_title(game)
            time.sleep(2.6)
            key(game,123)
            settings=(profile/'recomp.properties').read_text()
            assert 'palette=3' in settings and 'hd=true' in settings
            if args:
                assert 'menus=lcd' in settings and 'recompLang=en' in settings
                key(game,117)
            else:
                assert 'menus=enhanced' in settings and 'recompLang=hu-HU' in settings
                for code in (118,40,27,119,119): key(game,code)
            assert legacy.read_text()==original
            print(stage,'OK')
        finally:
            if game:
                u.PostMessageW(game,16,0,0)
                for _ in range(40):
                    if not u.IsWindow(game): break
                    time.sleep(.1)
                time.sleep(.25)
            if proc.poll() is None: proc.terminate(); proc.wait(3)
