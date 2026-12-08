// LOJ 2602 「NOIP2012」Vigenère 密码
// 解密: m_i = (c_i - k_i) mod 26, 密钥循环使用, 保留密文的大小写
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string key, cipher;
    if (!getline(cin, key)) return 0;
    if (!getline(cin, cipher)) return 0;
    // 去掉可能存在的行尾 CR
    while (!key.empty() && (key.back() == '\r' || key.back() == '\n')) key.pop_back();
    while (!cipher.empty() && (cipher.back() == '\r' || cipher.back() == '\n')) cipher.pop_back();
    if (key.empty()) { cout << cipher << '\n'; return 0; }

    string plain;
    plain.reserve(cipher.size());
    size_t klen = key.size();
    for (size_t i = 0; i < cipher.size(); ++i) {
        char ch = cipher[i];
        char kc = key[i % klen];
        if (!isalpha((unsigned char)ch) || !isalpha((unsigned char)kc)) {
            plain.push_back(ch);   // 题面保证只有字母, 这里仅作兜底
            continue;
        }
        int base = islower((unsigned char)ch) ? 'a' : 'A';
        int ko = islower((unsigned char)kc) ? (kc - 'a') : (kc - 'A');
        int ci = ch - base;
        int mi = ((ci - ko) % 26 + 26) % 26;
        plain.push_back(char(base + mi));
    }
    cout << plain << '\n';
    return 0;
}
