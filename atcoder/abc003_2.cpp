#include <cstdio>
#include <cstring>
int main(){char s[20],t[20];scanf("%s %s",s,t);const char* ok="atcoder";int n=strlen(s);for(int i=0;i<n;i++){if(s[i]==t[i])continue;if(s[i]=='@'){if(!strchr(ok,t[i])){printf("You will lose\n");return 0;}}else if(t[i]=='@'){if(!strchr(ok,s[i])){printf("You will lose\n");return 0;}}else{printf("You will lose\n");return 0;}}printf("You can win\n");return 0;}
