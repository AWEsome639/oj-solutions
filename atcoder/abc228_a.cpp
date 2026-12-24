#include <bits/stdc++.h>
using namespace std;

// Check if time x is in [s, t) on a 24-hour clock
bool in_interval(int s, int t, int x) {
    if (s < t) {
        // Interval does not wrap around midnight
        return s <= x && x < t;
    } else {
        // Interval wraps around midnight
        return (s <= x && x < 24) || (0 <= x && x < t);
    }
}

int main() {
    int S, T, X;
    cin >> S >> T >> X;

    // At 30 minutes past X o'clock, the hour is X, minute is 30
    // The light is ON if X:30 is in [S:00, T:00)
    // But if S == X and X:30 is the first 30 minutes after turning on, it's ON
    // If T == X, at X:30 the light is already OFF

    // Since the light is ON at [S, T), but at S:00 it just turned ON, so S:30 is ON
    // At T:00 it turns OFF, so T:30 is OFF

    // So, we check if X is in [S, T) (with wrap around)
    // But if X == S, it's ON at S:30
    // If X == T, it's OFF at T:30

    // But if S < T, [S, T) is S <= X < T
    // If S > T, [S, 24) U [0, T), i.e., S <= X < 24 or 0 <= X < T

    // But at S:30, it's ON, so X == S is always ON

    // But if S < T and X == T, it's OFF
    // If S > T and X == T, it's OFF

    // So, just use in_interval(S, T, X)
    if (in_interval(S, T, X)) {
        cout << "Yes" << endl;
    } else if (X == S) {
        // Special case: at S:30, just turned ON
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
