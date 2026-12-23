#include <bits/stdc++.h>
// RK Sorting - Frequency Sort
// Input: N numbers, sort by frequency desc, then by first appearance
using namespace std;

int main() {
    int N, C;
    cin >> N >> C;
    vector<int> a(N);
    unordered_map<int, int> freq; // frequency count
    unordered_map<int, int> first; // first appearance index
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
        freq[a[i]]++;
        if (first.find(a[i]) == first.end()) {
            first[a[i]] = i;
        }
    }
    // Prepare vector of (number, freq, first_pos)
    vector<tuple<int, int, int>> info;
    for (int i = 0; i < N; ++i) {
        info.emplace_back(a[i], freq[a[i]], first[a[i]]);
    }
    // Sort: by freq desc, then by first appearance asc
    sort(info.begin(), info.end(), [](const tuple<int,int,int>& x, const tuple<int,int,int>& y) {
        if (get<1>(x) != get<1>(y)) return get<1>(x) > get<1>(y);
        return get<2>(x) < get<2>(y);
    });
    // Output sorted numbers
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << get<0>(info[i]);
    }
    cout << '\n';
    return 0;
}
