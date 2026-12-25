#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int sx, sy, tx, ty;
    cin >> sx >> sy >> tx >> ty;

    int dx = tx - sx;
    int dy = ty - sy;

    string ans;

    // First trip: (sx,sy) -> (tx,ty)
    ans += string(dy, 'U');
    ans += string(dx, 'R');

    // Back: (tx,ty) -> (sx,sy)
    ans += string(dy, 'D');
    ans += string(dx, 'L');

    // Second trip: detour around
    // Go one left, one up, then to (tx,ty+1)
    ans += 'L';
    ans += string(dy+1, 'U');
    ans += string(dx+1, 'R');
    ans += 'D';

    // Back: detour around
    ans += 'R';
    ans += string(dy+1, 'D');
    ans += string(dx+1, 'L');
    ans += 'U';

    cout << ans << endl;
    return 0;
}
