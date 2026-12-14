#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const long long P = 1000000007LL;
const ull BASE = 1000000000ULL;

long long pw(long long a, long long b){ long long r=1; a%=P; while(b){ if(b&1) r=r*a%P; a=a*a%P; b>>=1; } return r; }

struct Big {
    vector<ull> v; // little endian, base 1e9
    bool isZero() const { return v.size()==1 && v[0]==0; }
    void trim(){ while (v.size()>1 && v.back()==0) v.pop_back(); }
    long long modP() const {
        long long r = 0;
        for (int i = (int)v.size()-1; i >= 0; i--) r = (long long)(( (ull)r * BASE + v[i] ) % (ull)P);
        return r;
    }
    void divP() {
        ull rem = 0;
        for (int i = (int)v.size()-1; i >= 0; i--) {
            ull cur = rem * BASE + v[i];
            ull q = cur / (ull)P;
            rem = cur % (ull)P;
            v[i] = q;
        }
        trim();
    }
};

Big parse(const string& s, int& sign) {
    Big b; sign = 1;
    size_t i = 0;
    if (!s.empty() && s[0]=='-') { sign=-1; i=1; }
    else if (!s.empty() && s[0]=='+') { i=1; }
    string t = s.substr(i);
    int L = (int)t.size();
    for (int end = L; end > 0; end -= 9) {
        int start = max(0, end-9);
        ull val = 0;
        for (int k = start; k < end; k++) val = val*10 + (ull)(t[k]-'0');
        b.v.push_back(val);
    }
    if (b.v.empty()) b.v.push_back(0);
    b.trim();
    return b;
}

int main(){
    string sa, sb;
    if (!(cin >> sa >> sb)) return 0;
    int sgnA, sgnB;
    Big A = parse(sa, sgnA), B = parse(sb, sgnB);
    if (B.isZero()) { cout << "No Solution!\n"; return 0; }
    if (A.isZero()) { cout << "0\n"; return 0; }
    int va = 0, vb = 0;
    while (A.modP() == 0) { A.divP(); va++; }
    while (B.modP() == 0) { B.divP(); vb++; }
    if (va > vb) { cout << "0\n"; return 0; }
    if (va < vb) { cout << "No Solution!\n"; return 0; }
    long long r = (long long)A.modP() * pw(B.modP(), P-2) % P;
    if (sgnA * sgnB < 0) {
        if (r != 0) cout << "-" << r << "\n"; else cout << "0\n";
    } else cout << r << "\n";
    return 0;
}
