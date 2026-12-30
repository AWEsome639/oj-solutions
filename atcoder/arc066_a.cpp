#include <cstdio>
int cnt[100005];const long long MOD=1000000007;
int main(){int n;scanf("%d",&n);for(int i=0;i<n;i++){int a;scanf("%d",&a);cnt[a]++;}
 bool ok=true;
 for(int v=0;v<n;v++){
  int need;
  if(n%2==1){ if(v%2==0) need=(v==0)?1:2; else need=0; }
  else { if(v%2==1) need=2; else need=0; }
  if(cnt[v]!=need)ok=false;
 }
 if(!ok){puts("0");return 0;}
 long long ans=1;for(int i=0;i<n/2;i++)ans=ans*2%MOD;
 printf("%lld\n",ans);return 0;}
