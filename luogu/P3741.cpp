// P3741 小果的键盘：至多改一个字符，最大化 VK 出现次数
#include <cstdio>
#include <cstring>
#include <string>

using namespace std;

static int countVK(const string &s) {
    int c = 0;
    for (size_t i = 0; i + 1 < s.size(); ++i)
        if (s[i] == 'V' && s[i + 1] == 'K') { ++c; ++i; }
    return c;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[512];
    if (scanf("%s", buf) != 1) return 0;
    string s = buf;
    int len = (int)s.size();
    int best = countVK(s);
    const char cand[2] = {'V', 'K'};
    for (int i = 0; i < len && i < n; ++i) {
        char old = s[i];
        for (int k = 0; k < 2; ++k) {
            s[i] = cand[k];
            int v = countVK(s);
            if (v > best) best = v;
        }
        s[i] = old;
    }
    printf("%d", best);
    return 0;
}
