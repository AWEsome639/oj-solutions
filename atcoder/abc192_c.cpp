#include <bits/stdc++.h>
using namespace std;

// Function to compute g1(x): digits sorted descending
int g1(int x) {
    string s = to_string(x);
    sort(s.begin(), s.end(), greater<char>());
    return stoi(s);
}

// Function to compute g2(x): digits sorted ascending
int g2(int x) {
    string s = to_string(x);
    sort(s.begin(), s.end());
    return stoi(s);
}

// Function f(x) = g1(x) - g2(x)
int f(int x) {
    return g1(x) - g2(x);
}

int main() {
    int N, K;
    cin >> N >> K;
    int a = N;
    // To detect cycles, use a map from value to step index
    unordered_map<int, int> seen;
    vector<int> seq;
    for (int i = 0; i <= K; ++i) {
        if (seen.count(a)) {
            // Cycle detected
            int cycle_start = seen[a];
            int cycle_len = i - cycle_start;
            int idx = cycle_start + (K - cycle_start) % cycle_len;
            cout << seq[idx] << endl;
            return 0;
        }
        seen[a] = i;
        seq.push_back(a);
        if (i == K) {
            cout << a << endl;
            return 0;
        }
        a = f(a);
    }
    // Should not reach here
    return 0;
}
