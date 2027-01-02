#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long> A(N);for(auto&x:A)cin>>x;
long long f0=0,f1=A[0];
for(int i=1;i<N;i++){long long nx=max(f1,f0+A[i]);f0=f1;f1=nx;}
cout<<f1<<"\n";return 0;}
