#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,M;cin>>N>>M;vector<long long> p(N+1,0);for(int i=1;i<=N;i++){long long a;cin>>a;p[i]=p[i-1]+a;}
long long mx=LLONG_MIN,mn=LLONG_MAX;
for(int j=0;j<M;j++){int l,r;cin>>l>>r;long long s=p[r]-p[l-1];if(s>mx)mx=s;if(s<mn)mn=s;}
cout<<mx-mn<<"\n";return 0;}
