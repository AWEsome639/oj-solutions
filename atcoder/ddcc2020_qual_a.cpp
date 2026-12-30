#include <cstdio>
int p(int x){if(x==1)return 300000;if(x==2)return 200000;if(x==3)return 100000;return 0;}
int main(){int x,y;scanf("%d %d",&x,&y);int ans=p(x)+p(y);if(x==1&&y==1)ans+=400000;printf("%d\n",ans);}
