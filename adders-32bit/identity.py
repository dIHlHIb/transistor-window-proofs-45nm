"""Check the exact header emitted by card.py before compiling."""
import hashlib,os
from pathlib import Path
p=Path(os.environ['BUILD'])/'input.hpp'
if hashlib.sha256(p.read_bytes()).hexdigest()!='372f5ec5863f7f2a99d1b42e4b01d735cb4634f0dbc15b4e1ab88f3064b18868':
    raise ValueError('input.hpp does not match reference reader output')
