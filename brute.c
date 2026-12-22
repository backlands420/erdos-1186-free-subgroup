/* second verifier, separate code: brute force over all (a,d) in Z_m x Z_m, d != 0 (mod m).
   colour: col(x) = 0 if p|x ; else sg(x mod z) * eul(x), eul by repeated squaring. Requirement: if p !| d, the non-H terms take both colours;
   if p | d, a not in H, terms take both colours. Prints count of violations.  vc k p z sbits */
int printf(const char*,...);int atoi(const char*);void*malloc(unsigned long long);
typedef long long I;
int main(int c,char**v){int k=atoi(v[1]);I p=atoi(v[2]);int z=atoi(v[3]),s=atoi(v[4]);I m=z*p;signed char*col=malloc(m);
 for(I x=0;x<m;x++){if(x%p==0){col[x]=0;continue;}I r=1,b=x%p,e=(p-1)/2;while(e){if(e&1)r=r*b%p;b=b*b%p;e>>=1;}int l=(r==1)?1:-1;col[x]=((s>>(x%z))&1)?-l:l;}
 I bad=0,checked=0;
 for(I d=1;d<m;d++)for(I a=0;a<m;a++){if(d%p==0&&a%p==0)continue;int pl=0,mi=0;I y=a;for(int i=0;i<k;i++){pl|=col[y]>0;mi|=col[y]<0;y+=d;if(y>=m)y-=m;}checked++;if(!(pl&&mi))bad++;}
 printf("k=%d m=%lld checked=%lld bad=%lld\n",k,m,checked,bad);return 0;}
