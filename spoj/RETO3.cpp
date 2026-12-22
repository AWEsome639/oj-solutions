#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<vector<ll>> a(n,vector<ll>(n));int zr=-1,zc=-1;for(int i=0;i<n;i++)for(int j=0;j<n;j++){scanf("%lld",&a[i][j]);if(a[i][j]==0){zr=i;zc=j;}}
 if(n==1){puts("1");return 0;}
 ll target=-1;for(int i=0;i<n;i++){if(i==zr)continue;ll s=0;for(int j=0;j<n;j++)s+=a[i][j];target=s;break;}
 ll rowz=0;for(int j=0;j<n;j++)rowz+=a[zr][j];ll ans=target-rowz;
 if(ans<=0){puts("-1");return 0;}
 a[zr][zc]=ans;bool ok=true;
 for(int i=0;i<n;i++){ll s=0;for(int j=0;j<n;j++)s+=a[i][j];if(s!=target)ok=false;}
 for(int j=0;j<n;j++){ll s=0;for(int i=0;i<n;i++)s+=a[i][j];if(s!=target)ok=false;}
 ll d1=0,d2=0;for(int i=0;i<n;i++){d1+=a[i][i];d2+=a[i][n-1-i];}
 if(d1!=target||d2!=target)ok=false;
 printf("%lld\n",ok?ans:-1);return 0;}
