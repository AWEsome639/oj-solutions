#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> counts(N);
    for (int i = 0; i < N; ++i) {
        cin >> counts[i];
    }

    // Find the total number of white hats
    int totalWhiteHats = -1;
    for (int whiteHats = 0; whiteHats <= N; ++whiteHats) {
        int seensByWhite = 0, seensByBlack = 0;
        bool ok = true;
        for (int i = 0; i < N; ++i) {
            if (counts[i] == whiteHats - 1) ++seensByWhite;
            else if (counts[i] == whiteHats) ++seensByBlack;
            else { ok = false; break; }
        }
        if (ok && seensByWhite == whiteHats && seensByBlack == N - whiteHats) {
            if (totalWhiteHats == -1) totalWhiteHats = whiteHats;
            else { totalWhiteHats = -1; break; }
        }
    }

    cout << totalWhiteHats << endl;
    return 0;
}
