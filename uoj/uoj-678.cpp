// UOJ 678 / NOI2021 机器人游戏 -- model: subset IE over start positions, max-r decomposition
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
using namespace std;
static const long long MOD=1000000007LL;
int n,m; static char S[1005][128]; int rcnt[1005]; unsigned char g[1005][40];
uint32_t MID[1005][32],MNT[1005][32],MZ[1005][32],MO[1005][32];
// group identical robots
int grpCnt; int grpR[1005]; uint32_t gMID[1005][32],gMNT[1005][32],gMZ[1005][32],gMO[1005][32]; long long gNum[1005];
int activeIdx[1005];
int main(){
  if(scanf("%d %d",&n,&m)!=2){ fprintf(stderr,"bad input\n"); abort(); }
  if(n<1||n>32||m<1||m>1000){ fprintf(stderr,"limit n/m\n"); abort(); }
  for(int i=0;i<m;i++){
    if(scanf("%s",S[i])!=1){ fprintf(stderr,"bad line\n"); abort(); }
    int L=strlen(S[i]); if(L<1||L>100){ fprintf(stderr,"bad len\n"); abort(); }
    int k=0; for(int d=0;d<=32;d++) g[i][d]=0;
    for(int t=0;t<L;t++){ char c=S[i][t];
      if(c=='R'){ k++; }
      else if(k<=32){ if(c=='0') g[i][k]=2; else if(c=='1') g[i][k]=3; else g[i][k]^=1; } }
    rcnt[i]=k;
  }
  // masks over start positions p in [0,n-1]
  for(int i=0;i<m;i++) for(int j=0;j<n;j++){
    uint32_t a=0,b=0,c=0,d=0;
    for(int p=0;p<n;p++){ int delta=j-p; int ty=0; if(delta>=0&&delta<=rcnt[i]&&delta<32) ty=g[i][delta];
      if(ty==0)a|=1u<<p; else if(ty==1)b|=1u<<p; else if(ty==2)c|=1u<<p; else d|=1u<<p; }
    MID[i][j]=a; MNT[i][j]=b; MZ[i][j]=c; MO[i][j]=d;
  }
  // group identical robots (same rcnt and same masks)
  grpCnt=0;
  {
    int order[1005]; for(int i=0;i<m;i++) order[i]=i;
    sort(order,order+m,[&](int x,int y){ if(rcnt[x]!=rcnt[y]) return rcnt[x]<rcnt[y]; for(int j=0;j<n;j++){ if(MID[x][j]!=MID[y][j]) return MID[x][j]<MID[y][j]; if(MNT[x][j]!=MNT[y][j]) return MNT[x][j]<MNT[y][j]; if(MZ[x][j]!=MZ[y][j]) return MZ[x][j]<MZ[y][j]; if(MO[x][j]!=MO[y][j]) return MO[x][j]<MO[y][j]; } return false; });
    for(int oi=0;oi<m;oi++){ int i=order[oi]; bool same=false;
      if(grpCnt>0){ int q=grpCnt-1; if(grpR[q]==rcnt[i]){ same=true; for(int j=0;j<n;j++) if(gMID[q][j]!=MID[i][j]||gMNT[q][j]!=MNT[i][j]||gMZ[q][j]!=MZ[i][j]||gMO[q][j]!=MO[i][j]){ same=false; break; } } }
      if(same) gNum[grpCnt-1]++;
      else { int q=grpCnt++; grpR[q]=rcnt[i]; gNum[q]=1; for(int j=0;j<n;j++){ gMID[q][j]=MID[i][j]; gMNT[q][j]=MNT[i][j]; gMZ[q][j]=MZ[i][j]; gMO[q][j]=MO[i][j]; } }
    }
  }
  long long ans=0;
  for(int r=0;r<n;r++){
    int na=0;
    for(int q=0;q<grpCnt;q++) if(grpR[q]<=n-1-r) activeIdx[na++]=q;
    // na==0: every robot must be all-empty -> per-cell factor 1, product 1; subsets still contribute
    long long sub=0;
    uint32_t full=(r==0)?0u:((1u<<r)-1u);
    for(uint32_t Sm=0;;Sm++){
      uint32_t S=Sm|(1u<<r);
      int pc=__builtin_popcount(S);
      long long prod=1;
      for(int ai=0;ai<na && prod;ai++){ int q=activeIdx[ai];
        long long f=1;
        for(int j=0;j<n;j++){
          bool idp=(gMID[q][j]&S)!=0, ntp=(gMNT[q][j]&S)!=0, zp=(gMZ[q][j]&S)!=0, op=(gMO[q][j]&S)!=0;
          int x0=((!ntp&&!op)||(!idp&&!zp))?1:0;
          int x1=((!ntp&&!zp)||(!idp&&!op))?1:0;
          f=f*(1+x0+x1)%MOD;
        }
        for(long long e=0;e<gNum[q]&&f!=0;e++) prod=prod*f%MOD;
        if(f==0) prod=0;
      }
      if(prod){ long long term=prod; if((pc&1)==0) term=(MOD-term)%MOD; sub=(sub+term)%MOD; }
      if(Sm==full) break;
    }
    ans=(ans+sub)%MOD;
  }
  printf("%lld\n",ans%MOD);
  return 0;
}
