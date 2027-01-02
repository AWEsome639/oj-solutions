#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>A(N),B(M);
for(auto&x:A)cin>>x;for(auto&x:B)cin>>x;
vector<int>f(M,0);
for(int i=1;i<M;i++){int j=f[i-1];while(j>0&&B[i]!=B[j])j=f[j-1];if(B[i]==B[j])j++;f[i]=j;}
int j=0,ans=-1;
for(int i=0;i<N;i++){while(j>0&&A[i]!=B[j])j=f[j-1];if(A[i]==B[j])j++;
 if(j==M){ans=i-M+2;break;}}
cout<<ans<<"\n";return 0;}
