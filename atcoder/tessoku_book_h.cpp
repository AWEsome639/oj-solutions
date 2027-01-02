#include <bits/stdc++.h>
using namespace std;
static long long s[1502][1502];
int main(){int h,w;scanf("%d %d",&h,&w);
for(int i=1;i<=h;i++)for(int j=1;j<=w;j++){int x;scanf("%d",&x);s[i][j]=s[i-1][j]+s[i][j-1]-s[i-1][j-1]+x;}
int q;scanf("%d",&q);
while(q--){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
printf("%lld\n",s[c][d]-s[a-1][d]-s[c][b-1]+s[a-1][b-1]);}}
