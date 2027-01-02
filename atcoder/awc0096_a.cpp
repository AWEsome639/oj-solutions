#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long cur=-1;
 for(int i=0;i<N;i++){ long long a,b; cin>>a>>b;
   if(cur<a) cur=a; cur+=b; }
 cout<<cur<<"\n"; return 0;}
