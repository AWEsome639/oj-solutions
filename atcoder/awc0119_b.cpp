#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;cin>>N;ll ans=0;
 for(int i=2;i<=N;i++){ll b;cin>>b;ans+=b*(ll)(i-1);}
 cout<<ans<<endl;return 0;}
