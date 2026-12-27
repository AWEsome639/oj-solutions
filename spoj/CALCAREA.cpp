#include <bits/stdc++.h>
// CALCAREA - Calculate the Area
// Shoelace formula with __int128 accumulation and ceiling division

using namespace std;

// Function to print __int128 as decimal
void print128(__int128 x) {
    if (x == 0) {
        putchar('0');
        return;
    }
    char buf[50];
    int pos = 0;
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    while (x) {
        buf[pos++] = '0' + x % 10;
        x /= 10;
    }
    for (int i = pos - 1; i >= 0; --i) putchar(buf[i]);
}

int main() {
    int N;
    scanf("%d", &N);
    vector<pair<long long, long long>> pts(N);
    for (int i = 0; i < N; ++i) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        pts[i] = {x, y};
    }
    __int128 area2 = 0;
    for (int i = 0; i < N; ++i) {
        int j = (i + 1) % N;
        area2 += (__int128)pts[i].first * pts[j].second;
        area2 -= (__int128)pts[j].first * pts[i].second;
    }
    if (area2 < 0) area2 = -area2;
    __int128 result = (area2 + 1) / 2;
    print128(result);
    putchar('\n');
    return 0;
}
