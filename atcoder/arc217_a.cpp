#include <cstdio>
#include <vector>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        std::vector<int> res;
        res.reserve(N);
        int d[4] = {1, 3, 2, 4};
        for (int k = 0; 4 * k + 1 <= N; k++) {
            for (int j = 0; j < 4; j++) {
                int v = 4 * k + d[j];
                if (v <= N) res.push_back(v);
            }
        }
        for (size_t i = 0; i < res.size(); i++) printf("%d%c", res[i], i + 1 == res.size() ? '\n' : ' ');
    }
    return 0;
}
