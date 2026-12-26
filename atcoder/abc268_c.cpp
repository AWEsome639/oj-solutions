#include <bits/stdc++.h>
using namespace std;

// ABC268 C: after k turns, the dish initially in front of person j is in
// front of person (j+k) mod N. Dish i is initially at pos[i]. Person i is
// happy when (pos[i]+k) mod N equals i-1, i, or i+1 (mod N). Thus each dish i
// contributes +1 to exactly three rotation counts k. Find the maximum count.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> p(N), pos(N);
    for (int j = 0; j < N; ++j) {
        cin >> p[j];
        pos[p[j]] = j;
    }
    vector<int> happy(N, 0);
    for (int i = 0; i < N; ++i) {
        for (int d = -1; d <= 1; ++d) {
            int targetPerson = (i + d + N) % N;
            int k = (targetPerson - pos[i] + N) % N;
            ++happy[k];
        }
    }
    cout << *max_element(happy.begin(), happy.end()) << '\n';
    return 0;
}
