#include <bits/stdc++.h>
using namespace std;

int main() {
    const int NEED = 3000;
    const int LIM = 60000;
    vector<int> q;
    q.reserve(LIM);
    for (int i = 2; i <= LIM; i++) q.push_back(i);
    vector<int> lucky;
    lucky.reserve(NEED);
    while ((int)lucky.size() < NEED && !q.empty()) {
        int step = q[0];
        lucky.push_back(step);
        vector<int> nq;
        nq.reserve(q.size());
        for (size_t i = 1; i < q.size(); i++) {
            if ((long long)i % step != 0) nq.push_back(q[i]);
        }
        q.swap(nq);
    }
    int n;
    string out;
    while (scanf("%d", &n) == 1 && n != 0) {
        if (n >= 1 && n <= (int)lucky.size()) {
            out += to_string(lucky[n - 1]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
