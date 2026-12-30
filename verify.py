#!/usr/bin/env python3
"""Independent verifier (implementation 1): literal difference sets."""
import json, copy, sys
W=json.load(open('witnesses.json'))
def check(w):
    A,B=w['A'],w['B']
    assert len(A)==w['a'] and len(B)==w['b'], 'sizes'
    assert A==sorted(set(A)) and B==sorted(set(B)), 'distinct sorted'
    assert A[0]==0 and B[0]==0, 'normalised min 0'
    span=max(max(A),max(B))
    assert span==w['span'] and w['N']==span+1, 'span/N'
    dA=[y-x for i,x in enumerate(A) for y in A[i+1:]]
    dB=[y-x for i,x in enumerate(B) for y in B[i+1:]]
    assert len(set(dA))==len(dA), 'A not Sidon'
    assert len(set(dB))==len(dB), 'B not Sidon'
    assert not (set(dA)&set(dB)), 'common positive difference'
    assert len(dA)+len(dB)==w['value']==w['a']*(w['a']-1)//2+w['b']*(w['b']-1)//2
    # shifted copy lives in {1..N}
    assert all(1<=x+1<=w['N'] for x in A+B)
    return True
for w in W:
    check(w); print(f"L({w['a']},{w['b']}) <= {w['N']}  value {w['value']}  OK")
# negative controls: each mutation must be rejected
bad=0
for w in W:
    for mut in ('move','dup','span','value'):
        u=copy.deepcopy(w)
        if mut=='move': u['A'][1]+=1
        elif mut=='dup': u['B'][1]=u['B'][0]
        elif mut=='span': u['span']-=1; u['N']-=1
        else: u['value']+=1
        try:
            check(u)
        except AssertionError:
            bad+=1
        else:
            # a moved mark could in principle stay valid only if still Sidon/disjoint
            # with same span; count it as a failed control only if it truly passes
            print('CONTROL PASSED UNEXPECTEDLY',w['a'],w['b'],mut); sys.exit(1)
print(f'negative controls rejected: {bad}/{4*len(W)}')
print('ALL PASS')
