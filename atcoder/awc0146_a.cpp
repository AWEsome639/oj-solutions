#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,q;ll M;scanf("%d %lld %d",&n,&M,&q);
vector<ll> pos(n+1);vector<int> u(n+1),f(n+1);
for(int i=1;i<=n;i++){scanf("%lld %d %d",&pos[i],&u[i],&f[i]);}
for(int j=0;j<q;j++){int d;char c[4];scanf("%d %s",&d,c);
if(c[0]=='+'){int nt=7-f[d];int nf=u[d];u[d]=nt;f[d]=nf;pos[d]++;}
else{int nt=f[d];int nf=7-u[d];u[d]=nt;f[d]=nf;pos[d]--;} }
for(int i=1;i<=n;i++)printf("%lld %d\n",pos[i],u[i]);return 0;}
