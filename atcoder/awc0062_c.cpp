#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;long long K,D;cin>>N>>K>>D;vector<long long> A(N),B(N);
for(int i=0;i<N;i++)cin>>A[i]>>B[i];
int lim=1<<N;vector<long long> sa(lim,0),sb(lim,0);long long ans=0;
for(int m=1;m<lim;m++){int b=__builtin_ctz(m);int p=m&(m-1);sa[m]=sa[p]+A[b];sb[m]=sb[p]+B[b];
 long long ex=sb[m]-K;if(ex<0)ex=0;long long v=sa[m]-D*ex;if(v>ans)ans=v;}
cout<<ans<<"\n";return 0;}
