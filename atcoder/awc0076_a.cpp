#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
long long S,P,R; int M;
if(!(cin>>S>>P>>R)) return 0;
cin>>M;
long long bal=S;
for(int i=0;i<M;i++){
  int e; long long v; cin>>e>>v;
  if(e==1) bal+=v; else bal-=v*P;
}
cout<<bal-R<<'\n';
return 0;}
