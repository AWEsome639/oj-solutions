#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
long long prev=0, ans=0;
for(int i=0;i<N;i++){
  long long a; cin>>a;
  if(a>prev) ans += a-prev;
  prev=a;
}
cout<<ans<<'\n';
return 0;}
