#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    bool started = false;
    string out;
    while (getline(cin, line)) {
        // strip CR
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (!started) {
            if (line.find("Config:") != string::npos) started = true;
            continue;
        }
        size_t p = line.find_first_not_of(" \t");
        if (p == string::npos) continue;
        if (line[p] != '-') continue;
        size_t q = line.find_first_not_of(" \t", p + 1);
        if (q == string::npos) continue;
        size_t eq = line.find('=', q);
        if (eq == string::npos) continue;
        string name = line.substr(q, eq - q);
        while (!name.empty() && (name.back() == ' ' || name.back() == '\t')) name.pop_back();
        string spec = line.substr(eq + 1);
        size_t s = spec.find_first_not_of(" \t");
        spec = (s == string::npos) ? string() : spec.substr(s);
        if (spec.empty()) continue;
        vector<string> ws;
        string cur;
        for (size_t i = 0; i < spec.size(); i++) {
            if (spec[i] == ',') { ws.push_back(cur); cur.clear(); }
            else if (spec[i] != ' ' && spec[i] != '\t') cur += spec[i];
        }
        if (!cur.empty()) ws.push_back(cur);
        if (ws.empty()) continue;
        string inner;
        for (size_t i = 0; i < ws.size(); i++) {
            if (i) inner += " or ";
            inner += "word " + ws[i];
        }
        string bpf = "(" + inner + ") || (shout and (" + inner + "))";
        out += "<QUEUE  name=\"" + name + "\"\n";
        out += "        bpf = \"" + bpf + "\"\n";
        out += "/>\n";
    }
    out += "<QUEUE  name=\"OTHER\"\n";
    out += "        bpf = \"\"\n";
    out += "/>\n";
    fputs(out.c_str(), stdout);
    return 0;
}
