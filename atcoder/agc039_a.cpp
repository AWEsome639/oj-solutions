#include <cstdio>
#include <cstring>
#include <vector>
int main(){char s[105];long long k;if(scanf("%s %lld",s,&k)!=2)return 0;
int n=strlen(s);bool same=true;
for(int i=1;i<n;i++) if(s[i]!=s[0]) same=false;
if(same){ printf("%lld\n",(long long)n*k/2); return 0; }
// runs
std::vector<int> runs; int c=1;
for(int i=1;i<=n;i++){ if(i<n&&s[i]==s[i-1]) c++; else { runs.push_back(c); c=1; } }
long long ans=0;
if(s[0]==s[n-1] && runs.size()>1){
  long long a=runs.front(), b=runs.back();
  for(size_t i=1;i+1<runs.size();i++) ans+=(long long)(runs[i]/2)*k;
  ans+=(long long)((a+b)/2)*(k-1);
  ans+=a/2+b/2;
} else {
  for(int r:runs) ans+=(long long)(r/2)*k;
}
printf("%lld\n",ans);return 0;}
