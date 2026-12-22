#include <bits/stdc++.h>
using namespace std;
int main(){const int B=8000000;vector<bool> comp(B+1,false);vector<int> primes;primes.reserve(600000);for(int i=2;i<=B;i++){if(!comp[i]){primes.push_back(i);if((long long)i*i<=B)for(long long j=(long long)i*i;j<=B;j+=i)comp[(size_t)j]=true;}}
 vector<long long> vals;vals.reserve(1600000);
 int P=primes.size();
 for(int i=0;i<P;i++){long long p=primes[i];if(p*p>B)break;for(int j=i+1;j<P;j++){long long q=primes[j];if(p*q>B)break;vals.push_back(p*q);}if(p*p*p<=B)vals.push_back(p*p*p);}
 sort(vals.begin(),vals.end());
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*12);char buf[24];while(T--){int n;scanf("%d",&n);int l=sprintf(buf,"%lld\n",vals[n-1]);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);fprintf(stderr,"count=%zu\n",vals.size());return 0;}
