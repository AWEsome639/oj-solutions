#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,M;cin>>N>>M;vector<vector<long long>> A(N,vector<long long>(M));
for(int i=0;i<N;i++)for(int j=0;j<M;j++)cin>>A[i][j];
long long best=-1;int bi=0;
for(int i=0;i<N;i++){long long v=0;for(int j=1;j<M;j++)v+=llabs(A[i][j]-A[i][j-1]);
 if(v>best){best=v;bi=i;}}
cout<<bi+1<<"\n";return 0;}
