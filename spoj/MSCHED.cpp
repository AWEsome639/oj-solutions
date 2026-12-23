#include <bits/stdc++.h>
using namespace std;

// Structure to store each cow's milk and deadline
struct Cow {
    int g, d;
    bool operator<(const Cow& other) const {
        return d < other.d;
    }
};

int main() {
    int n;
    scanf("%d", &n);
    vector<Cow> cows(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &cows[i].g, &cows[i].d);
    }

    // Sort cows by deadline
    sort(cows.begin(), cows.end());

    // Min-heap to keep track of selected cows' milk amounts
    priority_queue<int, vector<int>, greater<int>> pq;

    for (int i = 0; i < n; ++i) {
        if ((int)pq.size() < cows[i].d) {
            // If we still have time slots before deadline, add this cow
            pq.push(cows[i].g);
        } else if (!pq.empty() && pq.top() < cows[i].g) {
            // If current cow gives more milk than the smallest in pq, replace it
            pq.pop();
            pq.push(cows[i].g);
        }
    }

    // Sum up the milk from selected cows
    int ans = 0;
    while (!pq.empty()) {
        ans += pq.top();
        pq.pop();
    }
    printf("%d\n", ans);
    return 0;
}
