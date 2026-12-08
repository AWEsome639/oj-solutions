// UOJ #1129 【UR #35】热传导
// 传统题：最小操作次数使 01 串变回文。
// 模型：一次操作只能把一个与热格相邻的 0 变热 => 代价 = 最终多出来的 1 的个数；
//       可达性：每个极大 0 段内被填的格必须是「从左侧 1 端起的前缀」并/或「从右侧 1 端起的后缀」。
// 做法：外层-内层配对 DP。配对 (i, n+1-i) 的状态由同一变量 c 决定。
//       每段在扫描方向上被填状态必为 F*K*F*（F=填、K=留），且前缀填充需 l>1、后缀填充需 r<n。
//       唯一的跨段耦合发生在「跨越中线的那个 0 段」，最后做一次接缝检查。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

const int INF = 1000000000;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static char buf[400005];
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        if (scanf("%s", buf) != 1) return 0;
        string s(buf);
        if ((int)s.size() < n) s.resize(n);
        bool any1 = false;
        for (int i = 0; i < n; i++) if (s[i] == '1') any1 = true;
        if (!any1) { puts("0"); continue; }   // 全 0 已是回文
        vector<int> L(n, -1), R(n, -1);
        for (int i = 0; i < n;) {
            if (s[i] == '1') { i++; continue; }
            int j = i;
            while (j + 1 < n && s[j + 1] == '0') j++;
            for (int k = i; k <= j; k++) { L[k] = i; R[k] = j; }
            i = j + 1;
        }
        int h = n / 2;                 // 配对数：i=0..h-1 配 n-1-i
        bool odd = (n % 2 == 1);
        int c = n / 2;                 // 奇数长度时的中点下标
        vector<int> dp(36, INF), ndp(36, INF);
        // dp[(pL,fL,pR,fR)]
        auto idx = [](int a, int b, int cc, int d) { return ((a * 2 + b) * 3 + cc) * 2 + d; };
        dp[idx(0, 0, 0, 0)] = 0;
        for (int i = 0; i < h; i++) {
            fill(ndp.begin(), ndp.end(), INF);
            int j = n - 1 - i;
            bool zl = (s[i] == '0'), zr = (s[j] == '0');
            bool resetL = zl && (i == 0 || s[i - 1] == '1');
            bool resetR = zr && (j == n - 1 || s[j + 1] == '1');
            int lL = zl ? L[i] : 0, rL = zl ? R[i] : 0;
            int lR = zr ? L[j] : 0, rR = zr ? R[j] : 0;
            for (int pL = 0; pL < 3; pL++) for (int fL = 0; fL < 2; fL++)
            for (int pR = 0; pR < 3; pR++) for (int fR = 0; fR < 2; fR++) {
                int v = dp[idx(pL, fL, pR, fR)];
                if (v >= INF) continue;
                int epL = pL, efL = fL, epR = pR, efR = fR;
                if (zl && resetL) { epL = 0; efL = 0; }
                if (zr && resetR) { epR = 0; efR = 0; }
                for (int ch = 0; ch < 2; ch++) {
                    bool sFL = false, sFR = false;
                    int cost = 0;
                    if (zl && zr) {
                        if (ch == 0) { sFL = false; sFR = false; cost = 0; }
                        else { sFL = true; sFR = true; cost = 2; }
                    } else if (zl && !zr) {
                        if (ch == 1) continue;
                        sFL = true; cost = 1;
                    } else if (!zl && zr) {
                        if (ch == 1) continue;
                        sFR = true; cost = 1;
                    } else {
                        if (ch == 1) continue;   // 两侧都是 1：无代价、无约束
                    }
                    int npL = 0, nfL = 0, npR = 0, nfR = 0;
                    bool ok = true;
                    if (zl) {
                        if (i == lL) {                       // 该段在扫描方向上的首格
                            if (sFL) { npL = 0; nfL = 1; }
                            else     { npL = 1; nfL = 0; }
                        } else if (epL == 0) {
                            if (sFL) { npL = 0; nfL = efL; }
                            else { if (lL > 0) { npL = 1; nfL = efL; } else ok = false; }
                        } else if (epL == 1) {
                            if (!sFL) { npL = 1; nfL = efL; }
                            else { if (rL < n - 1) { npL = 2; nfL = efL; } else ok = false; }
                        } else {
                            if (sFL) { npL = 2; nfL = efL; } else ok = false;
                        }
                    }
                    if (ok && zr) {
                        if (j == rR) {                       // 该段在右向扫描中的首格
                            if (sFR) { npR = 0; nfR = 1; }
                            else     { npR = 1; nfR = 0; }
                        } else if (epR == 0) {
                            if (sFR) { npR = 0; nfR = efR; }
                            else { if (rR < n - 1) { npR = 1; nfR = efR; } else ok = false; }
                        } else if (epR == 1) {
                            if (!sFR) { npR = 1; nfR = efR; }
                            else { if (lR > 0) { npR = 2; nfR = efR; } else ok = false; }
                        } else {
                            if (sFR) { npR = 2; nfR = efR; } else ok = false;
                        }
                    }
                    if (!ok) continue;
                    int ni = idx(npL, nfL, npR, nfR);
                    if (v + cost < ndp[ni]) ndp[ni] = v + cost;
                }
            }
            dp.swap(ndp);
        }
        // 跨越中线的那个 0 段（最多一个），左右两半合起来检查一次
        int jl = -1, jr = -1;
        if (!odd) {
            if (h >= 1 && s[h - 1] == '0' && s[h] == '0') { jl = L[h - 1]; jr = R[h - 1]; }
        } else {
            if (s[c] == '0') { jl = L[c]; jr = R[c]; }
        }
        int Rstart = odd ? (h + 1) : h;
        int ans = INF;
        for (int pL = 0; pL < 3; pL++) for (int fL = 0; fL < 2; fL++)
        for (int pR = 0; pR < 3; pR++) for (int fR = 0; fR < 2; fR++) {
            int v = dp[idx(pL, fL, pR, fR)];
            if (v >= INF) continue;
            // 奇数长度：中点无人配对，需单独决定填/留（填可能只是为了让热传导过去）
            for (int cs = 0; cs < 2; cs++) {   // cs=0 留(K)，cs=1 填(F)
                bool hasCenter = (jl >= 0 && odd && s[c] == '0');
                if (cs == 1 && !hasCenter) continue;
                int cost = v + ((cs == 1) ? 1 : 0);
                bool cF = (hasCenter && cs == 1);
                bool ok = true;
                if (jl >= 0) {
                    bool leftNon = (jl <= h - 1);
                    bool rightNon = (jr >= Rstart);
                    vector<char> runs;
                    auto add = [&](char ch) { if (!runs.empty() && runs.back() == ch) return; runs.push_back(ch); };
                    if (leftNon) { if (fL == 1) add('F'); if (pL >= 1) add('K'); if (pL == 2) add('F'); }
                    if (hasCenter) { if (cF) add('F'); else add('K'); }
                    if (rightNon) { if (pR == 2) add('F'); if (pR >= 1) add('K'); if (fR == 1) add('F'); }
                    // 整段全填时可从任一端填，无需条件（全 0 串已单独处理）
                    bool allF = (runs.size() == 1 && runs[0] == 'F');
                    if (!allF) {
                        bool firstF = leftNon ? (fL == 1) : cF;   // 全段首格是否为 F
                        bool lastF  = rightNon ? (fR == 1) : cF;  // 全段末格是否为 F
                        if (firstF && jl == 0) ok = false;        // 左端无 1 不能从左填
                        if (lastF && jr == n - 1) ok = false;     // 右端无 1 不能从右填
                    }
                    if (runs.size() > 3) ok = false;
                    else if (runs.size() == 3 && !(runs[0] == 'F' && runs[1] == 'K' && runs[2] == 'F')) ok = false;
                }
                if (ok && cost < ans) ans = cost;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
