#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; long long L,R,M;
if(!(cin>>N>>L>>R>>M)) return 0;
long long ans=0;
for(int i=0;i<N;i++){
  long long p,k; cin>>p>>k;
  if(p>=L && p<=R && k<=M) ans++;
}
cout<<ans<<'\n';
return 0;}
