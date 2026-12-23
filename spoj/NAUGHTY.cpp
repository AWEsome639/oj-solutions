#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> balls(n);
    map<int, int> top_count, both_count, bottom_count;
    set<int> candidates;

    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        balls[i] = {a, b};
        top_count[a]++;
        if (a == b) {
            both_count[a]++;
        } else {
            bottom_count[b]++;
        }
        candidates.insert(a);
        candidates.insert(b);
    }

    int need = (n + 1) / 2;
    int answer = INT_MAX;

    for (int x : candidates) {
        int top = top_count[x];
        int both = both_count[x];
        int bottom = bottom_count[x];
        // balls with x on top: top
        // balls with x on bottom only: bottom
        // balls with x on both: both
        // To get at least 'need' balls with x on top,
        // we can rotate some balls with x on bottom (but not already on top)
        int have = top;
        int can_rotate = bottom;
        if (have >= need) {
            answer = min(answer, 0);
        } else if (have + can_rotate >= need) {
            answer = min(answer, need - have);
        }
        // else, not enough balls to make x appear on top at least 'need' times
    }

    if (answer == INT_MAX) {
        cout << "Impossible\n";
    } else {
        cout << answer << '\n';
    }

    return 0;
}
