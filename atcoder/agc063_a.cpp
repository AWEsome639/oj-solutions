#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    int cntA = 0;
    for (int k = 1; k <= N; k++) {
        if (S[k - 1] == 'A') cntA++;
        if (S[k] == 'A') cntA++;
        cout << (cntA * 2 >= k + 1 ? "Alice" : "Bob") << "\n";
        if (S[k] == 'A') cntA--;
    }
    return 0;
}
