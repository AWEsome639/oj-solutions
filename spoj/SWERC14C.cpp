// SWERC14C - Golf Bot
// Reach a hole in one stroke (d in K) or two strokes (d = a + b, a,b in K).
#include <cstdio>
#include <bitset>
#include <vector>
using namespace std;

const int MAXD = 200000;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    bitset<MAXD + 1> K;
    vector<int> ks;
    ks.reserve(N);
    for (int i = 0; i < N; ++i) {
        int x;
        scanf("%d", &x);
        if (!K[x]) {
            K[x] = 1;
            ks.push_back(x);
        }
    }
    bitset<MAXD + 1> R = K;
    for (int k : ks) {
        R |= (K << k);
    }
    int M;
    scanf("%d", &M);
    int ans = 0;
    for (int i = 0; i < M; ++i) {
        int d;
        scanf("%d", &d);
        if (d <= MAXD && R[d]) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
