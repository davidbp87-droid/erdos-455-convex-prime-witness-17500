import sys
seq=[int(x) for x in open('witness.txt') if x.strip()]
def is_prime(n):
    if n<2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n%p==0: return n==p
    d=n-1; r=0
    while d%2==0: d//=2; r+=1
    for a in [2,3,5,7,11,13,17]:  # deterministic for n < 341,550,071,728,321
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(r-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def check(s):
    if any(not is_prime(x) for x in s): return False
    g=[b-a for a,b in zip(s,s[1:])]
    return all(x>0 for x in g) and all(x<=y for x,y in zip(g,g[1:]))
assert len(seq)==17500 and seq[0]==48857 and seq[-1]==1229313317
assert check(seq), 'witness failed'
# negative controls
bad=seq[:]; bad[100]+=2
assert not check(bad), 'mutation not detected'
bad2=seq[:]; bad2[500],bad2[501]=bad2[501],bad2[500]
assert not check(bad2), 'swap not detected'
print('PASS 455: 17500 primes, nondecreasing gaps, endpoint 1229313317; negative controls fail as required')
