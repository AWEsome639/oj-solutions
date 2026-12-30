#include <cstdio>
int main(){int L,R;scanf("%d %d",&L,&R);int cl[41]={0},cr[41]={0};for(int i=0;i<L;i++){int x;scanf("%d",&x);cl[x]++;}for(int i=0;i<R;i++){int x;scanf("%d",&x);cr[x]++;}int ans=0;for(int i=10;i<=40;i++)ans+=cl[i]<cr[i]?cl[i]:cr[i];printf("%d\n",ans);return 0;}
