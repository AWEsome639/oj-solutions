#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>A(N),B(N),F(N),r(N);
long long D=0,totA=0;
for(int i=0;i<N;i++){cin>>A[i]>>B[i];F[i]=A[i]/B[i];r[i]=A[i]%B[i];D+=F[i]+(r[i]>0?1:0);totA+=A[i];}
if(K>=D){cout<<totA<<"\n";return 0;}
auto cntge=[&](long long v){long long c=0;for(int i=0;i<N;i++){if(B[i]>=v)c+=F[i];if(r[i]>0&&r[i]>=v)c++;}return c;};
long long lo=0,hi=1000000000LL;
while(lo<hi){long long mid=(lo+hi+1)/2;if(cntge(mid)>=K)lo=mid;else hi=mid-1;}
long long v=lo;
long long cntGt=0,sumGt=0;
for(int i=0;i<N;i++){if(B[i]>v){cntGt+=F[i];sumGt+=F[i]*B[i];}if(r[i]>0&&r[i]>v){cntGt++;sumGt+=r[i];}}
long long ans=sumGt+(K-cntGt)*v;
cout<<ans<<"\n";return 0;}
