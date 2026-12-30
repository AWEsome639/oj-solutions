#include <cstdio>
#include <cstring>
int main(){int n;scanf("%d",&n);char s[105];scanf("%s",s);
 int bal=0,mn=0;
 for(int i=0;i<n;i++){if(s[i]=='(')bal++;else bal--;if(bal<mn)mn=bal;}
 for(int i=0;i<-mn;i++)putchar('(');
 printf("%s",s);
 for(int i=0;i<bal-mn;i++)putchar(')');
 printf("\n");return 0;}
