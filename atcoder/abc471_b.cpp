#include <cstdio>
#include <cstring>
#include <cctype>
int main(){int n;scanf("%d",&n);char buf[128][16];int cnt[128]={0};int m=0;
for(int i=0;i<n;i++){scanf("%15s",buf[i]);for(int j=0;buf[i][j];j++)buf[i][j]=tolower((unsigned char)buf[i][j]);}
for(int i=0;i<n;i++){cnt[i]=0;for(int j=0;j<n;j++)if(!strcmp(buf[i],buf[j]))cnt[i]++;}
int best=0;for(int i=0;i<n;i++)if(cnt[i]>best)best=cnt[i];
printf("%d\n",best);return 0;}
