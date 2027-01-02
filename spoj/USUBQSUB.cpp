// USUBQSUB - Update Sub-Matrix & Query Sub-Matrix
// 2D range add / range sum with a 2D difference BIT (four BITs).
// Difference D[x][y]; point value A[x][y] = prefix-sum of D.
// Rectangle [1..x]x[1..y] element sum =
//   (x+1)(y+1) sum D - (y+1) sum i D - (x+1) sum j D + sum i j D.
#include <cstdio>
#include <vector>
using namespace std;

static int N;

struct BIT2 {
    vector<vector<long long>> b;
    BIT2(int n) : b(n + 2, vector<long long>(n + 2, 0)) {}
    void add(int x, int y, long long v) {
        if (x < 1 || y < 1 || x > N || y > N) return;
        for (int i = x; i <= N; i += i & -i)
            for (int j = y; j <= N; j += j & -j)
                b[i][j] += v;
    }
    long long sum(int x, int y) {
        long long s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                s += b[i][j];
        return s;
    }
};

int main() {
    int M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    BIT2 b00(N), b10(N), b01(N), b11(N);

    auto diffAdd = [&](int x, int y, long long v) {
        b00.add(x, y, v);
        b10.add(x, y, v * x);
        b01.add(x, y, v * y);
        b11.add(x, y, v * x * y);
    };

    auto rangeAdd = [&](int x1, int y1, int x2, int y2, long long k) {
        diffAdd(x1, y1, k);
        diffAdd(x1, y2 + 1, -k);
        diffAdd(x2 + 1, y1, -k);
        diffAdd(x2 + 1, y2 + 1, k);
    };

    auto prefix = [&](int x, int y) -> long long {
        if (x <= 0 || y <= 0) return 0;
        long long s00 = b00.sum(x, y);
        long long s10 = b10.sum(x, y);
        long long s01 = b01.sum(x, y);
        long long s11 = b11.sum(x, y);
        return (long long)(x + 1) * (y + 1) * s00
             - (long long)(y + 1) * s10
             - (long long)(x + 1) * s01
             + s11;
    };

    auto rangeSum = [&](int x1, int y1, int x2, int y2) -> long long {
        return prefix(x2, y2) - prefix(x1 - 1, y2)
             - prefix(x2, y1 - 1) + prefix(x1 - 1, y1 - 1);
    };

    while (M--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            printf("%lld\n", rangeSum(x1, y1, x2, y2));
        } else {
            int x1, y1, x2, y2;
            long long k;
            scanf("%d %d %d %d %lld", &x1, &y1, &x2, &y2, &k);
            rangeAdd(x1, y1, x2, y2, k);
        }
    }
    return 0;
}
