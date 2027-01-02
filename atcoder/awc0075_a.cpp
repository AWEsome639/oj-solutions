#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
vector<long long> R(N);
for(int i=0;i<N;i++) cin>>R[i];
long long ans=0;
for(int i=0;i+2<N;i++){
  long long a=R[i], b=R[i+1], c=R[i+2];
  if((a<b && b>c) || (a>b && b<c)) ans++;
}
cout<<ans<<'\n';
return 0;}
