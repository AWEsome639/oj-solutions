#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int h,w;scanf("%d %d",&h,&w);vector<string> g(h);
for(int i=0;i<h;i++){char buf[1005];scanf("%s",buf);g[i]=buf;}
int r1=1e9,r2=-1,c1=1e9,c2=-1;
for(int i=0;i<h;i++)for(int j=0;j<w;j++)if(g[i][j]=='#'){
r1=min(r1,i);r2=max(r2,i);c1=min(c1,j);c2=max(c2,j);}
if(r2<0){printf("0\n");return 0;}
printf("%d\n",2*((r2-r1+1)+(c2-c1+1)));return 0;}
