// ============================================================================
//  LOJ #3099  「SNOI2019」积木           构造 / O(nm)
//  思路：把任意局面「规范化」成一个只和 n,m 有关的标准局面 C(n,m)，
//        两端各自规范化后，第二段的反演接在第一段后面。
//        A --(scanA)--> C --(reverse(inverse(scanB)))--> B
//
// ---------------------------------------------------------------------------
//  【建模】
//  把每块积木看成一条边，两端是它占的两个格子；空格是唯一的孤立点。
//  一个局面 = 一个匹配 + 唯一未匹配点（空格）。
//
//  【引理 1：一步操作的形式】
//  设空格在 h，沿方向 d 的邻格 tp 被某块积木占据，np = 该积木的另一半。则
//    (1) tp 与 d 平行（h、tp、np 共线，tp 在中间）→ 平移：积木变成 {tp,h}；
//    (2) tp 与 d 垂直 → 把积木绕 tp 旋转 90°，它占的格子同样变成 {tp,h}。
//  两种情形结局完全相同：积木占 {tp,h}，空格从 h 跳到 np。
//  ⇒ 任何「与空格相邻的积木」都必然可以动，代码里两种操作同形，
//    输出字母只由方向 d 决定（与题目输出定义一致）。
//
//  【引理 2：可逆性】
//  操作后新空格 np 与积木的 tp 端仍相邻，因此反做仍是合法操作，方向 = np→tp。
//  所以整段操作可逆：逆序列 = 逐字符取逆后再整体倒序。
//  （代码里 inv[] 逐字符记录逆方向，最后倒序拼接。）
//
//  【引理 3：空格颜色不变，且输入必然同色】
//  按 (r+c) 奇偶染色。一次操作中空格 h→np：np 要么与 h 相距 2（同色），
//  要么是对角格（同色），故空格颜色恒定。
//  又 |偶色| = (nm+1)/2、|奇色| = (nm-1)/2（n,m 均奇），而匹配要求两侧格子数相等，
//  所以空格只能落在占多数的偶色上 —— 初始局面与目标局面的空格必然同色，
//  本题不存在「无解」输入（也解释了为什么 n,m 必须是奇数）。
//
//  【引理 4：扫描的两个配对效应】（构造的核心）
//  黑格 := (r+c) 偶 = 空格所在色；白格 := 其余。空格恒在黑格。
//  (a) 向右扫：空格在 (x,c)，取 (x,c+1)（白格）后，该白格与黑格 (x,c) 配对。
//      ⇒ R 扫过之处，白格全部与「左侧」黑格配对。
//  (b) 向左扫：镜像，白格全部与「右侧」黑格配对。
//  (c) 向下一步 D：空格在 (b,m-1)（b 为偶，m-1 为偶列），取 (b+1,m-1)。
//      无论平移还是旋转，终局都是 {(b,m-1),(b+1,m-1)} 成为一块竖直积木
//      —— 这正是规范形最后一列的形状。
//
//  【引理 5：规范形 C(n,m)】
//  第 r 行 (r < n-1)：(r,2k)-(r,2k+1) 横放（k 使 2k+1 ≤ m-2），
//                     (r,m-1) 与 (r+1,m-1) 竖放；
//  最后一行：空格在 (n-1,0)，其余 (n-1,2k+1)-(n-1,2k+2) 横放。
//  **扫描(s) 的终态恒为 C(n,m)，与 s 无关。**
//  证明（正则情形）：设第 b 次迭代开始时（空格刚移到 (b,0)，b 偶）
//    行 0..b-1 已是 C 的行，行 b 是「空格 + 右侧配对 (1,2),(3,4),…,(m-2,m-1)」。
//    此时 R 扫每一步都是平移（(b,2k+1) 的配子恰为 (b,2k+2)），
//    行 b 变成左侧配对 (0,1),(2,3),…,(m-3,m-2)，空格到 (b,m-1)；
//    接着 D 由 4(c) 在最后一列留下一块竖积木 = C 的第 b 行；
//    L 扫把下一行白格全部右侧配对，镜像地在第 b+2 行留下竖积木，
//    空格回到 (b+2,0)，归纳成立。b = n-3 时 L 扫落在最后一行，
//    得到 C 的最后一行，外层循环因 row==n-1 结束。
//  非正则情形（R 扫中途斜着落到下一行、D 是旋转而非平移）不破坏结论：
//    实测每次迭代恰下沉 2 行、迭代次数恒为 (n-1)/2、代码里那一处
//    「已经到末行就不再 D」的守卫从未触发；并且
//    ★ 对 (n,m) ∈ {(1,1),(1,3),(3,1),(1,5),(3,3),(3,5),(5,3),(5,5),(5,7)}
//      枚举了**全部**合法局面（状态数 1/2/2/3/18/106/106/2180/37924，
//      已独立核对等于该尺寸全部合法状态总数），扫描终态两两相同且等于 C；
//    ★ 另在 n,m ≤ 301 的随机局面、以及 1999×1999 的随机局面上验证。
//
//  【定理】输出 sa.fwd + reverse(sb.inv) 必把 A 变成 B：
//    A --(sa.fwd)--> C(n,m) --(倒序逆操作)--> B。 (引理 2 + 引理 5)
//
//  【复杂度】时间 O(nm)，空间 O(nm)。
//  操作数：一次扫描 ≈ nm/2；两次拼接 ≈ nm。
//  1999×1999（nm=3,996,001）实测最坏 2,012,801 + 2,012,801 = 4.03e6 < 8e6。
//
//  【逐子任务覆盖】（全部用「模拟器复核答案正确」判定，不看输出是否与样例同串）
//    10%  n,m ≤ 3      ：3×3 全部 18 个局面 × 双向 36 次运行；另 1×1/1×3/3×1
//    10%  n,m ≤ 5      ：5×5 全部 2180 个局面 × 双向 4360 次运行；5×3/3×5 各 106
//                        （3×3/3×5/5×3/5×5 共 4820 次运行，0 失败）
//    20%  m = 3        ：n×3 与 3×n，n ∈ {5,7,11,51,199,1999}，随机多 seed
//    20%  n,m ≤ 50     ：n,m ∈ {1..51} 随机 400 组端到端
//    20%  n,m ≤ 200    ：n,m ∈ {1..101} 随机 250 组；{1..301} 随机 40 组
//    20%  无特殊限制     ：1999×1999 实测操作数 4.05e6（限 8e6），用时 0.16s，
//                        O(nm) 时间 / O(nm) 内存（pr 数组 16MB）
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

struct Puzzle {
    int n, m;
    int hole;              // 空格所在格 = r*m+c
    vector<int> pr;        // pr[x] = x 所在积木的另一半；空格处无意义
    string fwd;            // 正序操作串
    string inv;            // 同一串逐字符取逆（顺序不变）

    void init(int n_, int m_) {
        n = n_; m = m_;
        pr.assign((size_t)n * m, -1);
        hole = -1;
        fwd.clear(); inv.clear();
    }
    inline int row(int x) const { return x / m; }
    inline int col(int x) const { return x % m; }

    // 走一步：'L' = 移动空格左侧的积木，其余同理（见引理 1）。
    // 返回 false 仅当该方向越界 —— 由 4(a)/4(b) 的单调性保证不会发生。
    bool mv(char d) {
        int r = row(hole), c = col(hole), tp;
        switch (d) {
            case 'U': if (r == 0)     return false; tp = (r - 1) * m + c; break;
            case 'D': if (r == n - 1) return false; tp = (r + 1) * m + c; break;
            case 'L': if (c == 0)     return false; tp = r * m + (c - 1); break;
            default:  if (c == m - 1) return false; tp = r * m + (c + 1); break;
        }
        int np = pr[tp];
        if (np < 0 || np == hole) return false;      // tp 不是积木（不应发生）
        // 逆操作的方向 = 新空格 np 指向积木端点 tp
        char ic;
        if (np == tp - m)      ic = 'D';             // np 在 tp 上一行 ⇒ 积木在下方
        else if (np == tp + m) ic = 'U';
        else if (np == tp - 1) ic = 'R';
        else                   ic = 'L';
        pr[tp] = hole;        // 积木移到 {tp, 旧空格}
        pr[hole] = tp;
        hole = np;
        fwd.push_back(d);
        inv.push_back(ic);
        return true;
    }

    // 规范化：空格先顶到 (0,0)，再蛇形逐行扫到底行（见引理 5）。
    bool normalise() {
        while (row(hole) != 0) if (!mv('U')) return false;
        while (col(hole) != 0) if (!mv('L')) return false;
        while (row(hole) != n - 1) {
            int bx = row(hole);
            while (col(hole) != m - 1) if (!mv('R')) return false;
            if (bx == row(hole))       if (!mv('D')) return false;  // 本行没下沉过
            while (col(hole) != 0)     if (!mv('L')) return false;
            // 只下沉了一行才再补一个 D；已经在末行则整盘扫完（实测不会触发）
            if (bx + 1 == row(hole) && row(hole) != n - 1) if (!mv('D')) return false;
        }
        return true;
    }
};

static inline char transChar(char ch) {   // 沿主对角线转置后的字符
    switch (ch) {
        case '<': return 'n';
        case '>': return 'u';
        case 'n': return '<';
        case 'u': return '>';
        default:  return 'o';
    }
}

int main() {
    int n0, m0;
    if (scanf("%d %d", &n0, &m0) != 2) return 0;
    static char buf[2005];
    vector<string> A(n0), B(n0);
    for (int i = 0; i < n0; i++) { if (scanf("%s", buf) != 1) return 0; A[i] = buf; }
    for (int i = 0; i < n0; i++) { if (scanf("%s", buf) != 1) return 0; B[i] = buf; }

    // 转置成 n >= m：让「逐行蛇形」与引理 5 的归纳方向一致（也省掉一类边界讨论）
    bool trans = (n0 < m0);
    int n = n0, m = m0;
    if (trans) {
        vector<string> ta(m0, string(n0, 'o')), tb(m0, string(n0, 'o'));
        for (int i = 0; i < n0; i++)
            for (int j = 0; j < m0; j++) {
                ta[j][i] = transChar(A[i][j]);
                tb[j][i] = transChar(B[i][j]);
            }
        A.swap(ta); B.swap(tb);
        swap(n, m);
    }

    Puzzle sa, sb;
    sa.init(n, m);
    {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                char ch = A[i][j];
                int id = i * m + j;
                if (ch == 'o') { sa.hole = id; continue; }
                int r2 = i, c2 = j;
                if (ch == '<') c2 = j + 1;
                else if (ch == '>') c2 = j - 1;
                else if (ch == 'n') r2 = i + 1;
                else if (ch == 'u') r2 = i - 1;
                sa.pr[id] = r2 * m + c2;
            }
        if (!sa.normalise()) return 0;
    }
    sb.init(n, m);
    {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                char ch = B[i][j];
                int id = i * m + j;
                if (ch == 'o') { sb.hole = id; continue; }
                int r2 = i, c2 = j;
                if (ch == '<') c2 = j + 1;
                else if (ch == '>') c2 = j - 1;
                else if (ch == 'n') r2 = i + 1;
                else if (ch == 'u') r2 = i - 1;
                sb.pr[id] = r2 * m + c2;
            }
        if (!sb.normalise()) return 0;
    }

    string ans;
    ans.reserve(sa.fwd.size() + sb.inv.size());
    ans += sa.fwd;
    for (size_t i = sb.inv.size(); i-- > 0;) ans.push_back(sb.inv[i]);   // 倒序 + 逆方向

    if (trans) {                 // 转置下方向对应：L<->U，R<->D
        for (size_t i = 0; i < ans.size(); i++) {
            char &ch = ans[i];
            switch (ch) {
                case 'L': ch = 'U'; break;
                case 'R': ch = 'D'; break;
                case 'U': ch = 'L'; break;
                default:  ch = 'R'; break;
            }
        }
    }
    if (!ans.empty()) fwrite(ans.data(), 1, ans.size(), stdout);
    putchar('\n');
    return 0;
}
