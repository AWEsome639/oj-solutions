#include <cstdio>
#include <vector>
#include <cstring>
int main(){int T; if(scanf("%d",&T)!=1)return 0; static char s[1000005]; while(T--){int n,k; scanf("%d %d",&n,&k); scanf("%s",s);
 std::vector<long long> p; p.push_back(0); for(int i=0;i<n;i++) if(s[i]=='1') p.push_back((long long)i+1); int m=(int)p.size()-1;
 long long ans=0;
 if(k==0){ for(int i=0;i<=m;i++){ long long l=p[i]+1; long long r=(i+1<=m)? p[i+1]-1 : n; long long len=r-l+1; if(len>0) ans+=len*(len+1)/2; } }
 else if(k<=m){ for(int st=1; st+k-1<=m; st++){ long long left=p[st]-p[st-1]; long long right=(st+k<=m)? p[st+k]-p[st+k-1] : (long long)n+1-p[st+k-1]; ans+=left*right; } }
 printf("%lld\n", ans);} return 0;}
