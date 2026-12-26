#!/usr/bin/env python3
"""Independent verifier (stdlib only).
- Python DLX recount (eligible moduli, period 72/144) for X=12 and X=24.
- Checks every system in data/systems24.txt: distinct moduli <=24,
  covers Z (checked over period 144), minimal (each class has a private
  residue), all 216 distinct.
- Negative controls: tampered system rejected."""
import math, re

def eligible(X):
    out=[]
    for n in range(2,X+1):
        ok=True
        m=n
        for p in range(2,n+1):
            if m%p==0:
                if p*p>X: ok=False
                while m%p==0: m//=p
        if ok: out.append(n)
    return out

def recount(X):
    mods=eligible(X); L=1
    for n in mods: L=math.lcm(L,n)
    masks={(n,r):sum(1<<t for t in range(r,L,n)) for n in mods for r in range(n)}
    full=(1<<L)-1; total=0
    def rec(chosen,used,forbidden,covered,ones):
        nonlocal total
        if covered==full:
            if all(masks[c]&ones for c in chosen): total+=1
            return
        if any(not (masks[c]&ones) for c in chosen): return
        t=((full&~covered)&-(full&~covered)).bit_length()-1
        options=[(n,t%n) for n in mods if n not in used and (n,t%n) not in forbidden]
        for i,opt in enumerate(options):
            m=masks[opt]
            rec(chosen+[opt],used|{opt[0]},forbidden|set(options[:i]),
                covered|m,(ones&~m)|(m&~covered))
    rec([],set(),set(),0,0)
    return total

def check_system(classes,L=144):
    mods=[n for n,r in classes]
    if len(set(mods))!=len(mods) or any(n<2 or n>24 for n in mods): return False
    cnt=[0]*L
    for n,r in classes:
        for t in range(r,L,n): cnt[t]+=1
    if any(c==0 for c in cnt): return False
    for n,r in classes:
        if not any(cnt[t]==1 for t in range(r,L,n)): return False
    return True

def main():
    assert recount(12)==24; print("python DLX recount F(12)=24")
    assert recount(24)==216; print("python DLX recount F(24)=216")
    systems=[]
    for line in open("data/systems24.txt"):
        classes=[(int(n),int(r)) for r,n in re.findall(r"(\d+)mod(\d+)",line)]
        assert check_system(classes),line
        systems.append(tuple(sorted(classes)))
    assert len(systems)==216 and len(set(systems))==216
    print("all 216 systems in data/systems24.txt valid, minimal, distinct")
    # negative controls
    bad=list(systems[0]); bad[0]=(bad[0][0],(bad[0][1]+1)%bad[0][0])
    assert not check_system(bad) or tuple(sorted(bad)) in systems
    assert not check_system(list(systems[0])[:-1])  # dropping a class breaks cover/minimality check
    assert not check_system([(2,0),(3,0),(4,1),(6,1),(12,11),(12,5)])  # repeated modulus
    print("negative controls rejected as required")
    print("ALL CHECKS PASS")
if __name__=="__main__":
    main()
