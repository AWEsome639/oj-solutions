#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){char s[105];scanf("%s",s);int n=(int)strlen(s);int ans=n;
 for(char c='a';c<='z';c++){
  int best=0,cur=0;
  for(int i=0;i<n;i++){if(s[i]==c){best=max(best,cur);cur=0;}else cur++;}
  best=max(best,cur);ans=min(ans,best);
 }
 printf("%d\n",ans);return 0;}
