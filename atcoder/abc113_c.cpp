#include <bits/stdc++.h>
using namespace std;

// Structure to store city information
struct City {
    int idx;    // original input index (1-based)
    int pref;   // prefecture number
    int year;   // year established
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<City> cities(M);
    for (int i = 0; i < M; ++i) {
        int P, Y;
        cin >> P >> Y;
        cities[i] = {i, P, Y};
    }

    // For each prefecture, store (year, original index)
    vector<vector<pair<int, int>>> pref_cities(N + 1); // 1-based

    for (const auto& city : cities) {
        pref_cities[city.pref].emplace_back(city.year, city.idx);
    }

    // For each prefecture, sort its cities by year and assign order
    vector<pair<int, int>> city_order(M); // (prefecture, order) for each city idx

    for (int p = 1; p <= N; ++p) {
        auto& v = pref_cities[p];
        sort(v.begin(), v.end());
        for (int i = 0; i < (int)v.size(); ++i) {
            int idx = v[i].second;
            city_order[idx] = {p, i + 1}; // order is 1-based
        }
    }

    // Output IDs in input order
    for (int i = 0; i < M; ++i) {
        int p = city_order[i].first;
        int x = city_order[i].second;
        printf("%06d%06d\n", p, x);
    }

    return 0;
}
