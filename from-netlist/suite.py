"""Serial harness. A line and, on success, a certificate per completed case."""
import json,sys
from pathlib import Path
import net,window
if __name__=='__main__':
    mode,dest=sys.argv[1:]
    if mode not in ('prove','check'):raise ValueError(mode)
    folder=Path(dest)
    if mode=='prove': folder.mkdir()
    for f in net.frozen():
        print(json.dumps(window.run(mode,f,folder/f.name)),flush=True)
