"""Requires native/build from the current revision. All test files are temporary."""
import os,subprocess,tempfile,zipfile,time
from pathlib import Path
locator=Path(os.environ['ProgramFiles(x86)'])/'Microsoft Visual Studio/Installer/vswhere.exe'
vs=subprocess.check_output([locator,'-latest','-products','*','-requires','Microsoft.VisualStudio.Component.VC.Tools.x86.x64','-property','installationPath'],text=True).strip()
with tempfile.TemporaryDirectory(dir='qa',prefix='pad-') as tmp:
    path=Path(tmp).relative_to(Path.cwd()) if Path(tmp).is_absolute() else Path(tmp)
    with zipfile.ZipFile('../Munkiki.jar') as jar:
        lines=[]
        for i,name in enumerate(('d','a','i','MBF','en','hu-HU','pl-PL','ro-RO')):
            jar.extract(name,path)
            lines.append(f'{101+i} RCDATA "{name}"')
    (path/'data.rc').write_text('\n'.join(lines)+'\n')
    code=f'''@echo off
call "{vs}\\VC\\Auxiliary\\Build\\vcvars64.bat" >nul || exit /b 1
rc /nologo /fo {path}\\data.res {path}\\data.rc || exit /b 1
cl /nologo /std:c++20 /O2 /MT /EHsc /utf-8 /guard:cf /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS /Fo{path}\\pad.obj /Fe{path}\\pad.exe test\\pad.cpp native\\build\\munkiki.res {path}\\data.res user32.lib gdi32.lib winmm.lib shell32.lib xinput.lib /link /SUBSYSTEM:CONSOLE || exit /b 1
'''
    (path/'check.cmd').write_text(code)
    subprocess.run([str(path/'check.cmd')],check=True)
    subprocess.run([str(path/'pad.exe'),str(path)],check=True,timeout=20)
    # Windows may hold an image section briefly after the child exits.
    for retry in range(20):
        try:
            (path/'pad.exe').unlink()
            break
        except PermissionError:
            time.sleep(.1)
