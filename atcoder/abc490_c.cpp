#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
int main(){int w;if(scanf("%d",&w)!=1) return 0;
 std::string r0,r1;std::vector<char> s0(w),s1(w);
 std::string a,b;
 std::vector<std::string> lines(2);
 for(int i=0;i<2;i++){char buf[200005];scanf("%s",buf);lines[i]=buf;}
 const int NEG=-1000000000;
 std::vector<std::vector<int>> dp(w,std::vector<int>(4,NEG));
 for(int j=0;j<w;j++){
  int free0=(lines[0][j]=='.'),free1=(lines[1][j]=='.');
  for(int mask=0;mask<4;mask++){
   if((mask&1)&&!free0) continue;
   if((mask&2)&&!free1) continue;
   if(mask==3) continue;
   int val=(mask&1)+(mask>>1);
   if(j==0){dp[j][mask]=val;continue;}
   for(int pm=0;pm<4;pm++){
    if(dp[j-1][pm]==NEG) continue;
    if((pm&1)&&(mask&1)) continue;
    if((pm&2)&&(mask&2)) continue;
    dp[j][mask]=std::max(dp[j][mask],dp[j-1][pm]+val);
   }
  }
 }
 int ans=0;for(int m=0;m<4;m++) ans=std::max(ans,dp[w-1][m]);
 printf("%d\n",ans);}
