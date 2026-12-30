#include <cstdio>
typedef long long ll;
static inline ll cnt(int n){
 if(n<1) return 0;
 static ll dp[10001][5];
 int mid=n/2;
 for(int r=0;r<n;r++) for(int c=0;c<5;c++) dp[r][c]=0;
 for(int r=0;r<n;r++){
  for(int c=0;c<5;c++){
   bool bad = (r==0&&c==2)||(r==mid&&(c==0||c==2||c==4))||(r==n-1&&c==2);
   if(bad){ dp[r][c]=0; continue; }
   if(r==0&&c==0){ dp[r][c]=1; continue; }
   ll v=0;
   if(r>0) v+=dp[r-1][c];
   if(c>0) v+=dp[r][c-1];
   if(v>2000000000000000000LL) v=2000000000000000000LL;
   dp[r][c]=v;
  }
 }
 return dp[n-1][4];
}
int main(){
 int T; if(scanf("%d",&T)!=1) return 0;
 while(T--){
  ll K; scanf("%lld",&K);
  int lo=4, hi=10000, ans=10000;
  while(lo<=hi){
   int mid=(lo+hi)>>1;
   if(cnt(mid)>=K){ ans=mid; hi=mid-1; } else lo=mid+1;
  }
  printf("%d\n",ans);
 }
 return 0;
}
