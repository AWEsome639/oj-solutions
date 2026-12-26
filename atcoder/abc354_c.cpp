#include <bits/stdc++.h>
// Card elimination problem
// No GCC builtins, no boost, pure ASCII

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<tuple<int, int, int>> cards(N); // (A_i, C_i, idx)
    for (int i = 0; i < N; ++i) {
        int A, C;
        cin >> A >> C;
        cards[i] = make_tuple(A, C, i + 1); // 1-based index
    }

    // Sort by strength descending
    sort(cards.begin(), cards.end(), [](const tuple<int,int,int>& a, const tuple<int,int,int>& b) {
        return get<0>(a) > get<0>(b);
    });

    vector<int> survivors;
    int min_cost = INT_MAX;
    for (const auto& card : cards) {
        int A = get<0>(card);
        int C = get<1>(card);
        int idx = get<2>(card);
        // If C < min_cost so far, this card cannot be eliminated
        if (C < min_cost) {
            survivors.push_back(idx);
            min_cost = C;
        }
        // else, this card can be eliminated by a stronger card with lower cost
    }

    // Output survivors in ascending order
    sort(survivors.begin(), survivors.end());
    cout << survivors.size() << '\n';
    for (size_t i = 0; i < survivors.size(); ++i) {
        if (i) cout << ' ';
        cout << survivors[i];
    }
    cout << '\n';
    return 0;
}
