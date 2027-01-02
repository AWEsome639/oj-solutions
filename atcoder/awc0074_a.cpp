#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
for(int i=0;i<N;i++){
  long long L,T; cin>>L>>T;
  long long q=L/T, r=L%T;
  if(r>0 && r >= T/2) q++;
  cout<<q<<'\n';
}
return 0;}
