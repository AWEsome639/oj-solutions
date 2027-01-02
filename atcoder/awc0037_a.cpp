#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long mx=0; int cnt=0;
 for(int i=0;i<N;i++){ long long a; cin>>a;
   if(a>mx){ mx=a; cnt=1; } else if(a==mx) cnt++; }
 cout<<(cnt==1? mx: 0)<<"\n"; return 0;}
