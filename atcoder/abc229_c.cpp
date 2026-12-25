#include <bits/stdc++.h>
using namespace std;

// Cheese struct: stores deliciousness per gram and available grams
struct Cheese {
    int64_t a; // deliciousness per gram
    int b;     // available grams
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    int64_t w;
    cin >> n >> w;

    vector<Cheese> cheeses(n);
    for (int i = 0; i < n; ++i) {
        cin >> cheeses[i].a >> cheeses[i].b;
    }

    // Sort cheeses by deliciousness per gram in descending order
    sort(cheeses.begin(), cheeses.end(), [](const Cheese& x, const Cheese& y) {
        return x.a > y.a;
    });

    int64_t total = 0;
    for (int i = 0; i < n && w > 0; ++i) {
        int take = min<int64_t>(cheeses[i].b, w);
        total += cheeses[i].a * take;
        w -= take;
    }

    cout << total << '\n';
    return 0;
}
