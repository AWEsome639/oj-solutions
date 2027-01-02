#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<long long> T(N);
 for(int i=0;i<N;i++) cin>>T[i];
 long long mn=LLONG_MAX, mx=-1;
 for(int i=1;i<N;i++){ long long d=T[i]-T[i-1]; if(d<mn) mn=d; if(d>mx) mx=d; }
 cout<<mn<<" "<<mx<<"\n"; return 0;}
