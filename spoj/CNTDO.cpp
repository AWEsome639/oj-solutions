#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> arr(N);
        set<int> s;
        for (int i = 0; i < N; ++i) {
            cin >> arr[i];
            s.insert(arr[i]);
        }
        int cnt = 0;
        for (int i = 0; i < N; ++i) {
            if (arr[i] % 2 == 0 && s.count(arr[i] / 2)) {
                cnt++;
            }
        }
        cout << cnt << '\n';
    }
    return 0;
}
