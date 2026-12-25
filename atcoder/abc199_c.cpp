#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;
    int Q;
    cin >> Q;

    bool flipped = false;

    for (int i = 0; i < Q; ++i) {
        int T, A, B;
        cin >> T >> A >> B;
        if (T == 1) {
            --A; --B;
            if (flipped) {
                if (A < N) A += N;
                else A -= N;
                if (B < N) B += N;
                else B -= N;
            }
            swap(S[A], S[B]);
        } else {
            flipped = !flipped;
        }
    }

    if (flipped) {
        S = S.substr(N) + S.substr(0, N);
    }

    cout << S << '\n';
    return 0;
}
