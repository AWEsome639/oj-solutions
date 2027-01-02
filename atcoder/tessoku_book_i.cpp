#include <bits/stdc++.h>
using namespace std;
static long long s[1502][1502];
int main(){int h,w,n;scanf("%d %d %d",&h,&w,&n);
while(n--){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
s[a][b]++;s[c+1][b]--;s[a][d+1]--;s[c+1][d+1]++;}
for(int i=1;i<=h;i++)for(int j=1;j<=w;j++)s[i][j]+=s[i-1][j]+s[i][j-1]-s[i-1][j-1];
for(int i=1;i<=h;i++){for(int j=1;j<=w;j++){if(j>1)printf(" ");printf("%lld",s[i][j]);}printf("\n");}}
