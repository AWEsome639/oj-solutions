#include <bits/stdc++.h>
// Stack-based solution: count how many pairs can be removed
// Each operation removes an adjacent '0' and '1'
// The process is equivalent to removing as many adjacent '01' or '10' as possible

int main() {
    std::string S;
    std::cin >> S;
    std::stack<char> stk;
    int removed = 0;
    for (char c : S) {
        if (!stk.empty() && stk.top() != c) {
            // Remove a pair of different colors
            stk.pop();
            removed += 2;
        } else {
            stk.push(c);
        }
    }
    std::cout << removed << '\n';
    return 0;
}
