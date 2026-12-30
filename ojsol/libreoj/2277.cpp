#include <bits/stdc++.h>
using namespace std;
static const int MOD=998244353;
int C[64][64], dp[64][64][64];
long long X[10005],Y[10005],Z[10005];
int cx[10005],cy[10005],cz[10005],f[10005],id[10005];
static int pc(long long x){int c=0;while(x){c++;x-=x&(-x);}return c;}
int main(){
 ios::sync_with_stdio(false); cin.tie(nullptr);
 long long N,M,R; int O;
 cin>>N>>M>>R>>O;
 C[0][0]=1;
 for(int i=1;i<=62;i++){
   C[i][0]=1;
   for(int j=1;j<=i;j++) C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;
 }
 dp[0][0][0]=1;
 for(int i=0;i<=62;i++)for(int j=0;j<=62;j++)for(int k=0;k<=62;k++){
   if(!(i+j+k)) continue;
   for(int h=1;h<=i;h++) dp[i][j][k]=(dp[i][j][k]+(long long)dp[i-h][j][k]*C[i][h])%MOD;
   for(int h=1;h<=j;h++) dp[i][j][k]=(dp[i][j][k]+(long long)dp[i][j-h][k]*C[j][h])%MOD;
   for(int h=1;h<=k;h++) dp[i][j][k]=(dp[i][j][k]+(long long)dp[i][j][k-h]*C[k][h])%MOD;
 }
 int cn=pc(N),cm=pc(M),cr=pc(R);
 int ans=dp[cn][cm][cr];
 int idx=0;
 for(int i=1;i<=O;i++){
   cin>>X[i]>>Y[i]>>Z[i];
   cx[i]=pc(X[i]); cy[i]=pc(Y[i]); cz[i]=pc(Z[i]);
   if((X[i]&N)==X[i]&&(Y[i]&M)==Y[i]&&(Z[i]&R)==Z[i]) id[++idx]=i;
 }
 sort(id+1,id+idx+1,[&](int a,int b){
   if(X[a]!=X[b]) return X[a]<X[b];
   if(Y[a]!=Y[b]) return Y[a]<Y[b];
   return Z[a]<Z[b];
 });
 for(int i=1;i<=idx;i++){
   int u=id[i];
   f[u]=(f[u]+MOD-dp[cx[u]][cy[u]][cz[u]])%MOD;
   ans=(ans+(long long)f[u]*dp[cn-cx[u]][cm-cy[u]][cr-cz[u]])%MOD;
   for(int k=i+1;k<=idx;k++){
     int v=id[k];
     if((X[u]&X[v])==X[u]&&(Y[u]&Y[v])==Y[u]&&(Z[u]&Z[v])==Z[u]){
       f[v]=(f[v]+(long long)f[u]*(MOD-dp[cx[v]-cx[u]][cy[v]-cy[u]][cz[v]-cz[u]]))%MOD;
     }
   }
 }
 cout<<ans<<"\n";
 return 0;
}
