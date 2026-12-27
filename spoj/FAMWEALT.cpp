#include <bits/stdc++.h>
using namespace std;

// Function to compute the ratio for a given node index and ancestor gender
double get_ratio(int idx) {
    // The root is always female
    bool parent_female = true;
    // Get the bits of idx except the leading 1
    vector<int> bits;
    int tmp = idx;
    while (tmp > 1) {
        bits.push_back(tmp & 1);
        tmp >>= 1;
    }
    reverse(bits.begin(), bits.end());
    double ratio = 1.0;
    for (int b : bits) {
        if (b == 0) {
            // Left child (male)
            ratio *= 0.5;
            parent_female = false;
        } else {
            // Right child (female)
            if (parent_female) {
                ratio *= 0.25;
            } else {
                ratio *= 0.5;
            }
            parent_female = true;
        }
    }
    return ratio;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int x, y;
        double W;
        scanf("%d %d %lf", &x, &y, &W);
        double rx = get_ratio(x);
        double ry = get_ratio(y);
        double ans = W * ry / rx;
        printf("%.6f\n", ans);
    }
    return 0;
}
