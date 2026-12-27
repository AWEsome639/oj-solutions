#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

const int MAXP = 10;
const int MAXC = 100;
const int MAXM = 100;

int T;
int P, C, M;
int guess[MAXM][MAXP];
int B[MAXM], W[MAXM];
int guessCnt[MAXM][MAXC+1]; // guessCnt[j][c]: guess j 中颜色 c 的个数

// 当前搜索状态
int S[MAXP]; // 当前已分配的秘密序列
int cntAssigned[MAXC+1]; // 当前已分配颜色 c 的个数

// 剪枝辅助
int curB[MAXM]; // 当前黑点数
int curMatch[MAXM]; // 当前匹配数
int remCap[MAXM]; // 当前剩余可匹配数

bool found;

// 预处理每个 guess 的颜色计数
void prepareGuessCnt() {
    for (int j = 0; j < M; ++j) {
        memset(guessCnt[j], 0, sizeof(int)*(C+1));
        for (int i = 0; i < P; ++i) {
            ++guessCnt[j][guess[j][i]];
        }
    }
}

// DFS 搜索
void dfs(int pos) {
    if (found) return;
    if (pos == P) {
        // 检查所有提示是否满足
        for (int j = 0; j < M; ++j) {
            if (curB[j] != B[j]) return;
            if (curMatch[j] != B[j] + W[j]) return;
            if (curMatch[j] - curB[j] != W[j]) return;
        }
        // 输出解
        for (int i = 0; i < P; ++i) {
            if (i) putchar(' ');
            printf("%d", S[i]);
        }
        putchar('\n');
        found = true;
        return;
    }
    int rem = P - pos - 1;
    // 尝试每种颜色
    for (int c = 1; c <= C; ++c) {
        S[pos] = c;
        ++cntAssigned[c];

        // 记录每条提示的变化，便于回溯
        int deltaB[MAXM] = {0};
        int deltaMatch[MAXM] = {0};
        int deltaRemCap[MAXM] = {0};

        bool pruned = false;
        for (int j = 0; j < M; ++j) {
            // 处理黑点
            if (c == guess[j][pos]) {
                ++curB[j];
                ++deltaB[j];
            }
            // 处理匹配数和剩余可匹配数
            if (cntAssigned[c] <= guessCnt[j][c]) {
                ++curMatch[j];
                ++deltaMatch[j];
                --remCap[j];
                --deltaRemCap[j];
            }
            // 剪枝条件
            int Tj = B[j] + W[j];
            // curB[j] > B_j 或 curB[j]+rem < B_j
            if (curB[j] > B[j] || curB[j] + rem < B[j]) { pruned = true; break; }
            // curMatch[j] > T_j 或 curMatch[j]+min(rem,remCap[j]) < T_j
            int minAdd = rem < remCap[j] ? rem : remCap[j];
            if (curMatch[j] > Tj || curMatch[j] + minAdd < Tj) { pruned = true; break; }
            // 以下白点相关剪枝已删除
            // int whiteNow = curMatch[j] - curB[j];
            // if (whiteNow > W[j] || whiteNow + rem < W[j]) { pruned = true; break; }
            // if (Tj - curMatch[j] < B[j] - curB[j]) { pruned = true; break; }
        }
        if (!pruned) dfs(pos+1);

        // 回溯
        --cntAssigned[c];
        for (int j = 0; j < M; ++j) {
            curB[j] -= deltaB[j];
            curMatch[j] -= deltaMatch[j];
            remCap[j] -= deltaRemCap[j];
        }
        if (found) return;
    }
}

int main() {
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d%d%d", &P, &C, &M) != 3) return 0;
        for (int j = 0; j < M; ++j) {
            for (int i = 0; i < P; ++i) {
                if (scanf("%d", &guess[j][i]) != 1) return 0;
            }
            if (scanf("%d%d", &B[j], &W[j]) != 2) return 0;
        }
        prepareGuessCnt();
        memset(cntAssigned, 0, sizeof(cntAssigned));
        memset(curB, 0, sizeof(curB));
        memset(curMatch, 0, sizeof(curMatch));
        for (int j = 0; j < M; ++j) {
            remCap[j] = 0;
            for (int c = 1; c <= C; ++c) {
                remCap[j] += guessCnt[j][c];
            }
        }
        found = false;
        dfs(0);
        if (!found) puts("You are cheating!");
    }
    return 0;
}
