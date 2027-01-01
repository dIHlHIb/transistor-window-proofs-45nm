"""Flop proof. Integer mV, fs, aF, micro-fC and micro-mA."""
from pathlib import Path
import os,sys,ctypes as c,hashlib,json
def need(ok,*why):
    if not ok:raise ValueError(why)
raw=Path('cell.json').read_bytes()
digest=hashlib.sha256(raw).hexdigest()
need(digest=='7f1078d278c5ad27c3ec1babf0e206138432e080aeb33481042ce2e22c770a56')
cell=json.loads(raw)
nodes='XMKYQB'
F=range(12)
cap=list(cell['shunt_aF'].values())
