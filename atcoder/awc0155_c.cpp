#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; if(scanf("%d %d",&N,&M)!=2)return 0;
 multiset<long long> A; for(int i=0;i<N;i++){long long a;scanf("%lld",&a);A.insert(a);}
 vector<long long> B(M); for(int i=0;i<M;i++) scanf("%lld",&B[i]);
 sort(B.begin(),B.end(),greater<long long>());
 long long ans=0;
 for(int i=0;i<M;i++){ auto it=A.lower_bound(B[i]);
  if(it==A.end()){ puts("-1"); return 0; }
  if(*it==B[i]) ans++;
  A.erase(it);
 }
 printf("%lld\n",ans); return 0;}
