#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long X;cin>>N>>X;vector<long long>A(N);for(auto&x:A)cin>>x;
long long d=X;
for(int i=0;i<N;i++){long long b=A[i];
 if(i>=1&&i<=N-2&&A[i-1]==A[i+1]&&A[i-1]!=A[i])b=0;
 d^=b;}
cout<<d<<"\n";return 0;}
