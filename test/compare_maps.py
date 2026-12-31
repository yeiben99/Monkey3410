"""Compare map records in the project's three local Nokia releases, without exporting them."""
from pathlib import Path
from zipfile import ZipFile

def maps(jar):
    with ZipFile(jar) as z:
        data=z.read("MBF")
    start=14+data[13]
    out={}
    for length in data[14:start]:
        out[data[start]]=data[start+1:start+length]
        start+=length
    assert start==len(data)
    return data[:13],out

def cells(types,record):
    # Same low-bit-first field layout as KKM::b(InputStream&).
    bits=int.from_bytes(record,"little")
    def take(n):
        nonlocal bits
        value=bits&((1<<n)-1)
        bits>>=n
        return value
    items=set()
    take(18)
    for i,kind in enumerate(types):
        if not take(1):continue
        if 5<=i<=8:
            items.add((kind,take(4),take(3),take(4)))
            continue
        for y in range(8):
            if not take(1):continue
            x,dx,z,dz=take(4),take(4),take(4),take(4)
            for k in range(z,z+dz+1):
                for j in range(x,x+dx+1):
                    if dx+dz<2 or take(1):items.add((kind,j,y,k))
    return items

if __name__=="__main__":
    jars=[next(Path('../..').glob(f'*unkiki*v{v} */Munkiki.jar')) for v in ['1.00','1.03','1.06']]
    (types,old),(midtypes,mid),(types6,current)=map(maps,jars)
    assert types==midtypes==types6 and mid==current
    assert set(old)==set(current)==set(range(1,31))|set(range(90,96))
    assert [n for n in old if old[n]!=current[n]]==[15]
    print('Castle 15, bytes including ID:',len(old[15])+1,len(current[15])+1)
    first,last=cells(types,old[15]),cells(types,current[15])
    assert not (first-last) and last-first=={(128,4,0,9)}
    assert {(64,4,0,9),(1,4,0,9)} <= first
    print("Removed (kind,x,y,z)",sorted(first-last))
    print("Added (kind,x,y,z)",sorted(last-first))
    with ZipFile(jars[1]) as b,ZipFile(jars[2]) as c:
        assert all(b.read(n)==c.read(n) for n in ['a','d','i','MBF','en','hu-HU','pl-PL','ro-RO'])
        print('1.03 and 1.06 share all eight data resources.')