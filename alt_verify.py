seq=[int(x) for x in open('witness.txt') if x.strip()]
# independent check: sieve primes to 40000, trial-divide every 97th term and endpoints
N=40000; bs=bytearray(b'\x01')*(N+1); bs[0:2]=b'\x00\x00'
for i in range(2,int(N**.5)+1):
    if bs[i]: bs[i*i::i]=b'\x00'*len(bs[i*i::i])
primes=[i for i in range(N+1) if bs[i]]
def td(n):
    for p in primes:
        if p*p>n: return True
        if n%p==0: return False
    return True
sample=seq[::97]+[seq[0],seq[-1]]
assert all(td(x) for x in sample)
g=[b-a for a,b in zip(seq,seq[1:])]
assert all(x<=y for x,y in zip(g,g[1:]))
for k in (15953,16000,17000,17500):
    print(k,seq[k-1],round(seq[k-1]/k**2,6))
print('ALT PASS 455')
