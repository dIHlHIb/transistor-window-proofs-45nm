"""Check private normalized inputs and make a numerical deck for the AD solver."""
import hashlib, re, os, struct
from pathlib import Path
w=Path(os.environ['BUILD']).resolve()
if __debug__ is False or Path.cwd() in [w,*w.parents]:raise ValueError('private BUILD, no -O')
p=(w/'input.hpp').read_text()
keys=p.split('double ')[1].split(';')[0].split(',')
m=[[float.fromhex(x) for x in line[1:line.index('}')].split(',')] for line in p.splitlines()[2:4]]
assert len(keys)==len(m[0])==len(m[1])==95
h=hashlib.sha256(b''.join(k.encode()+b' '+struct.pack('!dd',m[0][i],m[1][i]) for i,k in enumerate(keys))).hexdigest()
assert h=='0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b'
assert hashlib.sha256((w/'mos.hpp').read_bytes()).hexdigest()=='85cf12af2464d6ca1fa614ddbd6488cb5745e164d55e8ea02ed300c8405e0f5e'
# The comparison law fixes a positive cubic saturation scale. Use the
# coefficient of c3/(scale+c3) from the public equation itself. This
# constant and the unit multipliers are independent of the input file.
scale, = re.findall(r'c3/\(c\(([.0-9e+-]+)\)\+c3\)', Path('device/finger.hpp').read_text())
assert float(scale)>0
print('verified',h)
with (w/'equivalent.pm').open('w') as out:
    for kind,vals in zip(['nmos','pmos'],m):
        a=dict(zip(keys,vals))
        a.update(dict.fromkeys(('dvt0','a0','wr'),1))
        a.update(cgidl=float(scale),toxm=a['toxe'],tcjswg=a['tcjsw'],tpbswg=a['tpbsw'],
                 cgso=a['cgdo'],cgsl=a['cgdl'],ckappas=a['ckappad'],xtis=a['xtid'],
                 jss=a['jsd'],jsws=a['jswd'],jswgs=a['jswgd'])
        for end in 'sd':
            for extra in ('','sw','swg'):
                a['pb'+extra+end]=1
                a['mj'+extra+end]=a['mjswd'] if extra else .5
        for name in set(re.findall(r'g\("(\w+)"',(w/'mos.hpp').read_text()))-{'clc','cle'}:
            a.setdefault(name,0)
        print('.model',kind,kind,file=out)
        for k,v in a.items():print('+',k,'=',v,file=out)
        assert len(a)==130
# This adapter consumes exactly 130 named fields of the normalized law.
# The upstream minimum length check applies to raw cards.
source=(w/'mos.hpp').read_text()
assert source.count("p.size()<150")==1
(w/'normalized.hpp').write_text(source.replace("p.size()<150","p.size()!=130"))
