#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
string S,T; cin>>S>>T;
string R; R.reserve(N);
bool bad=false;
for(int i=0;i<N;i++){
  char a=S[i], b=T[i];
  if(a=='?'&&b=='?') R.push_back('?');
  else if(a=='?') R.push_back(b);
  else if(b=='?') R.push_back(a);
  else if(a==b) R.push_back(a);
  else { R.push_back('!'); bad=true; }
}
cout<<R<<'\n';
cout<<(bad?"Yes":"No")<<'\n';
return 0;}
