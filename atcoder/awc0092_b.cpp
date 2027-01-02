#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long L,T; if(!(cin>>N>>L>>T)) return 0;
 for(int i=0;i<N;i++){
   long long X,V; cin>>X>>V;
   __int128 y = (__int128)X + (__int128)V*T;
   __int128 P = 2*(__int128)L;
   __int128 r = y % P; if(r<0) r += P;
   if(r > (__int128)L) r = P - r;
   cout<<(long long)r<<"\n";
 }
 return 0;}
