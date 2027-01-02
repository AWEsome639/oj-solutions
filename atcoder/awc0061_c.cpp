#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;long long K;cin>>N>>K;vector<long long> A(N+1);for(int i=1;i<=N;i++)cin>>A[i];
vector<long long> f(N+1,0);
for(int i=1;i<=N;i++){long long take=A[i]+((long long)i-K-1>=0?f[max(0LL,(long long)i-K-1)]:0);f[i]=max(f[i-1],take);}
cout<<f[N]<<"\n";return 0;}
