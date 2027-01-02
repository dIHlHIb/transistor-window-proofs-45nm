"""Exercise acceptance checks by damaging copies in memory or scratch files."""
from pathlib import Path
from tempfile import TemporaryDirectory
from finish import allcases,require
import sys, shutil

def challenge(root):
    with TemporaryDirectory(dir=sys.argv[2]) as tmp:
        b=Path(tmp)
        for name in ('family','fast','slow'):
            shutil.copyfile(root/(name+'.hex'),b/(name+'.hex'))
        allcases(b,False)
        for name,row,col,value in [
            ('family',0,8,1e-7), # too little rail coverage
            ('family',0,9,1e-6), # too little temperature coverage
            ('family',2,3,1.), # expansive row
            ('family',3,1,.001), # failed self-map
            ('family',1,7,1.), # lose voltage sign
            ('family',1,9,1.), # lose thermal sign
            ('family',1,1,1e3), # period too wide
            ('family',2,0,1.), # reversed interval
            ('fast',0,3,.15), # different section rectangle
            ('slow',0,2,.080), # different threshold
            ('slow',0,5,280000.)]: # inconsistent clocks
            file=b/(name+'.hex')
            data=file.read_text()
            mat=[line.split() for line in data.splitlines()]
            mat[row][col]=value.hex()
            file.write_text(''.join(' '.join(t)+'\n' for t in mat))
            try:
                allcases(b,False)
            except ValueError as exc:
                print('rejected',name,row,col,str(exc))
            else:
                raise ArithmeticError((name,row,col))
            file.write_text(data)
        allcases(b,False)
    print('Original accepted, 11 mutations rejected')
if __name__=='__main__':
    challenge(Path(sys.argv[1]))
