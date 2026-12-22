# Independent check, written from the definition: colouring c of Z_m (m=z*p), c(x)=sigma[x%z]*legendre(x,p) via Euler's criterion (pow), H = multiples of p.
# (i) for d in 1..m-1 with d%p!=0 and every a: terms a+i*d (i<k) not in H contain both colours.
# (ii) for d%p==0, d%m!=0, a%p!=0: the k terms contain both colours.   usage: verify.py k p z sigma(bits, '-' where bit=1) part nparts
import sys, numpy as np
k,p,z,s,part,np_=map(int,sys.argv[1:7]); m=z*p
x=np.arange(m)
leg=np.array([0 if t%p==0 else (1 if pow(int(t),(p-1)//2,p)==1 else -1) for t in range(m)],dtype=np.int8)
sig=np.array([-1 if (s>>j)&1 else 1 for j in range(z)],dtype=np.int8)
c=(sig[x%z]*leg).astype(np.int8)   # 0 on H
bad=0
for d in range(1+part,m,np_):
    idx=(x[:,None]+d*np.arange(k)[None,:])%m
    v=c[idx]
    if d%p:
        hasp=(v==1).any(1); hasm=(v==-1).any(1)
        bad+=int((~(hasp&hasm)).sum())
    else:
        sel=(x%p)!=0
        w=v[sel]; bad+=int((~((w==1).any(1)&(w==-1).any(1))).sum())
print('k',k,'m',m,'part',part,'bad',bad)
