#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 long long mn=LLONG_MAX, mx=LLONG_MIN;
 for(int i=0;i<N;i++){ long long x; cin>>x; if(x<mn) mn=x; if(x>mx) mx=x; }
 cout<<2*(mx-mn)<<"\n"; return 0;}
