#include <bits/stdc++.h>
using namespace std;

bool isOpen(char c) { return c == '(' || c == '['; }
bool matches(char o, char c) {
    return (o == '(' && c == ')') || (o == '[' && c == ']');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int N;
    cin >> N;
    vector<int> typ(N);
    vector<char> ch(N);
    int fronts = 0;
    for (int i = 0; i < N; ++i) {
        cin >> typ[i] >> ch[i];
        if (typ[i] == 0) ++fronts;
    }
    int len0 = (int)s.size();
    int total = len0 + N;
    vector<char> arr(total);
    for (int i = 0; i < len0; ++i) arr[fronts + i] = s[i];
    int L = fronts, R = fronts + len0 - 1;
    vector<int> pos(N);
    int lpos = fronts, rpos = fronts + len0;
    for (int i = 0; i < N; ++i) {
        if (typ[i] == 0) {
            --lpos;
            arr[lpos] = ch[i];
            pos[i] = lpos;
        } else {
            arr[rpos] = ch[i];
            pos[i] = rpos;
            ++rpos;
        }
    }
    vector<int> match(total, -1);
    vector<int> st;
    st.reserve(total);
    for (int i = 0; i < total; ++i) {
        char c = arr[i];
        if (isOpen(c)) {
            st.push_back(i);
        } else {
            if (!st.empty() && matches(arr[st.back()], c)) {
                int j = st.back();
                st.pop_back();
                match[i] = j;
                match[j] = i;
            } else {
                st.clear();
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        int p = pos[i];
        int ans = 0;
        if (isOpen(arr[p])) {
            if (typ[i] == 0) {
                L = p;
                int j = match[p];
                if (j != -1 && j <= R) ans = j - p + 1;
            } else {
                R = p;
                ans = 0; // new opening bracket at the end cannot end a regular substring
            }
        } else {
            if (typ[i] == 1) {
                R = p;
                int j = match[p];
                if (j != -1 && j >= L) ans = p - j + 1;
            } else {
                L = p;
                ans = 0; // new closing bracket at the front cannot start a regular substring
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
