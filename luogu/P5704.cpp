#include <cstdio>

int main() {
    char c;
    if (scanf("%c", &c) != 1) return 0;
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    printf("%c\n", c);
    return 0;
}
