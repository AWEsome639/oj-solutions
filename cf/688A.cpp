#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, d;
    cin >> n >> d;
    int max_streak = 0, curr_streak = 0;
    for (int i = 0; i < d; ++i) {
        string s;
        cin >> s;
        if (s.find('0') != string::npos) {
            curr_streak++;
            max_streak = max(max_streak, curr_streak);
        } else {
            curr_streak = 0;
        }
    }
    cout << max_streak << endl;
    return 0;
}