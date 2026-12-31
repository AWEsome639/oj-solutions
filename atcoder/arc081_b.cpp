#include <cstdio>
#include <string>
#include <iostream>
const long long MOD=1000000007;
int main(){int N;std::string s1,s2;std::cin>>N>>s1>>s2;
long long dp[4][4]={{0}};dp[3][3]=1;
int i=0;
while(i<N){
  long long nd[4][4]={{0}};
  if(s1[i]==s2[i]){
    for(int ct=0;ct<4;ct++)for(int cb=0;cb<4;cb++){if(!dp[ct][cb])continue;
      for(int c=0;c<3;c++){if(c==ct||c==cb)continue;nd[c][c]=(nd[c][c]+dp[ct][cb])%MOD;}}
    i++;
  } else {
    for(int ct=0;ct<4;ct++)for(int cb=0;cb<4;cb++){if(!dp[ct][cb])continue;
      for(int a=0;a<3;a++)for(int b=0;b<3;b++){if(a==b)continue;if(a==ct||b==cb)continue;
        nd[a][b]=(nd[a][b]+dp[ct][cb])%MOD;}}
    i+=2;
  }
  for(int a=0;a<4;a++)for(int b=0;b<4;b++)dp[a][b]=nd[a][b];
}
long long ans=0;for(int a=0;a<4;a++)for(int b=0;b<4;b++)ans=(ans+dp[a][b])%MOD;
printf("%lld\n",ans);return 0;}
