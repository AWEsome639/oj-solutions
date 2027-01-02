#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

const double EPS = 0.01;

double dist(double x1, double y1, double x2, double y2) {
    return hypot(x2 - x1, y2 - y1);
}

// Round to two decimals, as the judge compares sides and angles at 2-digit precision.
double r2(double v) {
    return floor(v * 100.0 + 0.5) / 100.0;
}

int main() {
    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        double x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

        // Side lengths: a opposite point 1, b opposite point 2, c opposite point 3.
        double a = dist(x2, y2, x3, y3);
        double b = dist(x1, y1, x3, y3);
        double c = dist(x1, y1, x2, y2);

        double ra = r2(a), rb = r2(b), rc = r2(c);
        bool eq = fabs(ra - rb) < EPS && fabs(rb - rc) < EPS;
        bool iso = fabs(ra - rb) < EPS || fabs(rb - rc) < EPS || fabs(ra - rc) < EPS;

        string side;
        if (eq) side = "Equilateral";
        else if (iso) side = "Isosceles";
        else side = "Scalene";

        // Sort sides; z is the largest, opposite the largest angle.
        vector<double> s = {a, b, c};
        sort(s.begin(), s.end());
        double x = s[0], y = s[1], z = s[2];

        double cs = (x * x + y * y - z * z) / (2.0 * x * y);
        if (cs > 1.0) cs = 1.0;
        if (cs < -1.0) cs = -1.0;
        double theta = acos(cs) * 180.0 / acos(-1.0);
        double rt = r2(theta);

        string ang;
        if (eq) ang = "Equiangular";
        else if (fabs(rt - 90.0) < EPS) ang = "Right Triangle";
        else if (rt > 90.0) ang = "Obtuse";
        else ang = "Acute";

        cout << "Scenario #" << tc << ": " << side << " " << ang << "\n";
    }
    return 0;
}
