#include <bits/stdc++.h>
using namespace std;

// Structure to store restaurant information
struct Restaurant {
    string city;
    int score;
    int id;
};

int main() {
    int N;
    cin >> N;
    vector<Restaurant> restaurants(N);
    for (int i = 0; i < N; ++i) {
        cin >> restaurants[i].city >> restaurants[i].score;
        restaurants[i].id = i + 1; // 1-based index
    }

    // Custom sort: first by city lex, then by score descending
    sort(restaurants.begin(), restaurants.end(), [](const Restaurant &a, const Restaurant &b) {
        if (a.city != b.city) return a.city < b.city;
        return a.score > b.score;
    });

    // Output the ids in the sorted order
    for (const auto &r : restaurants) {
        cout << r.id << endl;
    }

    return 0;
}
