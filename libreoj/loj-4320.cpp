#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<string> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    int forced = 0, opt = 0;
    for (int i = 0; i < n; i++) {
        int p[3][2] = {{0,5},{1,4},{2,3}};
        for (int k = 0; k < 3; k++) {
            int x = p[k][0], y = p[k][1];
            if (a[i][x] == 'X' && a[i][y] == '.') { a[i][y] = 'X'; forced++; }
            else if (a[i][x] == '.' && a[i][y] == 'X') { a[i][x] = 'X'; forced++; }
            else if (a[i][x] == '.' && a[i][y] == '.') opt++;
        }
    }
    if (m < forced || (m - forced) % 2 != 0 || m > forced + 2 * opt) {
        printf("Impossible\n");
        return 0;
    }
    int fillPairs = (m - forced) / 2;
    for (int i = 0; i < n && fillPairs > 0; i++) {
        int p[3][2] = {{0,5},{1,4},{2,3}};
        for (int k = 0; k < 3 && fillPairs > 0; k++) {
            int x = p[k][0], y = p[k][1];
            if (a[i][x] == '.' && a[i][y] == '.') {
                a[i][x] = a[i][y] = 'X';
                fillPairs--;
            }
        }
    }
    for (int i = 0; i < n; i++) cout << a[i] << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
