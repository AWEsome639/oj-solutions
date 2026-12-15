#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int size = 0) {
        init(size);
    }

    void init(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void add(int index, int value) {
        for (++index; index <= n; index += index & -index) {
            bit[index] += value;
        }
    }

    // Returns the 0-based index of the k-th remaining position (k is 1-based).
    int kth(int k) const {
        int index = 0;
        int step = 1;
        while ((step << 1) <= n) step <<= 1;

        for (; step > 0; step >>= 1) {
            int next = index + step;
            if (next <= n && bit[next] < k) {
                index = next;
                k -= bit[next];
            }
        }
        return index;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<string> initial(N);
    for (int i = 0; i < N; ++i) {
        cin >> initial[i];
    }

    int M;
    cin >> M;

    vector<string> newBooks(M);
    vector<int> insertPos(M);

    for (int i = 0; i < M; ++i) {
        cin >> newBooks[i] >> insertPos[i];
    }

    int total = N + M;
    vector<string> finalBooks(total);

    Fenwick fenwick(total);
    for (int i = 0; i < total; ++i) {
        fenwick.add(i, 1);
    }

    // Process insertions backwards to determine the final position of each new book.
    for (int i = M - 1; i >= 0; --i) {
        int finalPos = fenwick.kth(insertPos[i] + 1);
        finalBooks[finalPos] = newBooks[i];
        fenwick.add(finalPos, -1);
    }

    // The remaining positions are occupied by the original books in order.
    int originalIndex = 0;
    for (int i = 0; i < total; ++i) {
        if (finalBooks[i].empty()) {
            finalBooks[i] = initial[originalIndex++];
        }
    }

    int Q;
    cin >> Q;

    while (Q--) {
        int position;
        cin >> position;
        cout << finalBooks[position] << '\n';
    }

    return 0;
}
