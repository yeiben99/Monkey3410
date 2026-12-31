"""Replay the same scripts through both native builds with fresh, isolated saves."""
from pathlib import Path
import tempfile, os, subprocess
old=Path("Munkiki's Castles.exe").resolve()
new=Path("qa/MunkikiRecomp")/old.name
total=0
assert len(list(Path("qa/sync").glob("*.txt")))==12
for script in Path("qa/sync").glob('*.txt'):
    frames=[]
    for exe in (old,new):
        with tempfile.TemporaryDirectory() as tmp:
            profile=Path(tmp)/'MunkikisCastles'
            profile.mkdir()
            if script.stem.startswith('level'):
                (profile/'OPT.rms').write_bytes(bytes([0,0,0,1,0,0,0,3,1,1,int(script.stem[5:])]))
            dump=Path(tmp)/'out.bin'
            subprocess.run([exe.resolve(),'--replay',script,'--dump',dump],check=True,env=dict(os.environ,APPDATA=tmp))
            frames.append(dump.read_bytes())
    assert frames[0] and frames[0]==frames[1],script
    total+=len(frames[0])//6240
    ref=script.with_suffix('.java.bin').read_bytes()
    print(script.stem,len(frames[0])//6240, 'Java same' if ref==frames[0] else 'Java different')
print(total,'frames identical to the earlier Windows build')