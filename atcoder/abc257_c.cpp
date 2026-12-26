#include <bits/stdc++.h>
using namespace std;

// Structure to store weight and type (child/adult)
struct Person {
    int w;
    int type; // 0: child, 1: adult
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    string S;
    cin >> S;
    vector<int> W(N);
    for (int i = 0; i < N; ++i) {
        cin >> W[i];
    }

    // Store persons as (weight, type)
    vector<Person> people(N);
    for (int i = 0; i < N; ++i) {
        people[i] = {W[i], S[i] - '0'};
    }

    // Sort by weight
    sort(people.begin(), people.end(), [](const Person& a, const Person& b) {
        return a.w < b.w;
    });

    // Initial correct count: if X is very small, all judged as adults
    // So only real adults are correct
    int total_adult = 0;
    for (int i = 0; i < N; ++i) {
        if (people[i].type == 1) total_adult++;
    }
    int correct = total_adult;
    int ans = correct;

    // For each unique weight, process all people with that weight at once
    int i = 0;
    while (i < N) {
        int j = i;
        // Find the range of people with the same weight
        while (j < N && people[j].w == people[i].w) ++j;

        // For all people with weight == people[i].w,
        // if they are adult, moving X from <w to >=w will make them incorrect
        // if they are child, moving X from <w to >=w will make them correct
        for (int k = i; k < j; ++k) {
            if (people[k].type == 1) {
                correct--;
            } else {
                correct++;
            }
        }
        ans = max(ans, correct);
        i = j;
    }

    cout << ans << '\n';
    return 0;
}
