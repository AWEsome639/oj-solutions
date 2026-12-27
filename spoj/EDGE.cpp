#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    string s;
    while (getline(cin, s)) {
        // Initial position and direction
        int x = 300, y = 420;
        int dx = 1, dy = 0; // east

        // Output initial moveto and first lineto
        printf("%d %d moveto\n", x, y);
        x += dx * 10;
        y += dy * 10;
        printf("%d %d lineto\n", x, y);

        for (char c : s) {
            // Turn
            int ndx, ndy;
            if (c == 'A') {
                // Clockwise: (dx,dy) -> (dy,-dx)
                ndx = dy;
                ndy = -dx;
            } else if (c == 'V') {
                // Counter-clockwise: (dx,dy) -> (-dy,dx)
                ndx = -dy;
                ndy = dx;
            } else {
                continue; // Ignore invalid chars
            }
            dx = ndx;
            dy = ndy;
            x += dx * 10;
            y += dy * 10;
            printf("%d %d lineto\n", x, y);
        }
        printf("stroke\nshowpage\n");
    }
    return 0;
}
