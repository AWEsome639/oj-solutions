#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 long long L,C; int N; if(!(cin>>L>>N>>C)) return 0;
 long long battery=C, prev=0;
 bool ok=true;
 for(int i=0;i<N;i++){
   long long P,W; cin>>P>>W;
   long long need=P-prev;
   if(!ok){ continue; }
   if(battery<need){ ok=false; continue; }
   battery -= need;
   battery = min(C, battery+W);
   prev = P;
 }
 if(!ok){ cout<<-1<<"\n"; return 0; }
 long long need=L-prev;
 if(battery<need){ cout<<-1<<"\n"; return 0; }
 cout<<battery-need<<"\n"; return 0;}
