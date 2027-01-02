#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,Q;cin>>N>>Q;vector<long long>d(N+2,0);
for(int j=0;j<Q;j++){int l,r;long long c;cin>>l>>r>>c;d[l]+=c;d[r+1]-=c;}
long long cur=0;for(int i=1;i<=N;i++){cur+=d[i];cout<<cur<<(i==N?'\n':' ');}
return 0;}
