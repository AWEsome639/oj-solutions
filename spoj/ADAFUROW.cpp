#include <bits/stdc++.h>
using namespace std;

// Maximum index for a furrow or a vegetable kind is 20000.
static const int MAXV = 20005;

// One dense bitset of vegetable kinds for each furrow.
static bitset<MAXV> furrow[MAXV];
static int cnt[MAXV];

int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;

    while (q--) {
        char op;
        int x, y;
        scanf(" %c %d %d", &op, &x, &y);

        if (op == '+') {
            furrow[x].set(y);
            ++cnt[x];
        } else if (op == '-') {
            furrow[x].reset(y);
            --cnt[x];
        } else {
            int inter;

            if (x == y) {
                inter = cnt[x];
            } else if (cnt[x] == 0 || cnt[y] == 0) {
                inter = 0;
            } else {
                bitset<MAXV> common = furrow[x] & furrow[y];
                inter = (int)common.count();
            }

            int total = cnt[x] + cnt[y];

            if (op == 'v') {
                printf("%d\n", total - inter);
            } else if (op == '^') {
                printf("%d\n", inter);
            } else if (op == '!') {
                printf("%d\n", total - 2 * inter);
            } else {
                printf("%d\n", cnt[x] - inter);
            }
        }
    }

    return 0;
}
