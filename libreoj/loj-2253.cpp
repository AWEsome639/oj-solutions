#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull; typedef long long ll;
const ll MOD=1000000007;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int D;
vector<vector<ll>> mul(const vector<vector<ll>>&A,const vector<vector<ll>>&B){vector<vector<ll>>C(D,vector<ll>(D,0));for(int i=0;i<D;i++)for(int k=0;k<D;k++)if(A[i][k]){ll a=A[i][k];for(int j=0;j<D;j++)C[i][j]=(C[i][j]+a*B[k][j])%MOD;}return C;}
int main(){ull N;int K;if(scanf("%llu %d",&N,&K)!=2)return 0;if(N==1){puts("1");return 0;}
 D=K+2;
 vector<vector<ll>> C(K+1,vector<ll>(K+1,0));for(int i=0;i<=K;i++){C[i][0]=C[i][i]=1;for(int j=1;j<i;j++)C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;}
 vector<vector<ll>> T(D,vector<ll>(D,0));
 T[0][0]=2;for(int t=0;t<=K;t++)T[0][t+1]=C[K][t];
 for(int j=0;j<=K;j++)for(int t=0;t<=j;t++)T[j+1][t+1]=C[j][t];
 ull e=N-2;
 vector<vector<ll>> P(D,vector<ll>(D,0));for(int i=0;i<D;i++)P[i][i]=1;
 vector<vector<ll>> B=T;
 while(e){if(e&1)P=mul(P,B);B=mul(B,B);e>>=1;}
 vector<ll> v(D,1);vector<ll> v2(D,0);
 for(int i=0;i<D;i++)for(int j=0;j<D;j++)v2[i]=(v2[i]+P[i][j]*v[j])%MOD;
 ll S=v2[0];
 ll ans=(S+pw((ll)(N%MOD),K))%MOD;
 printf("%lld\n",ans);return 0;}
