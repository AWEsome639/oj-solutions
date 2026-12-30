#include <cstdio>
#include <cstring>
int main(){char s[40];if(scanf("%s",s)!=1)return 0;int n=strlen(s);
bool used[26]={false};for(int i=0;i<n;i++)used[s[i]-'a']=true;
if(n<26){for(int c=0;c<26;c++)if(!used[c]){printf("%s%c\n",s,'a'+c);return 0;}printf("-1\n");return 0;}
for(int i=n-1;i>=0;i--){for(int c=s[i]-'a'+1;c<26;c++){bool u=false;for(int j=0;j<i;j++)if(s[j]-'a'==c)u=true;if(!u){s[i]='a'+c;s[i+1]=0;printf("%s\n",s);return 0;}}}
printf("-1\n");return 0;}
