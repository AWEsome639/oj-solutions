#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::vector<int> A(N), B(N), idx(N);
    for (int i = 0; i < N; i++) scanf("%d", &A[i]);
    for (int i = 0; i < N; i++) scanf("%d", &B[i]);
    for (int i = 0; i < N; i++) idx[i] = i;
    std::sort(idx.begin(), idx.end(), [&](int x, int y) { return A[x] < A[y]; });
    std::vector<int> tails;
    tails.reserve(N);
    for (int i = 0; i < N; i++) {
        int b = B[idx[i]];
        std::vector<int>::iterator it = std::lower_bound(tails.begin(), tails.end(), b);
        if (it == tails.end()) tails.push_back(b);
        else *it = b;
    }
    printf("%d\n", N + (int)tails.size());
    return 0;
}
