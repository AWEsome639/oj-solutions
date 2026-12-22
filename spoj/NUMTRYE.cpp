#include <bits/stdc++.h>
using namespace std;
int main(){const int LIM=1000000;vector<bool> comp(LIM+1,false);vector<int> primes;for(int i=2;i<=LIM;i++){if(!comp[i]){primes.push_back(i);if((long long)i*i<=LIM)for(long long j=(long long)i*i;j<=LIM;j+=i)comp[(size_t)j]=true;}}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*14);char buf[24];while(T--){unsigned long long n;scanf("%llu",&n);unsigned long long ans=1;for(int p: primes){unsigned long long pp=(unsigned long long)p*p;if(pp>n)break;if(n%p==0){ans=ans*((p+1)%1000000007ULL)%1000000007ULL;while(n%p==0)n/=(unsigned long long)p;}}if(n>1)ans=ans*((n+1)%1000000007ULL)%1000000007ULL;int l=sprintf(buf,"%llu\n",ans);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
