#include <bits/stdc++.h>
// Simple interval intersection problem
// Input: A B C D
// Output: length of overlap between [A,B) and [C,D)
int main() {
    int A, B, C, D;
    std::cin >> A >> B >> C >> D;
    int left = std::max(A, C);
    int right = std::min(B, D);
    int overlap = right - left;
    if (overlap < 0) overlap = 0;
    std::cout << overlap << std::endl;
    return 0;
}
