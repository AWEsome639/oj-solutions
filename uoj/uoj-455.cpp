#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef __int128 i128;

/* ---- 输出 i128 ---- */
static string toStr(i128 v){
    if (v==0) return "0";
    bool neg=false; if (v<0){neg=true; v=-v;}
    string s;
    while (v>0){ s.push_back(char('0'+(int)(v%10))); v/=10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

/* ---- 带计数与惰性偏移的有序多重集 ---- */
struct Side {
    map<ll,ll> mp;   // key = 真实位置 - off
    ll off = 0;
    ll tot = 0;
    bool empty() const { return mp.empty(); }
    void add(ll realPos, ll cnt){
        if (cnt<=0) return;
        mp[realPos-off] += cnt;
        tot += cnt;
    }
    void shift(ll d){ off += d; }
    ll top() const { return mp.rbegin()->first + off; }  // 最大真实位置
    ll bot() const { return mp.begin()->first + off; }   // 最小真实位置
    ll cntTop() const { return mp.rbegin()->second; }
    ll cntBot() const { return mp.begin()->second; }
    void popTopN(ll t){ // 从最大位置起批量取 t 个（调用方保证 t <= cntTop()）
        auto it=prev(mp.end());
        it->second -= t; tot -= t;
        if (it->second==0) mp.erase(it);
    }
    void popBotN(ll t){ // 从最小位置起批量取 t 个（调用方保证 t <= cntBot()）
        auto it=mp.begin();
        it->second -= t; tot -= t;
        if (it->second==0) mp.erase(it);
    }
};

int main(){
    int n,m;
    if (scanf("%d %d",&n,&m)!=2) return 0;
    vector<ll> x(n);
    for (auto &v: x) scanf("%lld",&v);
    vector<ll> Y(m),W(m),C(m);
    ll totalCap = 0;
    for (int i=0;i<m;i++){
        scanf("%lld %lld %lld",&Y[i],&W[i],&C[i]);
        if (C[i] > (ll)n) C[i] = n;      // 单个餐厅最多用 n 道
        totalCap += C[i];
        if (totalCap > (ll)n) totalCap = (ll)n;  // 防溢出
    }
    if (totalCap < (ll)n){ printf("-1\n"); return 0; }

    const ll BIG = (ll)1e16;   // 虚拟"极左免费槽"位置：保证原始域左端点恒 <= 0

    /* 事件：按坐标排序；type0 = 送餐员(count), type1 = 餐厅(w, cnt) */
    struct Ev { ll pos; int type; ll w, cnt; };
    vector<Ev> ev;
    ev.reserve(n+m+1);
    ev.push_back({-BIG, 1, 0, (ll)n});   // 虚拟槽：位置 -BIG，工资 0，容量 n
    for (int i=0;i<n;){
        int j=i; while (j<n && x[j]==x[i]) j++;
        ev.push_back({x[i], 0, 0, (ll)(j-i)});
        i=j;
    }
    for (int i=0;i<m;i++) if (C[i]>0) ev.push_back({Y[i], 1, W[i], C[i]});
    sort(ev.begin(), ev.end(), [](const Ev&a, const Ev&b){ return a.pos<b.pos; });

    Side L, R;
    i128 mn = 0;           // 对偶函数最小值 Fmin = -f(0)
    ll prevPos = ev[0].pos;

    for (size_t i=0;i<ev.size();i++){
        Ev &e = ev[i];
        if (e.pos != prevPos){
            ll d = e.pos - prevPos;      // 区间代价 gap * |k|
            L.shift(-d);
            R.shift(+d);
            prevPos = e.pos;
        }
        if (e.type==0){
            /* F(p) += a*p ：区域左移 a 个断点，值 += 弹出的位置之和 */
            ll left = e.cnt;
            while (left>0){
                ll q = L.top();
                ll t = min(left, L.cntTop());
                mn += (i128)q * (i128)t;
                left -= t;
                L.popTopN(t);
                R.add(q,t);
            }
        } else {
            /* F(p) += cnt*max(0,-w-p) ：在 v=-w 处插 cnt 个断点，左侧斜率降 cnt */
            ll v = -e.w;
            ll cnt = e.cnt;
            if (R.empty() || v <= R.bot()){
                L.add(v, cnt);           // 断点全在区域左/内部，最小值不变
            } else {
                i128 val = mn;
                ll prev = R.bot();
                ll rem = cnt;      // 尚未消费的 v 处断点
                ll done = 0;       // 已弹出个数
                while (done < cnt){
                    ll q, take;
                    bool useR;
                    if (!R.empty() && (rem==0 || R.bot() <= v)) { useR = true;  q = R.bot(); }
                    else                                          { useR = false; q = v; }
                    ll avail;
                    if (useR) avail = R.cntBot() + ((q==v) ? rem : 0);
                    else      avail = rem;
                    take = min(cnt - done, avail);
                    if (done > 0) val += (i128)done * (i128)(q - prev);
                    ll t = take;
                    if (useR){
                        ll fromR = min(t, R.cntBot());
                        R.popBotN(fromR);
                        ll fromV = t - fromR;
                        if (fromV > 0) rem -= fromV;
                    } else {
                        rem -= t;
                    }
                    prev = q; done += take;
                    L.add(q, take);
                }
                ll rp;
                if (rem>0 && v <= R.bot()) rp = v;
                else rp = R.bot();
                i128 Frp = val + (i128)cnt * (i128)(rp - prev);
                i128 pen = (i128)cnt * (i128)max(0LL, v - rp);
                mn = Frp + pen;
                if (rem>0) R.add(v, rem);
            }
        }
    }
    i128 ans = -mn;
    if (ans >= (i128)BIG/2) { printf("-1\n"); return 0; }
    string s = toStr(ans);
    printf("%s\n", s.c_str());
    return 0;
}
