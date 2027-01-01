"""Check the exact header emitted by card.py before compiling."""
import hashlib,os
from pathlib import Path
p=Path(os.environ['BUILD'])/'input.hpp'
if hashlib.sha256(p.read_bytes()).hexdigest()!='cbd2ed70c71f611c820f2b29ae12011ced43d3bddd20681258879fe3d547bdcb':
    raise ValueError('input.hpp does not match reference reader output')
