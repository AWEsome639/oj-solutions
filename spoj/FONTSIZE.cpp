#include <bits/stdc++.h>
using namespace std;
bool canFit(const vector<string> &words, double W, double H, double f) {
    if (f <= 1e-12) return true;
    double cw = (2.0 / 3.0) * f;
    int lines = 1;
    double cur = 0.0;
    for (const auto &w : words) {
        double ww = (double)w.size() * cw;
        if (ww > W + 1e-9) return false;
        if (cur <= 1e-12) cur = ww;
        else if (cur + cw + ww <= W + 1e-9) cur += cw + ww;
        else { ++lines; cur = ww; }
    }
    return (double)lines * f <= H + 1e-9;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double W, H;
    if (!(cin >> W >> H)) return 0;
    string line;
    getline(cin, line);
    getline(cin, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    istringstream iss(line);
    vector<string> words;
    string w;
    while (iss >> w) words.push_back(w);
    if (W <= 0 || H <= 0 || words.empty()) { cout << fixed << setprecision(6) << 0.0 << '\n'; return 0; }
    double lo = 0.0, hi = max(W, H) + 10.0;
    for (int it = 0; it < 100; ++it) {
        double mid = (lo + hi) / 2.0;
        if (canFit(words, W, H, mid)) lo = mid;
        else hi = mid;
    }
    cout << fixed << setprecision(6) << lo << '\n';
    return 0;
}
