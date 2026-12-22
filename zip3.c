/* zipped quadratic-residue colourings of Z_{zp}: c(x)=s[x mod z]*(x/p), multiples of p free (subgroup H, size z).
   Valid iff (i) every k-AP with d mod p !=0 is non-mono ignoring its (<=1) term in H, (ii) every k-AP with p|d, d!=0 mod zp, a notin H is non-mono.
   Then delta_k <= 1/(2(k-1)(zp+z)).  usage: zip3 K P0 P1 zmax  (prints, for each prime p in [P0,P1], the first valid (z,s); s bit j = 1 means class j negative).
   Search code only: the results are checked by check.py and brute.c. A run counts the (at most one) H term as either colour. */
int printf(const char*,...);void*malloc(unsigned long long);void*calloc(unsigned long long,unsigned long long);int atoi(const char*);int fflush(void*);
typedef long long I;
static signed char*x;static int*spf;
static int pw(I a,int e,int p){I r=1;a%=p;while(e){if(e&1)r=r*a%p;a=a*a%p;e>>=1;}return r==1?1:-1;}
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(int c,char**v){int K=atoi(v[1]),P0=atoi(v[2]),P1=atoi(v[3]),ZM=atoi(v[4]);spf=calloc(P1+1,4);x=malloc(P1+1);
 for(int i=2;i<=P1;i++)if(!spf[i])for(I j=i;j<=P1;j+=i)if(!spf[j])spf[j]=i;
 for(int p=P0|1;p<=P1;p+=2){if(spf[p]!=p||p<=K)continue;
  x[0]=0;x[1]=1;int n,run=1;for(n=2;n<p;n++){int q=spf[n];x[n]=q==n?pw(n,(p-1)/2,p):x[q]*x[n/q];if(x[n]==x[n-1]){if(++run>=K)break;}else run=1;} if(n<p)continue;
  for(int z=1;z<=ZM;z++){if(gcd(z,p)!=1)continue;
   for(int s=0;s<(1<<(z-1));s++){int ok=1;
    /* (ii) */ if(z>1)for(int e=1;e<z&&ok;e++)for(int st=0;st<z&&ok;st++){int a=0,b=0;for(int i=0;i<K;i++){int cl=(st+e*i)%z;if(s>>cl&1)a=1;else b=1;}if(!(a&&b))ok=0;}
    if(z==1)ok=1;
    for(int e=0;e<z&&ok;e++){int g=gcd(e,z);int zz=z/g;for(int st=0;st<g&&ok;st++){
      int last=0,run=0,wl=0,zc=st,ip=0;I N=(I)zz*p+2*K;
      for(I i=0;i<N;i++){int t=ip?((s>>zc&1)?-x[ip]:x[ip]):0;
        if(!t){run++;wl=1;}else{if(t==last||last==0)run++;else run=1+wl;last=t;wl=0;}
        if(run>=K){ok=0;break;} if(++ip==p)ip=0; zc+=e;if(zc>=z)zc-=z;}}}
    if(ok){printf("K=%d p=%d z=%d s=%d m=%lld m+z=%lld\n",K,p,z,s,(I)z*p,(I)z*p+z);fflush(0);break;}
   }}}
 return 0;}
