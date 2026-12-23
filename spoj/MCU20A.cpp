#include <bits/stdc++.h>
using namespace std;
int tri[6][3];
int rotv[6][3][3]; // rotation r, (out,left,right)
int bestScore;
void dfs(int pos, int mask, int firstLeft, int prevRight, int sumOut) {
    if (pos == 6) {
        if (prevRight == firstLeft && sumOut > bestScore) bestScore = sumOut;
        return;
    }
    int tStart = (pos == 0) ? 0 : 0;
    for (int t = 0; t < 6; ++t) {
        if (pos == 0 && t != 0) break;
        if (mask & (1 << t)) continue;
        for (int r = 0; r < 3; ++r) {
            int out = rotv[t][r][0], lft = rotv[t][r][1], rgt = rotv[t][r][2];
            if (pos == 0) {
                dfs(1, mask | (1 << t), lft, rgt, out);
            } else if (lft == prevRight) {
                dfs(pos + 1, mask | (1 << t), firstLeft, rgt, sumOut + out);
            }
        }
    }
}
int main() {
    char tok[32];
    string out;
    while (scanf("%s", tok) == 1) {
        if (tok[0] == '$') break;
        if (tok[0] == '*') continue;
        tri[0][0] = atoi(tok);
        scanf("%d %d", &tri[0][1], &tri[0][2]);
        for (int i = 1; i < 6; ++i)
            scanf("%d %d %d", &tri[i][0], &tri[i][1], &tri[i][2]);
        for (int t = 0; t < 6; ++t)
            for (int r = 0; r < 3; ++r) {
                rotv[t][r][0] = tri[t][r];
                rotv[t][r][1] = tri[t][(r + 1) % 3];
                rotv[t][r][2] = tri[t][(r + 2) % 3];
            }
        bestScore = -1;
        dfs(0, 0, 0, 0, 0);
        if (bestScore < 0) out += "none\n";
        else { out += to_string(bestScore); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
