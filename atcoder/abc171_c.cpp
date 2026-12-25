#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    // Read input
    long long N;
    cin >> N;

    // Precompute the starting number for each length
    // start[i]: the first number with i letters
    // For length 1: start[1] = 1
    // For length 2: start[2] = 27
    // For length 3: start[3] = 703
    // For length 4: start[4] = 18279
    // For length 5: start[5] = 475255
    // etc.
    vector<long long> start;
    start.push_back(0); // dummy for 0-length
    long long curr = 1;
    long long pow26 = 1;
    while (curr <= N) {
        start.push_back(curr);
        pow26 *= 26;
        curr += pow26;
    }
    int len = start.size() - 1; // maximum possible length

    // Find the length of the name for N
    int name_len = 1;
    for (int i = 1; i < (int)start.size(); ++i) {
        if (N >= start[i]) name_len = i;
        else break;
    }

    // The offset in this length
    long long offset = N - start[name_len];

    // Build the name (like base-26, but 'a' is 0)
    string res(name_len, 'a');
    for (int i = name_len - 1; i >= 0; --i) {
        res[i] = 'a' + (offset % 26);
        offset /= 26;
    }

    cout << res << endl;
    return 0;
}
