#include <cstdio>
#include <vector>
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 std::vector<int> a(n); int mx=0;
 for(int i=0;i<n;i++){ scanf("%d",&a[i]); if(a[i]>mx) mx=a[i]; }
 std::vector<int> cnt(mx+1,0); for(int i=0;i<n;i++) cnt[a[i]]++;
 std::vector<char> bad(mx+1,0);
 for(int v=1;v<=mx;v++){ if(!cnt[v]) continue;
  if(cnt[v]>1) bad[v]=1;
  for(long long m=2LL*v;m<=mx;m+=v) if(cnt[m]) bad[m]=1;
 }
 int ans=0; for(int i=0;i<n;i++) if(!bad[a[i]]) ans++;
 printf("%d\n",ans); return 0;}
