#include <bits/stdc++.h>
using namespace std;
int main(){const int LIM=1000000;vector<bool> comp(LIM+1,false);vector<int> primes;for(int i=2;i<=LIM;i++){if(!comp[i]){primes.push_back(i);if((long long)i*i<=LIM)for(long long j=(long long)i*i;j<=LIM;j+=i)comp[(size_t)j]=true;}}
 string out;out.reserve(1<<20);char buf[24];unsigned long long n;while(scanf("%llu",&n)==1){for(int p:primes){if((unsigned long long)p*p>n)break;if(n%p==0){int l=sprintf(buf,"%d\n",p);out.append(buf,l);while(n%p==0)n/=p;}}if(n>1){int l=sprintf(buf,"%llu\n",n);out.append(buf,l);}if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
