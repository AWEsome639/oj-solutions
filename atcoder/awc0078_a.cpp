#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;
if(!(cin>>N>>M)) return 0;
vector<long long> R(N+1);
for(int i=1;i<=N;i++) cin>>R[i];
long long ok=0;
for(int j=0;j<M;j++){
  int f; long long s; cin>>f>>s;
  if(R[f]>=s){ R[f]-=s; ok++; }
}
cout<<ok<<'\n';
return 0;}
