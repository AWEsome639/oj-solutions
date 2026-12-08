/*
 * UOJ #196 【ZJOI2016】线段树      ——  O(Σ_阈值 Σ_0段 s^2 · q)
 *
 * 一、模型（时间是有序的，这点很关键）
 *   固定阈值 v，令 c_j = [a_j < v]。一次「区间赋成区间最大值」在 c 上就是「区间或」。
 *   于是  终值_i < v  <=>  i 在 q 次操作后仍是 0。
 *   c 中值为 1 的位置把数轴切成若干「0 段」；一个 0 段只可能被「含 1 的区间」从两端吃掉，
 *   各段互不影响、且各段演化彼此独立 —— 所以对每个 0 段单独 DP 即可。
 *
 * 二、单段 DP
 *   状态：当前残存 0 段 [l,r]（初始 = 整段 [l0,r0]）。区间 [L,R] 对它的作用：
 *     (A) 把整段吃掉        L<l 且 R>=r，或 L<=l 且 R>r          计数 l(n-r) + l - 1
 *     (B) 吃掉左端           L<l 且 l<=R<=r-1  -> 新段 [R+1,r]    每个 R 权重 l-1
 *     (C) 吃掉右端           R>r 且 l+1<=L<=r  -> 新段 [l,L-1]    每个 L 权重 n-r
 *     (D) 不动              其余（段内全 0 / 完全在段外）
 *        stay = T - (A) - (B) - (C),  T = n(n+1)/2.
 *   单步 O(s^2)（(B)(C) 用前缀和），q 步 O(q s^2)。
 *
 * 三、答案
 *   E[终值_i] = Σ_k (w_k-w_{k-1}) P(终值_i >= w_k)（w 为去重后的取值，w_0=0），
 *   令 Φ=T，输出 Φ^q·E：
 *     out_i = Σ_k (w_k-w_{k-1}) · ( Φ^q - survive_k(i) )   (mod 1e9+7)
 *   survive_k(i) = 阈值 w_k 下 i 所在 0 段「q 步后仍含 i」的元组数。
 *
 * 四、复杂度
 *   题面明确保证 a 是随机整数 => 每个阈值下 0 段都很短（最长游程 ~O(log n)），
 *   Σ_段 s^2 很小，故整体远快于最坏 O(n^3 q)。
 */
#include <cstdio>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const ll MOD = 1000000007LL;

int n, q;
int T;
vector<ll> a, ansv;
vector<char> isZero;
map<pair<int,int>, vector<ll> > cache;

static void blockDP(int l0, int r0, vector<ll>& surv){
    int s = r0 - l0 + 1;
    surv.assign(s, 0);
    if(q == 0){ for(int i=0;i<s;i++) surv[i]=1; return; }
    vector<ll> cur((size_t)s*s, 0), nxt((size_t)s*s, 0);
    /* 状态 (l,r) 存于 li*s+ri, li=l-l0, ri=r-l0；初始状态 (l0,r0) => li=0, ri=s-1 */
    cur[(size_t)(s-1)] = 1;
    for(int step=0; step<q; step++){
        std::fill(nxt.begin(), nxt.end(), 0);
        /* 不动 */
        for(int li=0; li<s; li++){
            int l = l0 + li;
            size_t row = (size_t)li*s;
            for(int ri=li; ri<s; ri++){
                int r = l0 + ri;
                ll c = cur[row + (size_t)ri];
                if(!c) continue;
                ll vanish = (ll)l*(n-r) + l - 1;
                ll leftS  = (ll)(l-1)*(r-l);
                ll rightS = (ll)(n-r)*(r-l);
                ll stay   = (ll)T - vanish - leftS - rightS;
                ll add = c * (stay % MOD) % MOD;
                ll v = nxt[row+(size_t)ri] + add;
                nxt[row+(size_t)ri] = v >= MOD ? v - MOD : v;
            }
        }
        /* (B) 左端被吃：固定 r，对 l 做前缀和：nxt[l][r] += Σ_{l'<l} cur[l'][r]*(l'-1) */
        for(int ri=0; ri<s; ri++){
            ll runL = 0;
            for(int li=0; li<=ri; li++){
                int l = l0 + li;
                size_t idx = (size_t)li*s + ri;
                if(runL){
                    ll v = nxt[idx] + runL;
                    nxt[idx] = v >= MOD ? v - MOD : v;
                }
                runL = (runL + cur[idx] * ((l-1) % MOD)) % MOD;
            }
        }
        for(int li=0; li<s; li++){                 /* (C) 右端被吃 */
            size_t row = (size_t)li*s;
            ll runR = 0;
            for(int ri=s-1; ri>=li; ri--){
                int r = l0 + ri;
                if(runR){
                    ll v = nxt[row+(size_t)ri] + runR;
                    nxt[row+(size_t)ri] = v >= MOD ? v - MOD : v;
                }
                ll c = cur[row+(size_t)ri];
                runR = (runR + c % MOD * ((n-r) % MOD)) % MOD;
            }
        }
        cur.swap(nxt);
    }
    for(int i=0;i<s;i++){                          /* survive[i] = Σ_{l<=i<=r} */
        ll sum = 0;
        for(int li=0; li<=i; li++){
            size_t row=(size_t)li*s;
            for(int ri=i; ri<s; ri++){
                sum += cur[row+(size_t)ri];
                if(sum >= MOD) sum -= MOD;
            }
        }
        surv[i] = sum % MOD;
    }
}

int main(){
    if(scanf("%d %d",&n,&q)!=2) return 0;
    a.assign(n+1,0);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    T = n*(n+1)/2;
    ll Phiq = 1;
    for(int e=0;e<q;e++) Phiq = Phiq*(ll)(T%MOD)%MOD;

    vector<int> ord(n);
    for(int i=0;i<n;i++) ord[i]=i+1;
    sort(ord.begin(), ord.end(), [](int x,int y){ return a[x] < a[y]; });

    isZero.assign(n+2,0);
    ansv.assign(n+2,0);
    vector<ll> delta(n+2,0);      /* 本阈值下的 (Φ^q - survive) */

    int idx = 0; ll prev = 0;
    while(idx < n){
        ll w = a[ord[idx]];
        /* 阈值 w：0 集合 = 当前 isZero（即 a < w） */
        for(int i=1;i<=n;i++) delta[i] = Phiq;   /* 不在 0 段里 => 必然 >= w */
        int p = 1;
        while(p <= n){
            if(!isZero[p]){ p++; continue; }
            int l0=p, r0=p;
            while(r0+1<=n && isZero[r0+1]) r0++;
            pair<int,int> key(l0,r0);
            map<pair<int,int>, vector<ll> >::iterator it = cache.find(key);
            if(it == cache.end()){
                vector<ll> sv; blockDP(l0,r0,sv);
                it = cache.insert(make_pair(key, sv)).first;
            }
            const vector<ll>& sv = it->second;
            for(int i=l0;i<=r0;i++){
                ll keep = sv[i-l0] % MOD;
                delta[i] = (Phiq - keep + MOD) % MOD;
            }
            p = r0+1;
        }
        ll wt = ((w - prev) % MOD + MOD) % MOD;
        if(wt){
            for(int i=1;i<=n;i++){
                if(delta[i]){
                    ansv[i] = (ansv[i] + wt*delta[i]) % MOD;
                }
            }
        }
        prev = w;
        while(idx < n && a[ord[idx]] == w){ isZero[ord[idx]] = 1; idx++; }
    }

    for(int i=1;i<=n;i++) printf("%lld%c", ansv[i]%MOD, i==n?'\n':' ');
    return 0;
}
