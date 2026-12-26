#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // read input
    int W, B;
    cin >> W >> B;

    // the base pattern
    string pat = "wbwbwwbwbwbw";
    int pat_len = pat.size();

    // since W,B <= 100, the substring we look for is at most 200 long
    // so, repeat the pattern enough times to cover all possible substrings
    string S = "";
    for (int i = 0; i < 20; ++i) S += pat;

    // try all substrings of length W+B
    bool found = false;
    for (int i = 0; i + W + B <= (int)S.size(); ++i) {
        int cnt_w = 0, cnt_b = 0;
        for (int j = 0; j < W + B; ++j) {
            if (S[i + j] == 'w') ++cnt_w;
            else if (S[i + j] == 'b') ++cnt_b;
        }
        if (cnt_w == W && cnt_b == B) {
            found = true;
            break;
        }
    }
    cout << (found ? "Yes" : "No") << endl;
    return 0;
}
