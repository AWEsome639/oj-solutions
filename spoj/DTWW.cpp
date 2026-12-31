#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
static bool feasible(const std::vector<std::string>& w, long long W, long long L){
    long long lines = 1;
    long long cur = 0;
    size_t i;
    for (i = 0; i < w.size(); i++) {
        long long len = (long long)w[i].size();
        if (cur == 0) {
            if (len > W) return false;
            cur = len;
        } else if (cur + 1 + len <= W) {
            cur += 1 + len;
        } else {
            lines++;
            if (lines > L) return false;
            cur = len;
        }
    }
    return lines <= L;
}
int main(){
    std::string line;
    while (std::getline(std::cin, line)) {
        long long L = 0, N = 0;
        if (sscanf(line.c_str(), "%lld %lld", &L, &N) != 2) continue;
        if (L == -1 && N == -1) break;
        std::string text;
        if (!std::getline(std::cin, text)) break;
        std::vector<std::string> words;
        size_t i = 0;
        while (i < text.size()) {
            while (i < text.size() && text[i] == ' ') i++;
            size_t j = i;
            while (j < text.size() && text[j] != ' ') j++;
            if (j > i) words.push_back(text.substr(i, j - i));
            i = j;
        }
        long long maxlen = 0, total = 0;
        for (i = 0; i < words.size(); i++) {
            long long len = (long long)words[i].size();
            if (len > maxlen) maxlen = len;
            total += len + 1;
        }
        long long lo = maxlen, hi = total + 1;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (feasible(words, mid, L)) hi = mid; else lo = mid + 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
