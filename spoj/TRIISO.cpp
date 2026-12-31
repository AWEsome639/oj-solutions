#include <bits/stdc++.h>
int main(){const int LIM=1000000;std::vector<char> ok(LIM+1,0);
 std::vector<int> spf(LIM+1,0);
 for(int i=2;i<=LIM;i++){if(!spf[i]){for(int j=i;j<=LIM;j+=i)if(!spf[j])spf[j]=i;}}
 for(int s=1;s<=LIM;s++){int x=s;bool good=false;
   while(x>1){int p=spf[x];if((p&3)==1)good=true;while(x%p==0)x/=p;}
   ok[s]=good?1:0;}
 int T;if(scanf("%d",&T)!=1)return 0;
 while(T--){int S;scanf("%d",&S);puts(S<=LIM&&ok[S]?"YES":"NO");}
 return 0;}
