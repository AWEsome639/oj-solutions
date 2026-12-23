#include <bits/stdc++.h>
using namespace std;

struct Query {
    int type; // 1 for range sum, 2 for prepend
    int l, r; // for type 1 queries
    int x;    // for type 2 queries
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input the initial array
    int N;
    cin >> N;
    vector<int> initial(N);
    for (int i = 0; i < N; ++i) {
        cin >> initial[i];
    }

    // Input the queries
    int Q;
    cin >> Q;
    vector<Query> queries(Q);
    vector<int> prep; // To store all x values from type 2 queries
    for (int i = 0; i < Q; ++i) {
        cin >> queries[i].type;
        if (queries[i].type == 1) {
            cin >> queries[i].l >> queries[i].r;
        } else if (queries[i].type == 2) {
            cin >> queries[i].x;
            prep.push_back(queries[i].x);
        }
    }

    // Build the final array
    int P = prep.size();
    reverse(prep.begin(), prep.end()); // Reverse prep to get the correct order
    vector<long long> final(P + N);
    for (int i = 0; i < P; ++i) {
        final[i] = prep[i];
    }
    for (int i = 0; i < N; ++i) {
        final[P + i] = initial[i];
    }

    // Compute prefix sums
    vector<long long> pref(P + N + 1, 0);
    for (int i = 1; i <= P + N; ++i) {
        pref[i] = pref[i - 1] + final[i - 1];
    }

    // Process the queries
    int pos = P; // Initial position of the first element in the current array
    for (const auto& query : queries) {
        if (query.type == 1) {
            // Range sum query
            int l = query.l, r = query.r;
            cout << pref[pos + r] - pref[pos + l - 1] << '\n';
        } else if (query.type == 2) {
            // Prepend query
            --pos;
        }
    }

    return 0;
}
