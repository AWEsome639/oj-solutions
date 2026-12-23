#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    // Difference array for range additions
    vector<int> diff(N + 2, 0);

    for (int i = 0; i < K; ++i) {
        int A, B;
        cin >> A >> B;
        ++diff[A];
        --diff[B + 1];
    }

    // Recover final heights using prefix sums
    vector<int> heights;
    heights.reserve(N);

    int current = 0;
    for (int i = 1; i <= N; ++i) {
        current += diff[i];
        heights.push_back(current);
    }

    // N is odd, so the median is the element at index N / 2
    nth_element(heights.begin(), heights.begin() + N / 2, heights.end());
    cout << heights[N / 2] << '\n';

    return 0;
}
