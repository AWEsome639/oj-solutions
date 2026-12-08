// UOJ #248 【Rujia Liu's Present 7】Guess the Fake Coin
// Interactive: n coins, exactly one is slightly HEAVIER. Balance scale, the two
// pans must hold the SAME number of coins. At most 5 "Test" commands per group.
// Strategy: greedy ternary partition of the still-possible set.
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        vector<int> cand;
        cand.reserve(n);
        for (int i = 1; i <= n; ++i) cand.push_back(i);

        while (cand.size() > 1) {
            size_t m = cand.size();
            int r;
            if (m == 2) {  // k would be 0; one direct 1-vs-1 weighing
                printf("Test %d %d\n", cand[0], cand[1]);
                fflush(stdout);
                if (scanf("%d", &r) != 1) return 0;
                int pick = (r < 0) ? cand[1] : cand[0];  // r==0 impossible, keep cand[0]
                cand.assign(1, pick);
                break;
            }
            size_t k = m / 3;  // k >= 1 here
            printf("Test");
            for (size_t i = 0; i < k; ++i) printf(" %d", cand[i]);
            for (size_t i = k; i < 2 * k; ++i) printf(" %d", cand[i]);
            printf("\n");
            fflush(stdout);
            if (scanf("%d", &r) != 1) return 0;
            vector<int> nxt;
            if (r > 0) {
                nxt.assign(cand.begin(), cand.begin() + (long)k);
            } else if (r < 0) {
                nxt.assign(cand.begin() + (long)k, cand.begin() + (long)(2 * k));
            } else {
                nxt.assign(cand.begin() + (long)(2 * k), cand.end());
            }
            cand.swap(nxt);
        }
        if (cand.empty()) cand.push_back(1);  // only on a contradictory judge, never in valid play
        printf("Answer %d\n", cand[0]);
        fflush(stdout);
    }
    return 0;
}
