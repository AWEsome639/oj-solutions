#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    cin >> S;
    int n = S.size();
    // match[i] = index of matching ')' for '(' at i, or matching '(' for ')' at i
    vector<int> match(n, -1);
    vector<int> st;
    for (int i = 0; i < n; i++) {
        if (S[i] == '(') {
            st.push_back(i);
        } else if (S[i] == ')') {
            int j = st.back();
            st.pop_back();
            match[i] = j;
            match[j] = i;
        }
    }
    // For each position, the "segment start" j for a ')' at i is match[i] (the matching '(').
    // We need to remove all letters in [match[i], i].
    // Use a stack of "active letters" per depth, or use a global structure:
    // We process left to right. When we see a letter, we add it to the current "scope".
    // When we see ')', we remove all letters added since the matching '('.
    // We need to check for duplicates within the current scope (i.e., letters that are currently in the box).
    // The box contains letters from all currently open segments (nested).
    // Actually, the box contains letters from all letters that have been added and not yet removed.
    // When we hit ')', we remove all letters added since the matching '('.
    // So we can maintain a stack of letters added, and a count of each letter currently in the box.
    // When we add a letter, if its count is already > 0, we fail.
    // When we remove, we decrement counts for letters added since the matching '('.
    // We can use a stack of (letter, position) and a stack of "marks" for where each '(' is.
    vector<int> cnt(26, 0);
    vector<pair<char, int>> letterStack; // letter and its position (for debugging, but we just need letters)
    vector<int> markStack; // positions of '(' in the letterStack (i.e., how many letters were added before this '(')
    bool ok = true;
    for (int i = 0; i < n; i++) {
        if (S[i] == '(') {
            markStack.push_back(letterStack.size());
        } else if (S[i] == ')') {
            int mark = markStack.back();
            markStack.pop_back();
            // remove all letters added since mark
            for (int k = letterStack.size() - 1; k >= mark; k--) {
                char c = letterStack[k].first;
                cnt[c - 'a']--;
            }
            letterStack.resize(mark);
        } else {
            // lowercase letter
            int idx = S[i] - 'a';
            if (cnt[idx] > 0) {
                ok = false;
                break;
            }
            cnt[idx]++;
            letterStack.push_back({S[i], i});
        }
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
