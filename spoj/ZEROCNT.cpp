#include<cstdio>
typedef long long ll;
ll N,K,L,b[40],M[32][2][2][33],V[32][2][2][33];int I;
ll W(int p,int t){return t?N%(1LL<<(L-p))+1:1LL<<(L-p);}
ll F(int p,int t,int s,int z,int g){if(p==L)return 0;if(!t&&V[p][s][z][g]==I)return M[p][s][z][g];int u=t?b[p]:1;ll r=0;for(int d=0;d<=u;d++){int n=t&&d==b[p];if(!s&&!d)r+=F(p+1,n,0,0,0);else if(!s)r+=F(p+1,n,1,0,0);else if(!d){int q=z?g:(g+1)%K;r+=F(p+1,n,1,1,q)+(q==1%K?W(p+1,n):0);}else r+=F(p+1,n,1,0,g);}if(!t){V[p][s][z][g]=I;M[p][s][z][g]=r;}return r;}
int main(){while(scanf("%lld%lld",&N,&K)>0){K=K>32?32:K;L=0;while((1LL<<L)<=N)L++;for(int i=0;i<L;i++)b[i]=N>>(L-1-i)&1;++I;printf("%lld\n",F(0,1,0,0,0));}}
