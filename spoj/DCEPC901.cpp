#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){ll n;int k;if(scanf("%lld %d",&n,&k)!=2)return 0;ll A=1%n,B=0;string out;char buf[24];while(k--){int p;ll x;scanf("%d %lld",&p,&x);if(p==0)B=(B+x)%n;else{A=A*x%n;B=B*x%n;}ll g=mygcd(A,n);int l=sprintf(buf,"%lld\n",n/g);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
