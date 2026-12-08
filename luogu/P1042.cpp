#include <cstdio>
#include <string>
static char s[100005];static int len=0;
static void solve(int k){int a=0,b=0;
 for(int i=0;i<len;i++){if(s[i]=='W')a++;else b++;
  if((a>=k||b>=k)&&(a>b?a-b:b-a)>=2){printf("%d:%d\n",a,b);a=0;b=0;}}
 printf("%d:%d\n",a,b);}
int main(){int c;while((c=getchar())!=EOF){if(c=='E')break;if(c=='W'||c=='L')s[len++]=(char)c;}
solve(11);printf("\n");solve(21);return 0;}
