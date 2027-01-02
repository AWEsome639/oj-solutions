#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 long long A,B; if(!(cin>>A>>B)) return 0;
 string T; cin>>T;
 long long cntR=0; for(char c:T) if(c=='R') cntR++;
 if(cntR!=A){ cout<<-1<<"\n"; return 0; }
 long long runs=0;
 for(size_t i=0;i<T.size();i++) if(T[i]=='R' && (i==0 || T[i-1]=='B')) runs++;
 long long ans = runs - (T[0]=='R'?1:0);
 cout<<ans<<"\n"; return 0;}
