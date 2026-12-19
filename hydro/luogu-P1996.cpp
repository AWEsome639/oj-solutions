#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Keep the people still in the circle in their circular order.
    vector<int> v;
    v.reserve(n);
    for (int i = 1; i <= n; ++i) v.push_back(i);

    int idx = 0;               // position of the person who says "1"
    bool first = true;

    while (!v.empty()) {
        // Count m people starting from idx, the m-th one leaves the circle.
        idx = (idx + m - 1) % (int)v.size();
        if (!first) printf(" ");
        printf("%d", v[idx]);
        first = false;
        v.erase(v.begin() + idx);   // after erase idx points to the next person
    }
    printf("\n");
    return 0;
}
