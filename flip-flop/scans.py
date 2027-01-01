from search import *
from confirm import confirm
results={};checks={}
for goal in jobs:
    t=time.monotonic()
    results[goal]=r=run(goal)
    print(goal,'corner',max(r['corners']),'search',r['local'],r['times'],r['cumulative'],'calls',time.monotonic()-t,flush=True)
    (w/'search.json').write_text(json.dumps(results,indent=1)+'\n')
    checks[goal]=confirm(r,goal)
    (w/'confirmed.json').write_text(json.dumps(checks,indent=1)+'\n')
from detail import details,challenge
more=details(results,checks)
more['control']=challenge(results)
(w/'detail.json').write_text(json.dumps(more,indent=1)+'\n')
