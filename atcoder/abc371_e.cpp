#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> last(N + 1, -1);
    long long ans = 0;
    for (int i = 0; i < N; i++) {
        int a; cin >> a;
        long long left = (long long)(i - last[a]);
        long long right = (long long)(N - i);
        ans += left * right;
        last[a] = i;
    }
    cout << ans << "\n";
    return 0;
}
