#include <cstdio>
#include <cstring>
int main(){char s[100005];scanf("%s",s);int n=(int)strlen(s);
 const char*w[4]={"dream","dreamer","erase","eraser"};
 static char dp[100005];
 dp[0]=1;
 for(int i=0;i<n;i++)if(dp[i])
  for(int k=0;k<4;k++){int L=(int)strlen(w[k]);if(i+L<=n&&strncmp(s+i,w[k],L)==0)dp[i+L]=1;}
 puts(dp[n]?"YES":"NO");return 0;}
