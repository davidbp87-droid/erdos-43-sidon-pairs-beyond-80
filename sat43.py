import sys,time,itertools
sys.path.insert(0,'pysat_lib')
from pysat.solvers import Cadical195, Glucose4
from pysat.card import CardEnc, EncType
na,nb,M=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3])
# var(p,c) p=1..M c=0 A 1 B
def v(p,c): return (p-1)*2+c+1
clauses=[]
for p in range(1,M+1): clauses.append([-v(p,0),-v(p,1)])
top=2*M
for c,k in [(0,na-1),(1,nb-1)]:
    enc=CardEnc.equals(lits=[v(p,c) for p in range(1,M+1)],bound=k,top_id=top,encoding=EncType.seqcounter)
    clauses+=enc.clauses; top=enc.nv
# difference d: pairs are (0,d) meaning x_d colored, and (p,p+d)
for d in range(1,M+1):
    pairs=[]  # list of tuples of literals that must all be true for this pair occurrence
    for c in (0,1): pairs.append((v(d,c),))
    for p in range(1,M-d+1):
        for c in (0,1): pairs.append((v(p,c),v(p+d,c)))
    for a,b in itertools.combinations(pairs,2):
        # skip if same position forced both colors already / overlapping identical? still valid clause, dedupe lits
        lits=sorted(set(a+b))
        # if contains both colors of same p, clause is tautology-ish (already forbidden) skip
        s=set(lits); taut=False
        for x in lits:
            p=(x-1)//2+1; c=(x-1)%2
            if v(p,1-c) in s: taut=True
        if taut: continue
        clauses.append([-x for x in lits])
print('vars',top,'clauses',len(clauses),flush=True)
t0=time.time()
with Cadical195(bootstrap_with=clauses) as s:
    sat=s.solve()
    print('SAT' if sat else 'UNSAT',na,nb,M,'time',round(time.time()-t0,2),s.accum_stats(),flush=True)
    if sat:
        m=set(s.get_model())
        A=[0]+[p for p in range(1,M+1) if v(p,0) in m]
        B=[0]+[p for p in range(1,M+1) if v(p,1) in m]
        print('A',sorted(A)); print('B',sorted(B))
