"""Prepare the independent simulation equations at the specified geometry."""
import sys
from pathlib import Path
s=Path(__file__).with_name('finger.hpp').read_text()
s=s.replace("#include <input.hpp>", "")
s=s.replace("c(5e-7)", "c(2.5e-7)").replace("c(5.5e-14)", "c(2.75e-14)").replace("c(5e-14)","c(2.5e-14)").replace("rds=(p.rdsw","rds=2*(p.rdsw")
(Path(sys.argv[1])/'pair.hpp').write_text(s)
