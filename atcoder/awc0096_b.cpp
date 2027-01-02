#include <bits/stdc++.h>
using namespace std;
int N; long long S,K; vector<long long> E;
bool check(__int128 j){
  __int128 p=(__int128)S+j;
  for(int i=0;i<N-1;i++){ if(p<( __int128)E[i]) return false; p += E[i]; }
  return true;
}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 if(!(cin>>N>>S>>K)) return 0;
 E.assign(N-1,0);
 for(int i=0;i<N-1;i++) cin>>E[i];
 if(!check((__int128)K)){ cout<<-1<<"\n"; return 0; }
 long long lo=0, hi=K;
 while(lo<hi){ long long mid = lo + (hi-lo)/2; if(check((__int128)mid)) hi=mid; else lo=mid+1; }
 cout<<lo<<"\n"; return 0;}
