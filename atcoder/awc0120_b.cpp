#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K,D;cin>>N>>K>>D;vector<ll>pre(N+1,0);
 for(int i=1;i<=N;i++){ll a;cin>>a;pre[i]=pre[i-1]+a;}
 int lo=max(1,D-K+1), hi=min(D,N-K+1);
 ll best=LLONG_MIN;bool has=false;
 for(int l=lo;l<=hi;l++){ll s=pre[l+K-1]-pre[l-1];if(!has||s>best){best=s;has=true;}}
 cout<<best<<endl;return 0;}
