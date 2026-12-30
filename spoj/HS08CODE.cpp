#include <cstdio>
#include <cmath>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    ull n,phi,sig; scanf("%llu %llu %llu",&n,&phi,&sig);
    lll N=n, S2=(lll)(sig-phi)/2 - 1, S1=(lll)sig - 1 - N - S2;
    // f(x) = x^3 - S1 x^2 + S2 x - N ; find first x with f(x) >= 0
    lll lo=1, hi=S1;
    while(lo<hi){
      lll mid=(lo+hi)/2;
      lll f = mid*mid*mid - S1*mid*mid + S2*mid - N;
      if(f>=0) hi=mid; else lo=mid+1;
    }
    ull p=(ull)lo;
    ull qr = n/p; lll sum=(lll)S1 - p;
    lll disc = sum*sum - 4*(lll)qr;
    long double sd = sqrtl((long double)disc);
    ull s=(ull)(sd+0.5);
    while((lll)s*s > disc) s--;
    while((lll)(s+1)*(s+1) <= disc) s++;
    ull q=(ull)((sum - s)/2), r=(ull)((sum + s)/2);
    ull a3[3]={p,q,r}; for(int i=0;i<3;i++) for(int j=i+1;j<3;j++) if(a3[i]>a3[j]){ull t=a3[i];a3[i]=a3[j];a3[j]=t;}
    printf("%llu %llu %llu\n", a3[0],a3[1],a3[2]);
  }
  return 0;
}
