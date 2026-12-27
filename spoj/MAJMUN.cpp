#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long XM, YM, XB, YB;
    cin >> XM >> YM >> XB >> YB;
    int N;
    cin >> N;
    string s;
    cin >> s;

    const int dx[8] = {0, -1, -1, -1, 0, 1, 1, 1};
    const int dy[8] = {1, 1, 0, -1, -1, -1, 0, 1};

    vector<int> dir(N + 1, 0);
    vector<pair<long long, long long>> P(N + 1);
    P[0] = {XM, YM};

    int cur = 0;
    for (int i = 1; i <= N; ++i) {
        int k = s[i - 1] - '0';
        cur = (cur + k) % 8;
        dir[i] = cur;
        P[i].first = P[i - 1].first + dx[cur];
        P[i].second = P[i - 1].second + dy[cur];
    }

    vector<pair<long long, long long>> E(N + 2, {0, 0}), O(N + 2, {0, 0});
    for (int i = N; i >= 1; --i) {
        E[i] = E[i + 1];
        O[i] = O[i + 1];
        int d = dir[i];
        if (d % 2 == 0) {
            E[i].first += dx[d];
            E[i].second += dy[d];
        } else {
            O[i].first += dx[d];
            O[i].second += dy[d];
        }
    }

    long double best = 1e100;
    const long double PI = acosl(-1.0L);
    const long double SQRT2 = sqrtl(2.0L);

    for (int t = 1; t <= N; ++t) {
        for (int delta = 0; delta < 8; ++delta) {
            long double ex = (long double)E[t].first;
            long double ey = (long double)E[t].second;
            long double ox = (long double)O[t].first;
            long double oy = (long double)O[t].second;

            long double vx, vy;
            if (delta % 2 == 0) {
                vx = ex + ox;
                vy = ey + oy;
            } else {
                vx = SQRT2 * ex + (1.0L / SQRT2) * ox;
                vy = SQRT2 * ey + (1.0L / SQRT2) * oy;
            }

            long double ang = delta * PI / 4.0L;
            long double cosv = cosl(ang);
            long double sinv = sinl(ang);
            long double rx = vx * cosv - vy * sinv;
            long double ry = vx * sinv + vy * cosv;

            long double fx = (long double)P[t - 1].first + rx;
            long double fy = (long double)P[t - 1].second + ry;

            long double dist = sqrtl((fx - (long double)XB) * (fx - (long double)XB) +
                                     (fy - (long double)YB) * (fy - (long double)YB));
            if (dist < best) best = dist;
        }
    }

    cout << fixed << setprecision(6) << (double)best << "\n";
    return 0;
}
