"""Serial fresh proofs and independent binding check, one process."""
from replay import *
import gc,shutil,time
build=Path(os.environ['BUILD'])
runlib=ctypes.CDLL(str(build/'gen.so')).generate
runlib.argtypes=[ctypes.c_int,ctypes.POINTER(ctypes.c_char_p)]
def name(v):
    return '-'.join(map(str,v[:5]))+'.gz'
def prove(v,dest):
    need(len(v)==10 and shutil.disk_usage('.').free>5000000000)
    need(0<=v[0]<=1 and 970<=v[1]<v[2]<=1030 and 0<=v[3]<v[4]<=85)
    need(200<=v[5]<=2000 and 0<v[6]<5000 and 0<v[7]<10000 and v[8] in (1,2,3) and 2<=v[9]<=24)
    out=dest/name(v)
    need(not out.exists(),out)
    path=build/'latest.tape'
    args=['gen',*v,'proof',100000,path]
    t=time.monotonic()
    print('begin',*v,flush=True)
    status=runlib(len(args),(ctypes.c_char_p*len(args))(*(os.fsencode(str(i)) for i in args)))
    if status:
        print('unresolved',status,*v,flush=True)
        return False
    p=run(path)
    need(p.case==v[:5])
    margin=min(r[2] for r in p.trace if r[1]>90000)
    first=max((r[1] for r in p.trace if r[2]<0),default=-100000)
    if margin>=0:
        dest.mkdir(exist_ok=True,parents=True)
        with gzip.GzipFile(str(out),'wb',mtime=0,compresslevel=5) as f:f.write(path.read_bytes())
    print('result',*v,'from',first,'margin',margin,'terminals',len(p.db),'leaves',p.leaves,'tests',len(p.checks),'seconds',round(time.monotonic()-t,2),flush=True)
    return margin>=0
if __name__=='__main__':
    ok=True
    for line in Path(sys.argv[1]).read_text().splitlines():
        if not line or line.startswith('#'):continue
        v=list(map(int,line.split()))
        ok=prove(v,Path(sys.argv[2])) and ok
        gc.collect()
    if not ok:sys.exit(2)
