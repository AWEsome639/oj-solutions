#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    // box_cards[i]: multiset of numbers in box i (1-based)
    vector<multiset<int>> box_cards(N + 1);

    // num_boxes[x]: set of boxes that contain at least one card with number x
    // Since i in 1..2e5, size is 2e5+1
    const int MAX_NUM = 200000;
    vector<set<int>> num_boxes(MAX_NUM + 1);

    for (int q = 0; q < Q; ++q) {
        int t;
        cin >> t;
        if (t == 1) {
            int i, j;
            cin >> i >> j;
            box_cards[j].insert(i);
            num_boxes[i].insert(j);
        } else if (t == 2) {
            int i;
            cin >> i;
            // Output all numbers in box i in ascending order (with duplicates)
            for (auto it = box_cards[i].begin(); it != box_cards[i].end(); ++it) {
                if (it != box_cards[i].begin()) cout << ' ';
                cout << *it;
            }
            cout << '\n';
        } else if (t == 3) {
            int i;
            cin >> i;
            // Output all boxes containing number i, in ascending order
            bool first = true;
            for (int box : num_boxes[i]) {
                if (!first) cout << ' ';
                cout << box;
                first = false;
            }
            cout << '\n';
        }
    }
    return 0;
}
