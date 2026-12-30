#include <cstdio>
#include <cstring>
int main(){char s[64];if(scanf("%s",s)!=1)return 0;
int n=strlen(s);int i=0;
while(i<n){ if(s[i]=='c'){ if(i+1<n&&s[i+1]=='h'){ i+=2; continue; } else { printf("NO\n"); return 0; } }
 if(s[i]=='o'||s[i]=='k'||s[i]=='u'){ i++; continue; }
 printf("NO\n"); return 0; }
printf("YES\n");return 0;}
