#include <cstdio>
#include <cstdint>
#include <climits>

// 序列 1,1,4,5,1,4 周期 6；a1 恒为 +。
// 长度 m 可达值 = P_m - 2s，其中 s 为 {a2..am} 的任意子集和。
// 事实（已验证）：m>=7 时 {a2..am} 子集和恰好覆盖 [0, T_m] 全部整数，
//   T_m = P_m - 1。⇒ n 可达 ⟺ n≡P_m (mod 2) 且 2-P_m <= n <= P_m。
// P_{6k+r} = 16k + Pr[r]。
static const int Pr[6] = {0,1,2,6,11,12};

// m<=6 的精确小表（暴力枚举得到；|n|>16 时 m<=6 不可能）
static const struct { int n; int m; } TAB[] = {
  {-14,6},{-12,6},{-10,5},{-9,4},{-8,5},{-7,4},{-6,5},{-4,3},{-2,3},{-1,4},
  {0,2},{1,1},{2,2},{3,4},{4,3},{6,3},{8,5},{9,4},{10,5},{11,4},{12,5},{14,6},{16,6}
};

int main(){
  int T;
  if(scanf("%d",&T)!=1) return 0;
  while(T--){
    long long n;
    if(scanf("%lld",&n)!=1) return 0;
    long long best = LLONG_MAX;
    for(unsigned i=0;i<sizeof(TAB)/sizeof(TAB[0]);i++)
      if(TAB[i].n==n){ best=TAB[i].m; break; }
    long long M = (n > 2-n) ? n : 2-n;       // 需要 P_m >= M
    int par = (int)(((n%2)+2)%2);
    for(int r=0;r<6;r++){
      if((Pr[r]&1)!=par) continue;
      long long klo = (r==0) ? 2 : 1;        // 只覆盖 m>=7 的区域
      long long need = M - Pr[r];
      long long k = klo;
      if(need > 0){ k = (need + 15) / 16; if(k < klo) k = klo; }
      long long m = 6*k + r;
      if(m < best) best = m;
    }
    printf("%lld\n", best);
  }
  return 0;
}
