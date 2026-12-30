#include <cstdio>
int main(){
  int N,K; scanf("%d %d",&N,&K);
  static int cnt[200005];
  for(int i=0;i<N;i++){ int a; scanf("%d",&a); cnt[a]++; }
  int mx=0, mx2=-1, nmx=0;
  for(int i=1;i<=K;i++){ if(cnt[i]>mx) mx=cnt[i]; }
  for(int i=1;i<=K;i++){ if(cnt[i]==mx) nmx++; else if(cnt[i]>mx2) mx2=cnt[i]; }
  if(mx2<0) mx2=0;
  int ans=0;
  for(int j=1;j<=K;j++){
    int m2 = (cnt[j]==mx) ? (nmx==1? mx2 : mx) : mx;
    if(cnt[j]+1>=m2) ans++;
  }
  printf("%d\n",ans);
  return 0;
}
