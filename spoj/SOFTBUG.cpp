#include <bits/stdc++.h>
// SOFTBUG - Software Bugs
// Read input until EOF, remove all "BUG" substrings iteratively

int main() {
    std::string st;
    int c;
    while ((c = getchar()) != EOF) {
        st.push_back((char)c);
        // Check if last 3 chars are "BUG"
        if (st.size() >= 3 &&
            st[st.size()-3] == 'B' &&
            st[st.size()-2] == 'U' &&
            st[st.size()-1] == 'G') {
            // Remove last 3 chars
            st.resize(st.size() - 3);
        }
    }
    // Output the result
    fwrite(st.data(), 1, st.size(), stdout);
    return 0;
}
