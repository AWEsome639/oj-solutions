#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M,Q;if(scanf("%d %d %d",&N,&M,&Q)!=3)return 0;
 int W=M+1;size_t SZ=(size_t)(N+1)*(M+1);
 vector<int> pA(SZ,0),pH(SZ,0),pV(SZ,0);
 vector<unsigned char> a(SZ,0);
 char buf[2005];
 for(int i=1;i<=N;i++){scanf("%s",buf);for(int j=1;j<=M;j++)a[(size_t)i*W+j]=(buf[j-1]=='1');}
 auto build=[&](vector<int>&p,vector<unsigned char>&val){for(int i=1;i<=N;i++)for(int j=1;j<=M;j++)p[(size_t)i*W+j]=val[(size_t)i*W+j]+p[(size_t)(i-1)*W+j]+p[(size_t)i*W+j-1]-p[(size_t)(i-1)*W+j-1];};
 vector<unsigned char> hval(SZ,0),vval(SZ,0);
 for(int i=1;i<=N;i++)for(int j=1;j<=M;j++){if(a[(size_t)i*W+j]){if(j<M&&a[(size_t)i*W+j+1])hval[(size_t)i*W+j]=1;if(i<N&&a[(size_t)(i+1)*W+j])vval[(size_t)i*W+j]=1;}}
 build(pA,a);build(pH,hval);build(pV,vval);
 auto rect=[&](vector<int>&p,int x1,int y1,int x2,int y2)->int{if(x1>x2||y1>y2)return 0;return p[(size_t)x2*W+y2]-p[(size_t)(x1-1)*W+y2]-p[(size_t)x2*W+y1-1]+p[(size_t)(x1-1)*W+y1-1];};
 string out;out.reserve((size_t)Q*8);
 for(int q=0;q<Q;q++){int x1,y1,x2,y2;scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
   ll ans=rect(pA,x1,y1,x2,y2)-rect(pH,x1,y1,x2,y2-1)-rect(pV,x1,y1,x2-1,y2);
   out+=to_string(ans);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
