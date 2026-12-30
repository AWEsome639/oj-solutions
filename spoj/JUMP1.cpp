#include <bits/stdc++.h>
using namespace std;

/*
  JUMP1 - Jumping Hands

  The three hands jump once per second:
    hour   : 1/43200 ring per second
    minute : 1/3600  ring per second
    second : 1/60    ring per second
  The centre of gravity of a hand is at its midpoint; the total centre of
  gravity P(t) is the mass-weighted average of the three midpoints.
  The path length from start to end is the sum, over every second, of the
  Euclidean distance between P(t) and P(t+1).

  Precompute unit direction vectors for every hand position modulo its
  period, then simulate all seconds in the interval.  The number of seconds
  is at most 86399, so a direct O(number of seconds) loop is fast.

  Input: datasets until a line containing -1:
    L1 L2 L3 M1 M2 M3 start_time end_time
  where times are hh:mm:ss.
*/

static double hcos[43200], hsin[43200];
static double mcos[3600], msin[3600];
static double scos[60], ssin[60];

static int parseTime(const string &t) {
    int h = 0, m = 0, s = 0;
    char c1 = 0, c2 = 0;
    stringstream ss(t);
    ss >> h >> c1 >> m >> c2 >> s;
    return h * 3600 + m * 60 + s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const double PI = acos(-1.0);
    for (int i = 0; i < 43200; i++) {
        double a = 2.0 * PI * i / 43200.0;
        hcos[i] = cos(a);
        hsin[i] = sin(a);
    }
    for (int i = 0; i < 3600; i++) {
        double a = 2.0 * PI * i / 3600.0;
        mcos[i] = cos(a);
        msin[i] = sin(a);
    }
    for (int i = 0; i < 60; i++) {
        double a = 2.0 * PI * i / 60.0;
        scos[i] = cos(a);
        ssin[i] = sin(a);
    }

    int L1, L2, L3, M1, M2, M3;
    while (cin >> L1) {
        if (L1 == -1) break;
        cin >> L2 >> L3 >> M1 >> M2 >> M3;
        string startTime, endTime;
        cin >> startTime >> endTime;

        int t1 = parseTime(startTime);
        int t2 = parseTime(endTime);
        if (t1 > t2) swap(t1, t2);

        double w1 = M1 * (L1 / 2.0);
        double w2 = M2 * (L2 / 2.0);
        double w3 = M3 * (L3 / 2.0);
        double totalMass = M1 + M2 + M3;

        auto position = [&](int t, double &x, double &y) {
            int ih = t % 43200;
            int im = t % 3600;
            int is = t % 60;
            x = (w1 * hcos[ih] + w2 * mcos[im] + w3 * scos[is]) / totalMass;
            y = (w1 * hsin[ih] + w2 * msin[im] + w3 * ssin[is]) / totalMass;
        };

        double px, py;
        position(t1, px, py);
        double answer = 0.0;
        for (int t = t1; t < t2; t++) {
            double nx, ny;
            position(t + 1, nx, ny);
            answer += hypot(nx - px, ny - py);
            px = nx;
            py = ny;
        }

        cout << fixed << setprecision(2) << answer << '\n';
    }
    return 0;
}
