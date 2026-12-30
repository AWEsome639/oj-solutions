#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){int n;scanf("%d",&n);char s[200005];scanf("%s",s);
 int w=0;for(int i=0;i<n;i++)if(s[i]=='.')w++;
 int b=0,best=w;
 for(int i=0;i<n;i++){
  if(s[i]=='#')b++;else w--;
  best=min(best,b+w);
 }
 printf("%d\n",best);return 0;}
