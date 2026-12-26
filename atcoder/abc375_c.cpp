#include <bits/stdc++.h>
using namespace std;

// ABC375 C: operation l (0-based, l=0..N/2-1) rotates the square [l,N-1-l]^2
// by T(x,y)=(y,N-1-x), setting new[T(x,y)]=old[x][y]. A cell on layer
// k=min(i,j,N-1-i,N-1-j) lies inside squares l=0..k and is rotated exactly
// k+1 times. T preserves each layer, so the final value at position q is
// A[T^{-(k+1)}(q)]. The inverse of T is (u,v)->(N-1-v,u). Apply it
// (k+1)%4 times. O(N^2) total (9e6 cells for N=3000).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    vector<string> B(N, string(N, '.'));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int k = min(min(i, j), min(N - 1 - i, N - 1 - j));
            int steps = (k + 1) % 4;
            int x = i, y = j;
            for (int t = 0; t < steps; ++t) {
                int nx = N - 1 - y;
                int ny = x;
                x = nx;
                y = ny;
            }
            B[i][j] = A[x][y];
        }
    }
    for (int i = 0; i < N; ++i) cout << B[i] << '\n';
    return 0;
}
