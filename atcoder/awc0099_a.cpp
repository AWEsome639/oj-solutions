#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long W; if(!(cin>>N>>W)) return 0;
 long long cnt=0;
 for(int i=0;i<N;i++){ long long c; cin>>c;
   if(W>=c){ W-=c; cnt++; } else { break; } }
 cout<<cnt<<"\n"; return 0;}
