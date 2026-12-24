#include <bits/stdc++.h>
using namespace std;
static int remCnt[7];
static int memo[15625];
static int pow5[7];
static bool winState(int code) {
    int &res = memo[code];
    if (res != -1) return res;
    int tmp = code;
    int remainingSum = 0;
    int c[7];
    for (int v = 1; v <= 6; ++v) { c[v] = tmp % 5; tmp /= 5; remainingSum += v * c[v]; }
    int currentSum = 84 - remainingSum;
    for (int v = 1; v <= 6; ++v) {
        if (c[v] > 0 && currentSum + v <= 31) {
            if (!winState(code - pow5[v - 1])) return res = 1;
        }
    }
    return res = 0;
}
int main() {
    pow5[0] = 1;
    for (int i = 1; i <= 6; ++i) pow5[i] = pow5[i - 1] * 5;
    memset(memo, -1, sizeof(memo));
    string line;
    string out;
    while (getline(cin, line)) {
        string s;
        for (char ch : line) if (ch >= '1' && ch <= '6') s.push_back(ch);
        if (s.empty()) continue;
        int cnt[7];
        for (int v = 1; v <= 6; ++v) cnt[v] = 4;
        for (char ch : line) {
            if (ch >= '1' && ch <= '6') cnt[ch - '0']--;
        }
        int code = 0;
        for (int v = 1; v <= 6; ++v) code += cnt[v] * pow5[v - 1];
        bool currentWins = winState(code);
        bool aTurn = (line.size() % 2 == 0); // count only digit chars in line
        // recompute move count from digit chars (line has no other chars normally)
        int moves = 0;
        for (char ch : line) if (ch >= '1' && ch <= '6') ++moves;
        aTurn = (moves % 2 == 0);
        char winner;
        if (currentWins) winner = aTurn ? 'A' : 'B';
        else winner = aTurn ? 'B' : 'A';
        out += line;
        out.push_back(' ');
        out.push_back(winner);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
