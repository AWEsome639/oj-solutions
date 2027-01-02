#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,K;long long G;cin>>N>>K>>G;vector<long long> T(N);long long tot=0;
for(int i=0;i<N;i++){long long d;cin>>d>>T[i];tot+=T[i];}
long long w=0;for(int i=0;i<K;i++)w+=T[i];long long best=w;
for(int i=K;i<N;i++){w+=T[i];w-=T[i-K];if(w>best)best=w;}
cout<<G+tot-best<<"\n";return 0;}
