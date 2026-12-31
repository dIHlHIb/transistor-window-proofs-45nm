"""Generate a private, card-specific library. Run from public/."""
import hashlib, os, subprocess, sys
from pathlib import Path
root = Path(__file__).resolve().parent
def digest(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def check(upstream):
    for line in (root/'UPSTREAM.sha256').read_text().splitlines():
        want, file = line.split()
        if digest(upstream/file) != want:
            raise ValueError('source mismatch '+file)

def build():
    upstream = Path(os.environ['SRAM']).resolve()
    cardfile = Path(os.environ['CARD']).resolve()
    dest = Path(os.environ['BUILD']).resolve()
    if root in [dest,*dest.parents]:
        raise SystemExit('use a private build directory outside public/')
    check(upstream)
    if (upstream/'law'/'params.inc').exists():
        raise ValueError('remove stale params.inc from the source checkout')
    for folder in (root,dest):
        for header in ('law.hpp','mos.hpp'):
            if (folder/header).exists(): raise ValueError('header shadows the pinned law')
    sys.path.insert(0,str(upstream/'law'))
    import card
    params = card.parameters(cardfile)
    if len(params.splitlines())!=95: raise ValueError('parameter count')
    print('input bytes',digest(cardfile),'parameter pairs',card.PIN,flush=True)
    dest.mkdir(exist_ok=True,parents=True)
    (dest/'params.inc').write_text(params)
    shared = '-dynamiclib' if sys.platform=='darwin' else '-shared'
    env=dict(os.environ,TMPDIR=str(dest),CLANG_MODULE_CACHE_PATH=str(dest/'modules'))
    flags=[os.environ.get('CXX','c++'),'-std=c++17','-O3','-ffp-contract=off',
           '-fno-fast-math','-fPIC',shared,'-I'+str(dest),'-I'+str(upstream/'law'),
           '-I'+str(upstream/'second')]
    subprocess.run([sys.executable,'-EsB',upstream/'law/series.py'],check=True,env=env)
    for src in sys.argv[1:] or ['device']:
        if src not in ('device','testlaw'): raise ValueError(src)
        subprocess.run(flags+[root/(src+'.cpp'),'-o',dest/(src+'.so')],env=env,check=True)
if __name__=='__main__': build()
