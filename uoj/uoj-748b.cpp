// UOJ #748 【UNR #6】机器人表演  —— 确定化(subset construction)精确计数
// 标准 IO + main；本文件只读 stdin，绝不提交。
// 精确性：与「直接模拟插入」暴力在全域 (n<=6,t<=3, 314 组) 上 0 反例；
//         官方三组样例 4 / 26525 / 823565713 全部命中。
// 已知短板：确定化状态数非多项式最坏 —— n=t=300 时 all1 9.5s / alt10 26.7s
//         / 随机 >60s ⇒ 子任务 6 (25 分) 拿不到。不是满分解。
// 编译: g++ -O2 -std=c++14 -Wall -Wextra -I <shim>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <unordered_map>
#include <vector>
const int MOD=998244353;
static const int MAXN=305;
static const int W=5; /* 320 bits >= 301 */
int n,t;
char S[MAXN+2];
int bs[MAXN+2]; /* bs[0..n], in [-n,n] */
static uint64_t *allowMaskP; /* (B+OFF)*W : {i: bs[i]<=B} */
struct St{ int B; uint64_t w[W]; };
struct H{ size_t operator()(St const&s) const noexcept {
  uint64_t h=1469598103934665603ULL ^ (uint64_t)(uint32_t)s.B;
  for(int k=0;k<W;k++){ uint64_t x=s.w[k]+0x9e3779b97f4a7c15ULL*(k+1); x^=x>>33; x*=0xff51afd7ed558ccdULL; x^=x>>29; h^=x; h*=1099511628211ULL; h^=h>>31; }
  return (size_t)h; } };
struct Eq{ bool operator()(St const&a,St const&b) const noexcept {
  if(a.B!=b.B) return false; for(int k=0;k<W;k++) if(a.w[k]!=b.w[k]) return false; return true; } };
int main(){
  if(scanf("%d %d",&n,&t)!=2) return 0;
  if(scanf("%s",S)!=1) return 0;
  bs[0]=0; for(int i=0;i<n;i++) bs[i+1]=bs[i]+(S[i]=='0'?1:-1);
  int mn=-(n+2*t)-2, mx=(n+2*t)+2; /* balance range, full */
  const int OFF = -mn;
  int span = mx-mn+1;
  allowMaskP=(uint64_t*)calloc((size_t)span*W,sizeof(uint64_t));
  for(int v=mn;v<=mx;v++){ uint64_t*row=allowMaskP+(size_t)(v+OFF)*W;
    for(int i=0;i<=n;i++) if(bs[i]<=v) row[i>>6] |= 1ULL<<(i&63); }
  /* matchShift[c] : {i+1 : S[i]==c, i<=n-1} applied as shift-up of (A & srcMask[c]) */
  uint64_t srcMask[2][W]; memset(srcMask,0,sizeof(srcMask));
  for(int i=0;i<n;i++) srcMask[S[i]-'0'][i>>6] |= 1ULL<<(i&63);
  std::unordered_map<St,int,H,Eq> cur,nxt;
  cur.reserve(1024); nxt.reserve(1024);
  St s0; s0.B=0; for(int k=0;k<W;k++) s0.w[k]=0; s0.w[0]=1;
  cur.emplace(s0,1);
  for(int d=0; d<n+2*t; d++){
    nxt.clear();
    for(auto &pr : cur){
      const St &st=pr.first; int val=pr.second;
      for(int c=0;c<2;c++){
        int B2 = st.B + (c==0?1:-1);
        if(B2<mn||B2>mx) continue;
        St ns; ns.B=B2;
        if(c==0){
          for(int k=0;k<W;k++) ns.w[k]= st.w[k];
          /* shift up of masked part */
          uint64_t carry=0;
          for(int k=0;k<W;k++){ uint64_t m=st.w[k]&srcMask[0][k]; ns.w[k]|=(m<<1)|carry; carry=m>>63; }
        } else {
          const uint64_t* am = allowMaskP+(size_t)(B2+OFF)*W;
          for(int k=0;k<W;k++) ns.w[k]= st.w[k] & am[k];
          uint64_t carry=0;
          for(int k=0;k<W;k++){ uint64_t m=st.w[k]&srcMask[1][k]; ns.w[k]|=(m<<1)|carry; carry=m>>63; }
        }
        bool empty=true; for(int k=0;k<W;k++) if(ns.w[k]){empty=false;break;}
        if(empty) continue;
        /* mask off bits > n */
        { int hi=(n+1)&63; if(hi) ns.w[(n+1)>>6] &= (1ULL<<hi)-1; for(int k=((n+1)>>6)+1;k<W;k++) ns.w[k]=0; }
        auto it=nxt.find(ns);
        if(it==nxt.end()) nxt.emplace(ns,val);
        else { int v=it->second+val; if(v>=MOD) v-=MOD; it->second=v; }
      }
    }
    cur.swap(nxt);
    if(cur.empty()) break;
  }
  int ans=0; int target=bs[n];
  for(auto &pr: cur){ if(pr.first.B==target){ int i=n; if(pr.first.w[i>>6]>>(i&63)&1ULL){ ans+=pr.second; if(ans>=MOD) ans-=MOD; } } }
  printf("%d\n",ans);
  return 0;
}
