#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;cin>>N>>M;vector<ll>P(N),Q(N);for(auto&x:P)cin>>x;for(auto&x:Q)cin>>x;
 vector<ll>d(N);for(int i=0;i<N;i++)d[i]=P[i]-Q[i];
 for(int j=0;j<M;j++){int k;cin>>k;ll s=0;for(int t=0;t<k;t++){int c;cin>>c;s+=d[c-1];}cout<<s<<"\n";}
 return 0;}
