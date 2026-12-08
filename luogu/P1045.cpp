#include <cstdio>
#include <cstring>
#include <cmath>
typedef unsigned long long ull;
static const ull BASE=1000000000ULL;static const int LIMBS=56; // 56*9=504 digits
struct Big{ull d[64];int n;};
static void mul(const Big&a,const Big&b,Big&r){
 memset(r.d,0,sizeof(r.d));r.n=a.n+b.n;if(r.n>LIMBS)r.n=LIMBS;
 for(int i=0;i<a.n&&i<LIMBS;i++){ull carry=0;
  for(int j=0;j<b.n&&i+j<LIMBS;j++){ull cur=r.d[i+j]+(ull)a.d[i]*(ull)b.d[j]+carry;r.d[i+j]=cur%BASE;carry=cur/BASE;}
  int k=i+b.n;while(carry&&k<LIMBS){ull cur=r.d[k]+carry;r.d[k]=cur%BASE;carry=cur/BASE;k++;}}
 while(r.n>1&&r.d[r.n-1]==0)r.n--;}
int main(){int P;if(scanf("%d",&P)!=1)return 0;
Big base,res,tmp;memset(&base,0,sizeof(base));memset(&res,0,sizeof(res));
base.d[0]=2;base.n=1;res.d[0]=1;res.n=1;
int e=P;while(e){if(e&1){mul(res,base,tmp);res=tmp;}e>>=1;if(e){mul(base,base,tmp);base=tmp;}}
// subtract 1
int i=0;while(i<LIMBS&&res.d[i]==0){res.d[i]=BASE-1;i++;}if(i<LIMBS)res.d[i]--;
long long digits=(long long)(P*log10(2.0))+1;
printf("%lld\n",digits);
static char out[520];int idx=0;
for(int limb=LIMBS-1;limb>=0;limb--){char buf[16];snprintf(buf,sizeof(buf),"%09llu",(unsigned long long)res.d[limb]);
 for(int t=0;t<9;t++)out[idx++]=buf[t];}
int start=idx-500;for(int t=0;t<500;t++){putchar(out[start+t]);if((t+1)%50==0)putchar('\n');}
return 0;}
