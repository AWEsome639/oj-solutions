#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll pw(ll a,ll b,ll m){ll r=1%m;a%=m;while(b){if(b&1)r=(__int128)r*a%m;a=(__int128)a*a%m;b>>=1;}return r;}
int main(){ll g,P;if(scanf("%lld %lld",&g,&P)!=2)return 0;int n;scanf("%d",&n);
 ll ord=P-1;
 ll m=sqrt((long double)ord);while(m*m<ord)m++;while(m>0&&(m-1)*(m-1)>=ord)m--;
 unordered_map<ll,int> baby;baby.reserve((size_t)m*2+10);
 ll cur=1%P;
 for(ll j=0;j<m;j++){if(!baby.count(cur))baby[cur]=(int)j;cur=(__int128)cur*g%P;}
 ll gm=pw(g,m,P);ll factor=pw(gm,P-2,P);
 string out;out.reserve((size_t)n*12);
 for(int q=0;q<n;q++){ll A,B;scanf("%lld %lld",&A,&B);
   ll a=-1;ll c=A%P;
   for(ll i=0;i<=m;i++){auto it=baby.find(c);if(it!=baby.end()){a=(i*m+it->second)%ord;break;}c=(__int128)c*factor%P;}
   ll K=pw(B%P,a,P);
   out+=to_string(K);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
