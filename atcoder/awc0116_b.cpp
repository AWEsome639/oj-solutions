#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K;cin>>N>>K;vector<ll>A(N),B(N);for(auto&x:A)cin>>x;for(auto&x:B)cin>>x;
 ll base=0;vector<ll>d(N);
 for(int i=0;i<N;i++){base+=A[i];d[i]=B[i]-A[i];}
 sort(d.rbegin(),d.rend());
 for(int i=0;i<K;i++)base+=d[i];
 cout<<base<<endl;return 0;}
