import sys
from pathlib import Path
from decks import read
net=Path(sys.argv[1]).read_text()
read(net)
def bad(old,new):
    if old not in net:raise ValueError('missing test')
    try:read(net.replace(old,new,1))
    except ValueError:
        print('rejected',new)
        return
    raise RuntimeError('mutation accepted')
bad('448 N 440 447','448 N 447 440')
bad('75 L 64 67','75 N 64 67')
bad('66 I 1 -1','66 I 67 -1')
bad('66 I 1 -1','65 I 1 -1')
bad('76 L 75 68','76 L 75 77777')
bad('1006 N 1005 1004','1006 N 1000 1004')
