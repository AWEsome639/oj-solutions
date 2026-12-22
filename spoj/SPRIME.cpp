#include <bits/stdc++.h>
using namespace std;
int main(){const int N=10000000;vector<bool> comp(N+1,false);vector<int> primes;for(int i=2;i<=N;i++){if(!comp[i]){primes.push_back(i);if((long long)i*i<=N)for(long long j=(long long)i*i;j<=N;j+=i)comp[j]=true;}}
 string out;out.reserve(1<<20);for(int idx=2;idx<=(int)primes.size();idx++){if(!comp[idx]){int v=primes[idx-1];if(v<N){out+=to_string(v);out+='\n';}}}fwrite(out.data(),1,out.size(),stdout);return 0;}
