#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,Q; if(!(cin>>N>>M>>Q)) return 0;
 vector<int> pos; vector<char> ch;
 for(int i=0;i<M;i++){ int p; char c; cin>>p>>c; pos.push_back(p-1); ch.push_back(c); }
 string out;
 for(int j=0;j<Q;j++){ string t; cin>>t; bool ok=true;
   for(int i=0;i<M;i++) if(t[pos[i]]!=ch[i]) { ok=false; break; }
   out += ok? "Yes\n":"No\n"; }
 cout<<out; return 0;}
