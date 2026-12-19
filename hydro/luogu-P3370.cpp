#include <bits/stdc++.h>

/* 64 KiB chunk buffer for streaming input. */
static char chunk[1 << 16];

int main() {
    std::unordered_set<std::string> seen;
    std::string cur;
    long n = 0;
    bool have_n = false;
    size_t got;

    while ((got = fread(chunk, 1, sizeof(chunk), stdin)) > 0) {
        for (size_t i = 0; i < got; ++i) {
            char c = chunk[i];
            if (c == '\n' || c == '\r') {
                if (!cur.empty()) {
                    if (!have_n) {                    /* first line is N */
                        n = atol(cur.c_str());
                        have_n = true;
                        seen.reserve((size_t)n * 2 + 8);
                    } else {
                        seen.emplace(std::move(cur));  /* moves the buffer */
                    }
                    cur.clear();
                }
            } else {
                cur.push_back(c);
            }
        }
    }
    if (!cur.empty() && have_n) seen.emplace(std::move(cur));

    printf("%zu\n", seen.size());
    return 0;
}
