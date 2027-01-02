#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long K; if(!(cin>>N>>K)) return 0;
 long long mx=-1;
 for(int i=0;i<N;i++){ long long t; cin>>t; if(t>mx) mx=t; }
 cout<<mx+K<<"\n"; return 0;}
