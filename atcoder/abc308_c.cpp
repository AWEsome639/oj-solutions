#include <bits/stdc++.h>
// Coin Toss Success Rate Sort
// Input: N, then N lines of A_i B_i
// Output: indices 1..N sorted by descending A_i/(A_i+B_i), ties by ascending index

using namespace std;

struct Person {
    int idx;
    int64_t A, B;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Person> people(N);
    for (int i = 0; i < N; ++i) {
        int64_t A, B;
        cin >> A >> B;
        people[i] = {i + 1, A, B};
    }

    // Compare by cross-multiplying to avoid floating point
    auto cmp = [](const Person &p1, const Person &p2) {
        // Compare p1: A1/(A1+B1) vs p2: A2/(A2+B2)
        // Cross multiply: A1*(A2+B2) vs A2*(A1+B1)
        int64_t lhs = p1.A * (p2.A + p2.B);
        int64_t rhs = p2.A * (p1.A + p1.B);
        if (lhs != rhs) return lhs > rhs;
        return p1.idx < p2.idx;
    };

    sort(people.begin(), people.end(), cmp);

    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << people[i].idx;
    }
    cout << '\n';

    return 0;
}
