// UOJ #649 【美团杯2021】M. 游泳
// 题意: m 个正整数 a_i, 和为 n, |a_i - a_{i+1}| <= K, 最大化 方差*m^2.
// 恒等式: 方差*m^2 = m*sum a_i^2 - n^2 = sum_{i<j} (a_i - a_j)^2.
//
// 模型: 最优解可取单调不增. 令 c_h = a_h - a_{h+1} in [0,K] (h=1..m-1),
//   a_1 = (n + sum_h (m-h) c_h) / m,   a_i = a_1 - sum_{h<i} c_h.
// 目标 sum_{i<j}(a_i-a_j)^2 对每个 c_h 单调递增, 故取 c_h=K 最"散";
// 但需 (i) a_1 为整数 (同余)  (ii) a_m>=1 (正性). 于是从 c_h=K 削减
// d_h = K - c_h, 两个约束只依赖 T = sum_h h*d_h:
//   T >= m-n+K*m(m-1)/2      (正性 a_m>=1)
//   T ≡ -(n+K*m(m-1)/2) (mod m)   ((i) 的等价形式, 因 sum(m-h)d_h ≡ -T)
// 取满足两式的最小 T, 再从 h=m-1 往 h=1 贪心放置 d_h (suffix 削减损失最小).
#include <cstdio>
#include <cassert>
#include <cstdlib>
#include <algorithm>

typedef long long ll;
typedef __int128 lll;

static void print128(lll x){
    if(x==0){ putchar('0'); putchar('\n'); return; }
    if(x<0){ putchar('-'); x=-x; }
    char buf[80]; int p=0;
    while(x>0){ buf[p++]=(char)('0'+(int)(x%10)); x/=10; }
    while(p>0) putchar(buf[--p]);
    putchar('\n');
}

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    if(T<0 || T>100000) abort();
    while(T--){
        ll n, K; int m;
        if(scanf("%lld %d %lld",&n,&m,&K)!=3) abort();
        if(n<1 || n>100000000LL || m<1 || m>100 || K<0 || K>100000000LL) abort();
        if(n < (ll)m){ puts("-1"); continue; }       // m 个正整数之和至少 m
        if(K==0){                                    // 全部相等
            puts( (n % m == 0) ? "0" : "-1" );
            continue;
        }
        ll half = (ll)m*(m-1)/2;                     // sum_{h=1}^{m-1} h
        ll Tmin = (ll)m - n + K*half;
        ll T = (Tmin>=0) ? Tmin : ((Tmin % m) + m) % m;
        ll rem = T;
        ll S = 0;                                    // sum_h (m-h)*c_h
        for(int h=m-1; h>=1; h--){
            ll d = rem/(ll)h;
            if(d>K) d=K;
            rem -= d*(ll)h;
            S += (ll)(m-h)*(K-d);
        }
        if(rem!=0) abort();                          // 理论上不可达
        if((n+S) % m != 0) abort();                  // 同余条件保证
        ll a1 = (n+S)/m;
        if(a1 < 1) abort();
        // 重放同一贪心得到 d_h, 逐位求 a_i 并累计平方和
        ll d[128];
        rem = T;
        for(int h=1;h<=m;h++) d[h]=0;
        for(int h=m-1; h>=1; h--){ ll dd=rem/(ll)h; if(dd>K) dd=K; rem-=dd*(ll)h; d[h]=dd; }
        lll ss = (lll)a1*a1;
        ll a = a1;
        for(int i=2;i<=m;i++){
            a -= (K - d[i-1]);
            ss += (lll)a*a;
        }

#ifdef LOCAL
        // ---- 本地满规模自检 (提交版本不编译此段) ----
        {
            ll rem3=T; ll dd[128];
            for(int h=0;h<=m;h++) dd[h]=0;
            for(int h=m-1;h>=1;h--){ ll v=rem3/(ll)h; if(v>K) v=K; rem3-=v*(ll)h; dd[h]=v; }
            assert(rem3==0);
            ll av[128];
            av[1]=a1; assert(a1>=1 && a1<=n);    // 正整数
            ll sm=a1; lll ss2=(lll)a1*a1, pw=0;
            for(int i=2;i<=m;i++){
                ll c=K-dd[i-1];
                assert(c>=0 && c<=K);            // 邻差 <= K
                av[i]=av[i-1]-c; assert(av[i]>=1 && av[i]<=n);
                sm+=av[i]; ss2+=(lll)av[i]*av[i];
            }
            assert(sm==n);                       // 和恰为 n
            for(int i=1;i<=m;i++) for(int j=i+1;j<=m;j++) pw+=(lll)(av[i]-av[j])*(av[i]-av[j]);
            assert(pw == (lll)m*ss2-(lll)n*n);   // O(m^2) 与 (★) 直接对拍
        }
#endif
        lll ans = (lll)m*ss - (lll)n*n;
        print128(ans);
    }
    return 0;
}
