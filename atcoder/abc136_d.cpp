#include <cstdio>
#include <cstring>
#include <vector>
int main(){
  static char s[100005];
  if(scanf("%100004s", s)!=1) return 0;
  int n=(int)strlen(s);
  std::vector<long long> ans(n,0);
  int i=0;
  while(i<n){
    if(s[i]=='L'){ i++; continue; }
    int j=i; while(j<n && s[j]=='R') j++;
    int k=j; while(k<n && s[k]=='L') k++;
    int r=j-i, l=k-j;
    if(l==0){ ans[j-1]+=r; i=j; continue; }
    ans[j-1]+= (r+1)/2 + l/2;
    ans[j]  += r/2 + (l+1)/2;
    i=k;
  }
  for(int t=0;t<n;t++) printf("%lld%c", ans[t], t+1<n?' ':'\n');
  return 0;
}
