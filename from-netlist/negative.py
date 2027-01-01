"""Small adversarial checks. All accepted certificate tests run fresh."""
from copy import deepcopy
import json
from pathlib import Path
import tempfile,os
import net,check,plan
from bounds import oracle,Lost

def expect(label,fn):
    try:fn()
    except (net.Invalid,Lost,ValueError) as e:
        print('refused',label,str(e))
    else:raise RuntimeError('accepted '+label)

def write(document,filename):
    filename.write_text(document if type(document) is str else json.dumps(document))
    return filename

def edits(z,changes):
    z=deepcopy(z)
    for keys,value in changes:
        d=z
        for k in keys[:-1]:d=d[k]
        if value is None:del d[keys[-1]]
        else:d[keys[-1]]=value
    return z

def main(tmp):
    net.frozen()
    expect('OAI21 transcription',lambda: net.read('negative/OAI21-wrong.json'))
    f=tmp/'trial'
    z,h=net.read('cases/INV.json')
    call=oracle(26000,3000,40)
    proof=plan.generate(z,h,call)
    check.verify(z,h,proof,call)
    for label,keys,value in [
        ('extra field',['behind'],True),('missing',['shift'],None),
        ('polarity',['mos',0,0],'p'),('broken pullup',['mos',1],None),
        ('wrong gate',['mos',1,2],'V'),('short',['mos',0,3],'Y'),
        ('unknown pin',['mos',0,1],'q'),('launch',['nodes','Y',0],0),
        ('bad load',['nodes','Y',3],False),('noninteger',['rail',0],970.0),
        ('temperature',['temp'],[85,0]),('zero slew',['inputs','A',2],0),
        ('shift direction',['shift'],[25,-25]),('wrong logic',['outputs','Y',0],'01'),
        ('threshold',['outputs','Y',1],900),('disconnected',['nodes','U'],[1,1,1,1]),
        ('too many devices',['mos'],z['mos']*8)]:
        expect(label,lambda:net.read(write(edits(z,[(keys,value)]),f)))
    expect('duplicate JSON key',lambda:net.read(write('{"x":0,"x":0}',f)))
    # A valid larger slab is allowed: there are no explicit start times.
    merged=edits(proof,[(['bands',0,1,0],None)])
    check.verify(z,h,merged,call)
    print('verified alternate first slab from 0 to 1000 fs')
    for label,keys,value in [
        ('forged identity',['net'],'0'*64),('spare certificate field',['trust'],True),
        ('drop band',['bands',1],None),('leave supply gap',['bands',0,0,1],989),
        ('skip ramp',['bands',0,1],proof['bands'][0][1][20:]),('empty path',['bands',0,1],[]),
        ('launch guard',['bands',0,1,0,1,0],-1),
        ('false speed',['bands',0,1,0,2,0],-99999999),
        ('false deadline',['fs',0,3],24000),('false floor',['fs',1,2],19000),
        ('missing output',['fs',1],None),('fractional stop',['bands',0,1,0,0],.1),
        ('missing rate',['bands',0,1,0,2,1],None),('invalid time',['bands',0,1,1,0],500),
        ('negative level',['fs',0,1],-300),('truncate',['bands',0,1],proof['bands'][0][1][:2]),
        ('fake interval oracle',['upper'],[0])]:
        expect(label,lambda:check.verify(z,h,edits(proof,[(keys,value)]),call))
    for label,keys,value in [
        ('load',['nodes','Y',3],120),('supply',['rail',0],960),
        ('ramp',['inputs','A',2],30),('replace level',['outputs','Y',1],250),
        ('shift',['shift',0],-60),('reverse D/S',['mos',0],['n','0','A','Y'])]:
        alt,digest=net.read(write(edits(z,[(keys,value)]),f))
        expect('changed '+label,lambda:check.verify(alt,digest,proof,call))
        if label in ('load','ramp','replace level','supply','shift'):
            expect('rehash '+label,lambda:check.verify(alt,digest,dict(proof,net=digest),call))
    # A well-formed transition with too little time.
    short=edits(z,[(['limit'],12)])
    a,d=net.read(write(short,f))
    expect('short horizon',lambda:plan.generate(a,d,call))
    print('positive path and all refusals checked')

if __name__=='__main__':
    with tempfile.TemporaryDirectory(dir=os.environ['BUILD']) as d: main(Path(d))
