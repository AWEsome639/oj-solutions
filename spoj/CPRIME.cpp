#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> xs;
    int x;
    while (scanf("%d", &x) == 1 && x != 0) xs.push_back(x);
    if (xs.empty()) return 0;
    int maxX = *max_element(xs.begin(), xs.end());
    vector<bool> comp(maxX + 1, false);
    for (int i = 2; (long long)i * i <= maxX; ++i) {
        if (!comp[i]) {
            for (long long j = (long long)i * i; j <= maxX; j += i) comp[(int)j] = true;
        }
    }
    vector<pair<int, int>> order;
    order.reserve(xs.size());
    for (int i = 0; i < (int)xs.size(); ++i) order.push_back({xs[i], i});
    sort(order.begin(), order.end());
    vector<int> piCount(xs.size(), 0);
    int cnt = 0, ptr = 0;
    for (int v = 2; v <= maxX && ptr < (int)order.size(); ++v) {
        if (!comp[v]) ++cnt;
        while (ptr < (int)order.size() && order[ptr].first == v) {
            piCount[order[ptr].second] = cnt;
            ++ptr;
        }
    }
    string out;
    char buf[64];
    for (int i = 0; i < (int)xs.size(); ++i) {
        double pi = (double)piCount[i];
        double est = (double)xs[i] / log((double)xs[i]);
        double err = fabs(pi - est) / pi * 100.0;
        snprintf(buf, sizeof(buf), "%.1f\n", err);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
