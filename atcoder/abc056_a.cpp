#include <bits/stdc++.h>
// Honest or Dishonest game
// Input: a (AtCoDeer: H=honest, D=dishonest), b (AtCoDeer's statement about TopCoDeer: H=honest, D=dishonest)
// Output: TopCoDeer's actual honesty: H or D

int main() {
    char a, b;
    std::cin >> a >> b;
    // If AtCoDeer is honest, his statement is true
    // If AtCoDeer is dishonest, his statement is false (i.e., flip b)
    char result;
    if (a == 'H') {
        result = b;
    } else {
        result = (b == 'H' ? 'D' : 'H');
    }
    std::cout << result << std::endl;
    return 0;
}
