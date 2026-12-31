#include <cstdio>
#include <vector>

int main() {
    int H, W, A, B;
    if (scanf("%d %d %d %d", &H, &W, &A, &B) != 4) return 0;
    std::vector<char> row(W + 1);
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            int z = ((i < B) && (j < A)) || ((i >= B) && (j >= A));
            row[j] = z ? '0' : '1';
        }
        row[W] = 0;
        printf("%s\n", row.data());
    }
    return 0;
}
