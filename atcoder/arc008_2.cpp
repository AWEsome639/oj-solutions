#include <cstdio>
#include <cstring>
char name[100005],kit[100005];
int cn[26],ck[26];
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;if(scanf("%s",name)!=1)return 0;if(scanf("%s",kit)!=1)return 0;
for(int i=0;name[i];i++)cn[name[i]-'A']++;
for(int i=0;kit[i];i++)ck[kit[i]-'A']++;
int ans=0;for(int c=0;c<26;c++){if(cn[c]==0)continue;if(ck[c]==0){printf("-1\n");return 0;}int t=(cn[c]+ck[c]-1)/ck[c];if(t>ans)ans=t;}
printf("%d\n",ans);return 0;}
