#include <bits/stdc++.h>
using namespace std;
int main(){const int LIM=31623;vector<bool> comp(LIM+1,false);vector<int> primes;for(int i=2;i<=LIM;i++){if(!comp[i]){primes.push_back(i);for(long long j=(long long)i*i;j<=LIM;j+=i)comp[j]=true;}}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*8);char buf[24];while(T--){long long n;if(scanf("%lld",&n)!=1)break;long long t=n;long long ans=1;for(int p:primes){if((long long)p*p>t)break;if(t%p==0){int cnt=0;while(t%p==0){t/=p;cnt++;}ans*=cnt+1;}}if(t>1)ans*=2;int l=sprintf(buf,"%lld\n",ans);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
