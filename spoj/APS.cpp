#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qn(T);
    int maxN = 1;
    for (int i = 0; i < T; i++) {
        scanf("%d", &qn[i]);
        if (qn[i] > maxN) maxN = qn[i];
    }
    vector<int> spf(maxN + 1, 0);
    for (int i = 2; i <= maxN; i++) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= maxN) {
                for (long long j = (long long)i * i; j <= maxN; j += i) {
                    if (spf[(int)j] == 0) spf[(int)j] = i;
                }
            }
        }
    }
    vector<pair<int, int> > ord(T);
    for (int i = 0; i < T; i++) ord[i] = make_pair(qn[i], i);
    sort(ord.begin(), ord.end());
    vector<long long> ans(T, 0);
    long long sum = 0;
    int p = 0;
    for (int n = 2; n <= maxN; n++) {
        sum += spf[n];
        while (p < T && ord[p].first == n) {
            ans[ord[p].second] = sum;
            p++;
        }
    }
    string out;
    out.reserve((size_t)T * 14);
    for (int i = 0; i < T; i++) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
