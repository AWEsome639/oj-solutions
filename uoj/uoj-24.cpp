/* UOJ #24 【IOI2014】Rail —— 函数式交互题（rail.h + grader，不写 main）
 *
 * 模型（由 grader.c 的口径反推并逐式核对）：
 *   按位置排序后，C(x) 到 D(y) (x<y) 距离 = y-x；
 *   C(x) 到 C(y) (x<y) 距离 = 2*nextD(y) - x - y；
 *   D(x) 到 D(y) (x<y) 距离 = x + y - 2*prevC(x)；
 *   D(x) 到 C(y) (x<y) 距离 = x + 2*nextD(y) - 2*prevC(x) - y。
 *   左端必为 C、右端必为 D（否则该端无法被进入/离开，与"两两可达"冲突）。
 *
 * 算法（询问次数 <= 3(n-1)）：
 *   1) 对 0 号站（C@first）询问 d0[i]：最小值（i!=0）就是 0 右侧第一个 D，
 *      记 y，位置 q = first + d0[y]。
 *   2) 对 y 询问 dy[i]。i 在 y 左侧 <=> d0[y]+dy[i]==d0[i]，其中 dy[i]<d0[y]
 *      的落在 (first,q) 内，必为 C，位置 q-dy[i] 直接定出。
 *   3) 左侧剩余站：按 d0 递增处理，维护最左已知 C（位置 L）。
 *      len=(dy[l]+dist(l,i)-dy[i])/2，候选 A=L+len：A 处若已有已知 C 则 i 为 D
 *      （位置 L+dist(l,i)），否则 i 为 C（位置 q-dy[i]）。
 *   4) 右侧剩余站：按 d0 递增处理，维护最右已知 D（位置 R）。
 *      len=(d0[r]+dist(r,i)-d0[i])/2，候选 A=R-len：A 处若已有已知 D 则 i 为 C
 *      （位置 R-dist(r,i)），否则 i 为 D（位置 first+d0[i]）。
 */
#include "rail.h"

#include <cstdlib>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

namespace {

vector<int> d0;   // d0[i] = getDistance(0, i)
vector<int> dy;   // dy[i] = getDistance(y, i)
vector<int> resLoc;
vector<int> resType;

set<int> posD;    // 已知 D 的位置
set<int> posC;    // 已知 C 的位置

struct ByD0 {
    const vector<int> *p;
    explicit ByD0(const vector<int> *q) : p(q) {}
    bool operator()(int a, int b) const { return (*p)[a] < (*p)[b]; }
};

inline void put(int i, int loc, int type) {
    resLoc[i] = loc;
    resType[i] = type;
    if (type == 1) posC.insert(loc);
    else posD.insert(loc);
}

}  // namespace

void findLocation(int n, int first, int location[], int stype[]) {
    resLoc.assign(n, 0);
    resType.assign(n, 0);
    posC.clear();
    posD.clear();

    put(0, first, 1);                 // 0 号站必为 C
    if (n == 1) {
        location[0] = resLoc[0];
        stype[0] = resType[0];
        return;
    }

    d0.assign(n, 0);
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    d0[0] = 0;                                   // 不调用 getDistance(0,0)
    for (int i = 1; i < n; i++) d0[i] = getDistance(0, i);   // n-1 次
    sort(ord.begin(), ord.end(), ByD0(&d0));
    // ord[0] 必为 0 号站；ord[1] 即 0 右侧第一个 D
    int y = ord[1];
    int q = first + d0[y];
    put(y, q, 2);

    dy.assign(n, 0);
    dy[y] = 0;                                   // 不调用 getDistance(y,y)
    for (int i = 0; i < n; i++)
        if (i != y) dy[i] = getDistance(y, i);   // 再 n-1 次

    vector<int> lefts, rights;
    for (int i = 0; i < n; i++) {
        if (i == 0 || i == y) continue;
        if (d0[y] + dy[i] == d0[i]) {
            if (dy[i] < d0[y]) {
                put(i, q - dy[i], 1);   // (first,q) 区间内必为 C
            } else {
                lefts.push_back(i);     // 在 first 左侧
            }
        } else {
            rights.push_back(i);        // 在 q 右侧
        }
    }

    sort(lefts.begin(), lefts.end(), ByD0(&d0));
    int l = 0;
    for (size_t k = 0; k < lefts.size(); k++) {
        int i = lefts[k];
        int dist = getDistance(l, i);                       // 每站 1 次
        int len = (dy[l] + dist - dy[i]) / 2;
        int cand = resLoc[l] + len;
        if (posC.count(cand)) {
            put(i, resLoc[l] + dist, 2);   // i 是 D
        } else {
            put(i, q - dy[i], 1);          // i 是 C，成为新的最左 C
            l = i;
        }
    }

    sort(rights.begin(), rights.end(), ByD0(&d0));
    int r = y;
    for (size_t k = 0; k < rights.size(); k++) {
        int i = rights[k];
        int dist = getDistance(r, i);                       // 每站 1 次
        int len = (d0[r] + dist - d0[i]) / 2;
        int cand = resLoc[r] - len;
        if (posD.count(cand)) {
            put(i, resLoc[r] - dist, 1);   // i 是 C
        } else {
            put(i, first + d0[i], 2);      // i 是 D，成为新的最右 D
            r = i;
        }
    }

    for (int i = 0; i < n; i++) {
        location[i] = resLoc[i];
        stype[i] = resType[i];
    }
}
