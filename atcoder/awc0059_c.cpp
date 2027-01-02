#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;cin>>N>>M;vector<long long>A(N+1);for(int i=1;i<=N;i++)cin>>A[i];
vector<long long>d(N+2,0);
for(int j=0;j<M;j++){int l,r;cin>>l>>r;d[l]++;d[r+1]--;}
long long cur=0;for(int i=1;i<=N;i++){cur+=d[i];cout<<A[i]*cur<<(i==N?'\n':' ');}
return 0;}
