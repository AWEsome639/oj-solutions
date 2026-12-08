// P1703 那个什么密码2 = Vigenère 加密 + n 次区间翻转
// m ≤ 1000、n ≤ 1e5 ⇒ 朴素翻转 O(n·m) = 1e8 可过
#include <cstdio>
#include <cstring>
#include <cctype>
#include <algorithm>
using namespace std;
static char key[1005], msg[1005];
int main() {
    if (scanf("%s", key) != 1) return 0;
    if (scanf("%s", msg) != 1) return 0;
    int kl = (int)strlen(key), ml = (int)strlen(msg);
    for (int i = 0; i < ml; ++i) {
        int mv = toupper((unsigned char)msg[i]) - 'A';
        int kv = toupper((unsigned char)key[i % kl]) - 'A';
        int cv = (mv + kv) % 26;
        msg[i] = isupper((unsigned char)msg[i]) ? (char)('A' + cv) : (char)('a' + cv);
    }
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int q = 0; q < n; ++q) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (l < 1) l = 1;
        if (r > ml) r = ml;
        if (l < r) reverse(msg + l - 1, msg + r);
    }
    printf("%s\n", msg);
    return 0;
}
