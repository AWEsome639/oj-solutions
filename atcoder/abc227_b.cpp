#include <bits/stdc++.h>
using namespace std;
bool is_possible(int s) {
    for (int a = 1; a <= 1000; ++a) {
        for (int b = 1; b <= 1000; ++b) {
            int area = 4 * a * b + 3 * a + 3 * b;
            if (area == s) return true;
            if (area > s) break;
        }
        if (4 * a * 1 + 3 * a + 3 > s) break;
    }
    return false;
}
int main() {
    int N;
    cin >> N;
    vector<int> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    int wrong = 0;
    for (int i = 0; i < N; ++i) if (!is_possible(S[i])) ++wrong;
    cout << wrong << endl;
    return 0;
}
