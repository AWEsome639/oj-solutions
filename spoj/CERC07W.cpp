#include <bits/stdc++.h>
using namespace std;
struct Prog {
    vector<int> code;
    vector<double> num;
};
bool isop(char c) { return c=='+'||c=='-'||c=='*'||c=='/'; }
// parse expression into RPN using code: positive small ints? Use struct Instr
struct Instr { int type; double val; }; // 0 const,1 x,2 +,3 -,4 *,5 /
vector<Instr> rpn;
void parseExpr(const string& s, size_t& p, int& prec, vector<Instr>& out);
void parseFactor(const string& s, size_t& p, vector<Instr>& out) {
    while (p < s.size() && isspace((unsigned char)s[p])) p++;
    if (p >= s.size()) return;
    if (s[p] == '(') {
        p++;
        parseExpr(s, p, *(new int(0)), out);
        while (p < s.size() && isspace((unsigned char)s[p])) p++;
        if (p < s.size() && s[p] == ')') p++;
    } else if (s[p] == 'x') {
        out.push_back(Instr{1, 0}); p++;
    } else if (s[p] == '-' || s[p] == '+') {
        char sign = s[p++];
        if (sign == '-') out.push_back(Instr{0, 0});
        parseFactor(s, p, out);
        if (sign == '-') out.push_back(Instr{3, 0});
    } else {
        size_t start = p;
        while (p < s.size() && (isdigit((unsigned char)s[p]) || s[p] == '.')) p++;
        string t = s.substr(start, p - start);
        double v = atof(t.c_str());
        out.push_back(Instr{0, v});
    }
}
void parseTerm(const string& s, size_t& p, vector<Instr>& out) {
    parseFactor(s, p, out);
    while (true) {
        while (p < s.size() && isspace((unsigned char)s[p])) p++;
        if (p < s.size() && (s[p] == '*' || s[p] == '/')) {
            char op = s[p++];
            parseFactor(s, p, out);
            out.push_back(Instr{op == '*' ? 4 : 5, 0});
        } else break;
    }
}
void parseExpr(const string& s, size_t& p, int& prec, vector<Instr>& out) {
    (void)prec;
    parseTerm(s, p, out);
    while (true) {
        while (p < s.size() && isspace((unsigned char)s[p])) p++;
        if (p < s.size() && (s[p] == '+' || s[p] == '-')) {
            char op = s[p++];
            parseTerm(s, p, out);
            out.push_back(Instr{op == '+' ? 2 : 3, 0});
        } else break;
    }
}
vector<Instr> parse(const string& s) {
    vector<Instr> out;
    size_t p = 0;
    int dummy = 0;
    parseExpr(s, p, dummy, out);
    return out;
}
double evalRPN(const vector<Instr>& c, double x) {
    double st[4096]; int top = 0;
    for (size_t i = 0; i < c.size(); i++) {
        const Instr& ins = c[i];
        if (ins.type == 0) st[top++] = ins.val;
        else if (ins.type == 1) st[top++] = x;
        else {
            double b = st[--top], a = st[--top];
            double r = 0;
            if (ins.type == 2) r = a + b;
            else if (ins.type == 3) r = a - b;
            else if (ins.type == 4) r = a * b;
            else if (ins.type == 5) r = a / b;
            st[top++] = r;
        }
    }
    return top ? st[top - 1] : 0.0;
}
typedef function<double(double)> Fn;
double simpson(const Fn& f, double a, double b) {
    double m = (a + b) * 0.5;
    return (b - a) / 6.0 * (f(a) + 4.0 * f(m) + f(b));
}
double adaptive(const Fn& f, double a, double b, double eps, double whole, int depth) {
    double m = (a + b) * 0.5;
    double left = simpson(f, a, m);
    double right = simpson(f, m, b);
    double delta = left + right - whole;
    if (depth <= 0 || fabs(delta) <= 15.0 * eps) return left + right + delta / 15.0;
    return adaptive(f, a, m, eps * 0.5, left, depth - 1) + adaptive(f, m, b, eps * 0.5, right, depth - 1);
}
double integrate(const Fn& f, double a, double b) {
    if (b <= a) return 0.0;
    double whole = simpson(f, a, b);
    double eps = 1e-9 * (1.0 + fabs(whole));
    return adaptive(f, a, b, eps, whole, 30);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string line;
    bool firstCup = true;
    while (true) {
        // read H B, skipping empty lines
        double H = 0, B = 0;
        bool got = false;
        while (getline(cin, line)) {
            string t = line;
            for (size_t i = 0; i < t.size(); i++) if (t[i] == ',' ) t[i] = ' ';
            stringstream ss(t);
            if (ss >> H >> B) { got = true; break; }
        }
        if (!got) break;
        if (H == 0 && B == 0) break;
        string rline, tline;
        getline(cin, rline);
        if (!rline.empty() && rline.back() == '\r') rline.pop_back();
        getline(cin, tline);
        if (!tline.empty() && tline.back() == '\r') tline.pop_back();
        // trim leading/trailing spaces not needed
        vector<Instr> R = parse(rline);
        vector<Instr> T = parse(tline);
        auto Rf = [&](double x) { return evalRPN(R, x); };
        auto Tf = [&](double x) { return evalRPN(T, x); };
        auto areaBottom = [&](double x) { double r = Rf(x); return r * r; };
        auto areaShell = [&](double x) { double r = Rf(x), t = Tf(x); return r * r - (r - t) * (r - t); };
        auto areaInner = [&](double x) { double t = Tf(x); double r = Rf(x); double ri = r - t; return ri * ri; };
        double volBottom = integrate(areaBottom, 0.0, B);
        double momBottom = integrate([&](double x) { return x * areaBottom(x); }, 0.0, B);
        double volShell = integrate(areaShell, B, H);
        double momShell = integrate([&](double x) { return x * areaShell(x); }, B, H);
        double glassVol = volBottom + volShell;
        double glassMom = momBottom + momShell;
        double glassMass = 2.5 * glassVol;
        double glassMoment = 2.5 * glassMom;
        double maxW = H - B;
        auto cmMinusTop = [&](double w) -> double {
            if (w <= 0) {
                double cm = glassMoment / glassMass;
                return cm - B;
            }
            double top = B + w;
            double wv = integrate(areaInner, B, top);
            double wm = integrate([&](double x) { return x * areaInner(x); }, B, top);
            double mass = glassMass + wv;
            double mom = glassMoment + wm;
            return mom / mass - top;
        };
        double w;
        double g0 = cmMinusTop(0.0);
        if (g0 <= 0) w = 0.0;
        else {
            double gH = cmMinusTop(maxW);
            if (gH >= 0) w = maxW;
            else {
                double lo = 0.0, hi = maxW;
                for (int it = 0; it < 70; it++) {
                    double mid = (lo + hi) * 0.5;
                    if (cmMinusTop(mid) > 0) lo = mid;
                    else hi = mid;
                }
                w = (lo + hi) * 0.5;
            }
        }
        double wv = (w <= 0) ? 0.0 : integrate(areaInner, B, B + w);
        double litres = wv * acos(-1.0) / 1000.0;
        firstCup = false;
        cout << "Pour " << fixed << setprecision(3) << litres << " litres / " << w << " cm of water.\n";
    }
    return 0;
}
