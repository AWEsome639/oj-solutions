#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long W; if(!(cin>>N>>W)) return 0;
 for(int i=0;i<N;i++){ long long v; cin>>v; if(v<=W) W+=v; }
 cout<<W<<"\n"; return 0;}
