#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long prev;
    cin >> prev;

    long long positive = 0;
    long long negative = 0;

    for (int i = 2; i <= n; ++i) {
        long long x;
        cin >> x;
        long long diff = x - prev;

        if (diff > 0) {
            positive += diff;
        } else {
            negative -= diff;
        }

        prev = x;
    }

    long long operations = max(positive, negative);
    long long results = (positive > negative ? positive - negative : negative - positive) + 1;

    cout << operations << '\n';
    cout << results << '\n';

    return 0;
}
