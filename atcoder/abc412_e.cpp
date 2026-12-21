#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
int main(){ll L,R;scanf("%lld %lld",&L,&R);
 if(L==R){printf("1\n");return 0;}
 ll maxp=(ll)sqrtl((long double)R)+2;
 int N=(int)maxp; vector<char> comp(N+1,0); vector<int> primes;
 for(int i=2;i<=N;i++){ if(!comp[i]){ primes.push_back(i); if((ll)i*i<=N) for(ll j=(ll)i*i;j<=N;j+=i) comp[(int)j]=1; } }
 ll len=R-L; vector<char> ok((size_t)len,1); ll lo=L+1;
 for(size_t k=0;k<primes.size();k++){ ll p=primes[k]; ll pp=p*p; if(pp>R) break; ll start=max(pp,(lo+p-1)/p*p); for(ll j=start;j<=R;j+=p) ok[(size_t)(j-lo)]=0; }
 ll cnt=0; for(ll i=0;i<len;i++) if(ok[(size_t)i]) cnt++;
 for(size_t k=0;k<primes.size();k++){ lll v=(lll)primes[k]*primes[k]; while(v<=R){ if(v>L) cnt++; v*=primes[k]; } }
 printf("%lld\n",cnt+1); return 0; }
