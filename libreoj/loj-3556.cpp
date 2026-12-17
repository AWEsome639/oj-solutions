#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N <= 1) {
        printf("0\n");
        return 0;
    }
    int P = 1;
    while (P < N) P <<= 1;

    // Bitonic sorting network on P wires, written with ascending comparators
    // only. For every block of size 2*half, the first layer compares mirrored
    // pairs of the two halves, then each half is merged by its usual bitonic
    // merge stages. Padding wires N..P-1 are treated as +infinity: an
    // ascending comparator (i < j) with i < N <= j never changes wire i
    // (real < +inf holds), so those commands are simply omitted.
    vector<vector<pair<int, int> > > layers;
    for (int half = 1; half < P; half <<= 1) {
        int S = half << 1;
        vector<pair<int, int> > first;
        for (int l = 0; l < P; l += S) {
            int m = l + half - 1;
            int i = m, j = m + 1;
            while (i >= l) {
                if (i < N && j < N) first.push_back(make_pair(i, j));
                i--;
                j++;
            }
        }
        layers.push_back(first);
        for (int step = half >> 1; step >= 1; step >>= 1) {
            vector<pair<int, int> > layer;
            for (int l = 0; l < P; l += S) {
                for (int t = 0; t < 2; t++) {
                    int base = l + t * half;
                    for (int off = 0; off < half; off++) {
                        if ((off & step) == 0) {
                            int i = base + off;
                            int j = base + off + step;
                            if (i < N && j < N) layer.push_back(make_pair(i, j));
                        }
                    }
                }
            }
            layers.push_back(layer);
        }
    }

    int cnt = 0;
    for (size_t k = 0; k < layers.size(); k++) if (!layers[k].empty()) cnt++;
    printf("%d\n", cnt);
    for (size_t k = 0; k < layers.size(); k++) {
        if (layers[k].empty()) continue;
        for (size_t j = 0; j < layers[k].size(); j++) {
            if (j) printf(" ");
            printf("CMPSWP R%d R%d", layers[k][j].first + 1, layers[k][j].second + 1);
        }
        printf("\n");
    }
    return 0;
}
