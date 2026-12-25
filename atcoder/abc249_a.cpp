#include <bits/stdc++.h>
using namespace std;

// Calculate total distance for a runner
int calc_distance(int walk_time, int speed, int rest_time, int total_time) {
    int cycle = walk_time + rest_time;
    int full_cycles = total_time / cycle;
    int rem = total_time % cycle;
    int walk_seconds = full_cycles * walk_time + min(walk_time, rem);
    return walk_seconds * speed;
}

int main() {
    int A, B, C, D, E, F, X;
    cin >> A >> B >> C >> D >> E >> F >> X;

    int taka = calc_distance(A, B, C, X);
    int aoki = calc_distance(D, E, F, X);

    if (taka > aoki) {
        cout << "Takahashi" << endl;
    } else if (taka < aoki) {
        cout << "Aoki" << endl;
    } else {
        cout << "Draw" << endl;
    }
    return 0;
}
