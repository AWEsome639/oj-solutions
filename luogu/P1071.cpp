#include <cstdio>
#include <cstring>
int main(){static char e[105],o[105],q[105];
if(scanf("%s",e)!=1)return 0;if(scanf("%s",o)!=1)return 0;if(scanf("%s",q)!=1)return 0;
static int mp[26],rmp[26];for(int i=0;i<26;i++){mp[i]=-1;rmp[i]=-1;}
int n=strlen(e);if((int)strlen(o)!=n){printf("Failed\n");return 0;}
for(int i=0;i<n;i++){int a=e[i]-'A',b=o[i]-'A';
 if(mp[a]!=-1&&mp[a]!=b){printf("Failed\n");return 0;}
 if(rmp[b]!=-1&&rmp[b]!=a){printf("Failed\n");return 0;}
 mp[a]=b;rmp[b]=a;}
for(int i=0;i<26;i++)if(mp[i]==-1){printf("Failed\n");return 0;}
for(int i=0;q[i];i++)putchar('A'+mp[q[i]-'A']);putchar('\n');return 0;}
