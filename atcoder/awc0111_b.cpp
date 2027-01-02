#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll g2(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){ll N;int M;cin>>N>>M;vector<ll>s(M);for(auto&x:s)cin>>x;
 sort(s.begin(),s.end());
 ll g=0;
 for(int i=0;i<M;i++){ll nx=s[(i+1)%M];ll gap=(nx-s[i]+N)%N;if(gap==0)gap=N;g=max(g,gap);}
 ll L=N-g;ll r=(L+1)/2; // ceil(L/2)
 ll p=r*360,q=N;ll gg=g2(p,q);p/=gg;q/=gg;
 cout<<p<<"/"<<q<<endl;return 0;}
