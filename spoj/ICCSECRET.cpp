#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        string pattern;
        cin >> pattern;

        int digits = static_cast<int>(pattern.size()) + 1;
        string answer;
        vector<int> st;
        st.reserve(digits);

        for (int i = 0; i < digits; ++i) {
            st.push_back(i + 1);

            if (i == digits - 1 || pattern[i] == 'A') {
                while (!st.empty()) {
                    answer.push_back(static_cast<char>('0' + st.back()));
                    st.pop_back();
                }
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
