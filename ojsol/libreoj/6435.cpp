#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
LL gcd(LL a,LL b){ while(b){ LL t=a%b; a=b; b=t;} return a; }
const int N=300005, LOG=20;
int n,lk[N];
int f[N][LOG+1]; LL g[N][LOG+1];
LL get(int x,int l){
  if(lk[x]<=l) return x-l;
  LL res=x-lk[x]; LL s=1; x=lk[x];
  for(int i=LOG;i>=0;i--){
    if(f[x][i]>=l){
      res+=s*(x-f[x][i])+g[x][i];
      s+=1<<i; x=f[x][i];
    }
  }
  if(x>l) res+=s*(x-l)+(x-l);
  return res;
}
int main(){
  ios::sync_with_stdio(false); cin.tie(nullptr);
  cin>>n;
  for(int i=2;i<=n;i++) cin>>lk[i];
  for(int i=0;i<=n;i++) for(int j=0;j<=LOG;j++) f[i][j]=1;
  f[n][0]=lk[n]; g[n][0]=n-lk[n];
 for(int i=n-1;i>=2;i--){
    f[i][0]=min(f[i+1][0],lk[i]);
    g[i][0]=i-f[i][0];
  }
  for(int j=1;j<=LOG;j++)
    for(int i=1;i<=n;i++){
      int mid=f[i][j-1];
      f[i][j]=f[mid][j-1];
      g[i][j]=g[i][j-1]+g[mid][j-1]+(LL)(1<<(j-1))*(f[i][j-1]-f[i][j]);
    }
  int Q; cin>>Q;
  while(Q--){
    int l,r,x; cin>>l>>r>>x;
    LL fz=get(x,l)-get(x,r+1), fm=r-l+1;
    LL gg=gcd(fz,fm); fz/=gg; fm/=gg;
    cout<<fz<<'/'<<fm<<'\n';
  }
  return 0;
}
