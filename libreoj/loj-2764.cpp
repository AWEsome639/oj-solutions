// LibreOJ #2764 「JOI 2013 Final」JOIOI 塔
// 做法：二分答案 + O(N) 判定。
//
// 把一座塔看成三元组 (a,b,c)，a<b<c，S[a]∈{J,I}，S[b]='O'，S[c]='I'。
// 记选出的 k 座塔的三元组为 (a_t,b_t,c_t)。只关心位置，三种集合互不相交。
//
// 【引理 1】固定集合 A(塔底)、B(塔中 O)、C(塔顶 I) 后，存在合法配对
//           <=> 将三者升序排列后有 a_t < b_t 且 b_t < c_t 对所有 t 成立。
//   证明：塔底到 O 的匹配只依赖 a<b，按序贪心匹配即可（Hall/交换）；O 到塔顶
//         同理。两个匹配独立（集合两两不交），复合即得三元组。
//
// 【引理 2】若 k 座塔可行，则可取 C = 最后 k 个 I。
//   证明：若某个塔顶 y 不是当前最靠后的可用 I，取一个更靠后且未被使用的 I x>y
//         替换 y（b<y<x，仍合法）。若 x 原本当塔底（x<b'），就把 y 改当那个
//         塔底（y<x<b'）；否则 x 本来就闲置，直接替换。故可反复替换直到 C 为
//         最后 k 个 I。
//
// 【引理 3】固定 C 后，可取 A = 最靠左的 k 个“可用起点”（非 O 且不在 C 中）。
//   证明：A 是任意 k 个可用起点。k 个最靠左的可用起点排序后逐项 <= A 排序后
//         对应项，而 A 原本满足 a_t<b_t，所以换成更靠左的起点后 a_t<b_t 仍成立。
//
// 于是判定只需：C 取最后 k 个 I；A 取最靠左的 k 个可用起点；再按 t 从小到大
// 贪心取“第一个 > a_t 且 > b_{t-1} 的 O”作为 b_t，并检查 b_t < c_t。
// 贪心取最早 O 显然最优（b_t 越小，b_t<c_t 与 b_t<b_{t+1} 都越容易满足）。
//
// 上界 k <= min(#O, #I, (#J+#I)/2)（塔底与塔顶互不相交，塔底只能来自 J/I）。
// 复杂度：check O(N)，二分 O(log N)，总 O(N log N)，空间 O(N)。
#include <bits/stdc++.h>
using namespace std;

static int n;
static string s;
static vector<int> oPos;  // 'O' 的位置（升序）
static vector<int> iPos;  // 'I' 的位置（升序）

// 能否做出 k 座塔。要求 0 <= k <= #I。
static bool feasible(int k) {
    if (k == 0) return true;
    int nI = (int)iPos.size();
    int nO = (int)oPos.size();
    if (k > nI) return false;
    int limit = nI - k;  // 前 limit 个 I 可当塔底；最后 k 个 I 留给塔顶

    // A = 最靠左的 k 个可用起点（J，或不在最后 k 个里的 I）
    vector<int> a;
    a.reserve(k);
    int rank = 0;
    for (int i = 0; i < n && (int)a.size() < k; ++i) {
        if (s[i] == 'O') continue;
        if (s[i] == 'I') {
            bool usable = (rank < limit);
            ++rank;
            if (!usable) continue;
        }
        a.push_back(i);
    }
    if ((int)a.size() < k) return false;

    // 贪心配 O，并检查 b_t < c_t（c_t = iPos[limit + t]）
    int p = 0;
    for (int t = 0; t < k; ++t) {
        while (p < nO && oPos[p] <= a[t]) ++p;
        if (p == nO) return false;
        if (oPos[p] >= iPos[limit + t]) return false;
        ++p;
    }
    return true;
}

int solve(int n_, const string& s_) {
    n = n_;
    s = s_;
    oPos.clear();
    iPos.clear();
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'O') oPos.push_back(i);
        else if (s[i] == 'I') iPos.push_back(i);
    }
    int nO = (int)oPos.size();
    int nI = (int)iPos.size();
    int nJ = n - nO - nI;
    int hi = min(nO, min(nI, (nJ + nI) / 2));
    int lo = 0;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string str;
    if (!(cin >> n)) return 0;
    cin >> str;
    cout << solve(n, str) << '\n';
    return 0;
}
