#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        long long w, r, g, b;
        cin >> w >> r >> g >> b;
        // Find the maximum number of students S
        // Each student needs 4 balloons, not all the same color
        // So, the only forbidden set is 4 of the same color
        // The only way to "waste" balloons is if one color is much larger than the sum of the others

        // Total number of balloons
        long long total = w + r + g + b;
        // The maximum number of students is total / 4, but we cannot use all balloons if one color is too many
        // For any color x, if x > w+r+g+b - x, then we cannot use all x
        // So, the answer is min(total/4, w+r+g+b - max(w,r,g,b))
        long long max_color = max({w, r, g, b});
        long long S = min(total / 4, total - max_color);

        cout << "Case " << case_num << ": " << S << '\n';
    }
    return 0;
}
