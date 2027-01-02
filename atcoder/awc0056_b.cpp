#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,K;cin>>N>>K;vector<long long>A(N);for(auto&x:A)cin>>x;
vector<long long>save(N);
long long tot=0;
for(int i=0;i<N;i++){tot+=A[i];save[i]=A[i]-A[i]/2;}
sort(save.begin(),save.end(),greater<long long>());
for(int i=0;i<K;i++)tot-=save[i];
cout<<tot<<"\n";return 0;}
