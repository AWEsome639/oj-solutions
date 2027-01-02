#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;long long r=0,w=0,q=0;
for(int i=0;i<N;i++){char c;cin>>c;if(c=='R')r++;else if(c=='W')w++;else q++;}
long long d=llabs(r-w);
long long ans=(q<=d)?(d-q):((q-d)%2);
cout<<ans<<"\n";return 0;}
