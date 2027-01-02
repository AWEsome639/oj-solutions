#include <bits/stdc++.h>
int main(){int N;char C;if(scanf("%d %c",&N,&C)!=2)return 0;
static char s[200005];scanf("%s",s);
long long sum=0;
for(int i=0;i<N;i++){int v;char c=s[i];
 if(c=='W')v=0;else if(c=='R')v=1;else v=2;
 sum+=v;}
int target=(C=='W')?0:((C=='R')?1:2);
printf((sum%3==target)?"Yes\n":"No\n");return 0;}
