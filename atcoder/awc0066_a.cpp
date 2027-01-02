#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,Q;cin>>N>>Q;vector<long long> A(N);for(auto&x:A)cin>>x;
for(int j=0;j<Q;j++){int b;cin>>b;b--;if(b==N-1){A[b]=0;}else{A[b+1]+=A[b];A[b]=0;}}
for(int i=0;i<N;i++)cout<<A[i]<<(i+1<N?" ":"\n");return 0;}
