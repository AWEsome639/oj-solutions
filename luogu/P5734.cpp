// P5734 【深基6.例6】文字处理软件
#include <cstdio>
#include <cstring>
#include <string>

using namespace std;

int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;
    static char buf[100005];
    scanf("%s", buf);
    string doc = buf;
    bool first = true;
    for (int k = 0; k < q; ++k) {
        int op;
        if (scanf("%d", &op) != 1) break;
        string out;
        if (op == 1) {
            scanf("%s", buf);
            doc += buf;
            out = doc;
        } else if (op == 2) {
            int a, b;
            scanf("%d %d", &a, &b);
            if (a > (int)doc.size()) doc.clear();
            else doc = doc.substr((size_t)a, (size_t)b);
            out = doc;
        } else if (op == 3) {
            int a;
            scanf("%d %s", &a, buf);
            if (a > (int)doc.size()) a = (int)doc.size();
            doc.insert((size_t)a, buf);
            out = doc;
        } else {
            scanf("%s", buf);
            size_t p = doc.find(buf);
            char t[32];
            snprintf(t, sizeof t, "%d", (p == string::npos) ? -1 : (int)p);
            out = t;
        }
        if (!first) putchar('\n');
        first = false;
        fputs(out.c_str(), stdout);
    }
    return 0;
}
