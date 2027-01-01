#include <bits/stdc++.h>
using namespace std;

static double deg2rad(double d) { return d * acos(-1.0) / 180.0; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        bool has = false;
        for (char c : line) if (!isspace((unsigned char)c)) { has = true; break; }
        if (has) lines.push_back(line);
    }
    if (lines.empty()) return 0;

    auto split = [](const string &s) {
        vector<string> tok;
        stringstream ss(s);
        string t;
        while (ss >> t) tok.push_back(t);
        return tok;
    };

    double D = stod(lines[0]);
    vector<string> a = split(lines[1]);
    double hA = stod(a[0]), latA = deg2rad(stod(a[1])), lonA = deg2rad(stod(a[2]));

    double R = D / 2.0;
    double rA = R + hA;
    double thA = acos(R / rA);

    vector<string> visible;
    for (size_t i = 2; i < lines.size(); ++i) {
        vector<string> t = split(lines[i]);
        if (t.size() < 4) continue;
        double hB = stod(t[0]), latB = deg2rad(stod(t[1])), lonB = deg2rad(stod(t[2]));
        string name = t[3];
        for (size_t k = 4; k < t.size(); ++k) name += " " + t[k];

        double rB = R + hB;
        double thB = acos(R / rB);
        double cd = sin(latA) * sin(latB) + cos(latA) * cos(latB) * cos(lonA - lonB);
        if (cd > 1.0) cd = 1.0; if (cd < -1.0) cd = -1.0;
        double delta = acos(cd);
        if (delta <= thA + thB + 1e-9) visible.push_back(name);
    }

    sort(visible.begin(), visible.end());
    for (const string &n : visible) cout << n << '\n';
    return 0;
}
