#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,K;cin>>N>>K;int ans=0,prev=0;
for(int i=0;i<N;i++){int a;cin>>a;int pass=a>=K;if(pass&&!prev)ans++;prev=pass;}
cout<<ans<<"\n";return 0;}
