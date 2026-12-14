#include <bits/stdc++.h>
using namespace std;

int n;
long long a[25];
vector<pair<long long, int> > leftStates, rightStates;

void generateStates(int pos, int end, int base, long long sum, int mask,
                    vector<pair<long long, int> > &states) {
    if (pos == end) {
        states.push_back(make_pair(sum, mask));
        return;
    }

    generateStates(pos + 1, end, base, sum, mask, states);

    int bit = 1 << (pos - base);
    generateStates(pos + 1, end, base, sum + a[pos], mask | bit, states);
    generateStates(pos + 1, end, base, sum - a[pos], mask | bit, states);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int n1 = n / 2;

    generateStates(0, n1, 0, 0, 0, leftStates);
    generateStates(n1, n, n1, 0, 0, rightStates);

    sort(leftStates.begin(), leftStates.end());
    leftStates.erase(unique(leftStates.begin(), leftStates.end()), leftStates.end());

    sort(rightStates.begin(), rightStates.end());
    rightStates.erase(unique(rightStates.begin(), rightStates.end()), rightStates.end());

    vector<char> used(1 << n, 0);
    int answer = 0;

    for (size_t i = 0; i < leftStates.size(); ++i) {
        long long need = -leftStates[i].first;
        int leftMask = leftStates[i].second;

        vector<pair<long long, int> >::iterator it = lower_bound(
            rightStates.begin(),
            rightStates.end(),
            make_pair(need, numeric_limits<int>::min())
        );

        while (it != rightStates.end() && it->first == need) {
            int fullMask = leftMask | (it->second << n1);

            if (fullMask != 0 && !used[fullMask]) {
                used[fullMask] = 1;
                ++answer;
            }

            ++it;
        }
    }

    cout << answer << '\n';
    return 0;
}
