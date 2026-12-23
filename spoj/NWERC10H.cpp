#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> buy(1002, 0), sell(1002, 0);
        long long stockPrice = -1;

        for (int i = 0; i < n; ++i) {
            string type, word1, word2;
            int x, y;

            cin >> type >> x >> word1 >> word2 >> y;

            if (type == "buy") {
                long long need = x;

                // Match against sell orders from the lowest ask price.
                for (int p = 1; p <= y && need > 0; ++p) {
                    long long take = min(need, sell[p]);
                    if (take > 0) {
                        sell[p] -= take;
                        need -= take;
                        stockPrice = p;
                    }
                }

                if (need > 0) {
                    buy[y] += need;
                }
            } else {
                long long need = x;

                // Match against buy orders from the highest bid price.
                for (int p = 1000; p >= y && need > 0; --p) {
                    long long take = min(need, buy[p]);
                    if (take > 0) {
                        buy[p] -= take;
                        need -= take;
                        stockPrice = y;
                    }
                }

                if (need > 0) {
                    sell[y] += need;
                }
            }

            int ask = -1;
            int bid = -1;

            for (int p = 1; p <= 1000; ++p) {
                if (sell[p] > 0) {
                    ask = p;
                    break;
                }
            }

            for (int p = 1000; p >= 1; --p) {
                if (buy[p] > 0) {
                    bid = p;
                    break;
                }
            }

            if (ask == -1) cout << "- ";
            else cout << ask << ' ';

            if (bid == -1) cout << "- ";
            else cout << bid << ' ';

            if (stockPrice == -1) cout << "-\n";
            else cout << stockPrice << '\n';
        }
    }

    return 0;
}
