#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (line[0] == '*') break;
        lines.push_back(line);
    }
    string out;
    size_t idx = 0;
    while (idx < lines.size()) {
        string header = lines[idx++];
        int cols = (int)header.size();
        vector<vector<string>> rows;
        while (idx < lines.size()) {
            string cur = lines[idx];
            bool isHeader = !cur.empty();
            for (char ch : cur) if (ch != '<' && ch != '=' && ch != '>') { isHeader = false; break; }
            if (isHeader) break;
            vector<string> row;
            size_t start = 0;
            while (true) {
                size_t p = cur.find('&', start);
                if (p == string::npos) { row.push_back(cur.substr(start)); break; }
                row.push_back(cur.substr(start, p - start));
                start = p + 1;
            }
            rows.push_back(row);
            ++idx;
        }
        vector<int> w(cols, 0);
        for (auto &row : rows)
            for (int c = 0; c < cols && c < (int)row.size(); ++c)
                w[c] = max(w[c], (int)row[c].size());
        int total = cols - 1;
        for (int c = 0; c < cols; ++c) total += w[c] + 2;
        string border;
        border.reserve(total + 2);
        border.push_back('@');
        border += string(total, '-');
        border.push_back('@');
        border.push_back('\n');
        out += border;
        for (int ri = 0; ri < (int)rows.size(); ++ri) {
            const auto &row = rows[ri];
            out.push_back('|');
            for (int c = 0; c < cols; ++c) {
                if (c > 0) out.push_back('|');
                int len = (int)row[c].size();
                int pad = w[c] - len;
                int left = 0, right = 0;
                if (header[c] == '<') { left = 0; right = pad; }
                else if (header[c] == '>') { left = pad; right = 0; }
                else { left = pad / 2; right = pad - left; }
                out.push_back(' ');
                out.append(left, ' ');
                out += row[c];
                out.append(right, ' ');
                out.push_back(' ');
            }
            out.push_back('|');
            out.push_back('\n');
            if (ri == 0 && rows.size() >= 2) {
                out.push_back('|');
                for (int c = 0; c < cols; ++c) {
                    out += string(w[c] + 2, '-');
                    if (c + 1 < cols) out.push_back('+');
                }
                out.push_back('|');
                out.push_back('\n');
            }
        }
        out += border;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
