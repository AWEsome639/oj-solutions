#include <bits/stdc++.h>
using namespace std;

struct Side {
    // terms: sum of products of numbers; each number is vector of letter ids MSB..LSB
    vector<vector<vector<int>>> terms;
};
struct Eq {
    Side side[2];
};

int T, n;
vector<string> eqs;
int presentMask;
int role[13];      // 0 digit, 1 '+', 2 '*', 3 '='
int digitVal[13];  // -1 if not assigned (only for digits)
bool forbiddenZero[13];
bool usedDigit[10];
vector<int> digitLetters;
int possMask[13];
bool stopAll;

bool parseSide(const string &s, int l, int r, Side &out, bool collectZero) {
    vector<vector<int>> nums;
    vector<int> ops; // 0 '+' 1 '*'
    vector<int> cur;
    for (int i=l;i<r;i++) {
        int ch=s[i]-'a';
        int ro=role[ch];
        if (ro==0) {
            cur.push_back(ch);
        } else if (ro==1 || ro==2) {
            if (cur.empty()) return false;
            nums.push_back(cur); cur.clear();
            ops.push_back(ro==1?0:1);
        } else return false;
    }
    if (cur.empty()) return false;
    nums.push_back(cur);
    if (nums.size() != ops.size()+1) return false;
    if (collectZero) {
        for (auto &num : nums) if (num.size()>1) forbiddenZero[num[0]]=true;
    }
    out.terms.clear();
    out.terms.push_back({});
    out.terms.back().push_back(nums[0]);
    for (size_t i=0;i<ops.size();i++) {
        if (ops[i]==1) out.terms.back().push_back(nums[i+1]);
        else { out.terms.push_back({}); out.terms.back().push_back(nums[i+1]); }
    }
    return true;
}

long long evalSide(const Side &s, int unsetVal) {
    long long sum=0;
    for (auto &term : s.terms) {
        long long prod=1;
        for (auto &num : term) {
            long long x=0;
            for (int ch : num) {
                int d = digitVal[ch];
                if (d<0) d=unsetVal;
                x = x*10 + d;
            }
            prod *= x;
        }
        sum += prod;
    }
    return sum;
}

bool boundsOK() {
    int minRem=10, maxRem=-1;
    for (int d=0; d<10; d++) if (!usedDigit[d]) { if(d<minRem)minRem=d; if(d>maxRem)maxRem=d; }
    if (minRem==10) { minRem=0; maxRem=0; }
    // fetch parsed eqs
    extern vector<Eq> geqs;
    for (auto &eq : geqs) {
        long long llo = evalSide(eq.side[0], minRem);
        long long rlo = evalSide(eq.side[1], minRem);
        long long lhi = evalSide(eq.side[0], maxRem);
        long long rhi = evalSide(eq.side[1], maxRem);
        if (lhi < rlo || rhi < llo) return false;
    }
    return true;
}

vector<Eq> geqs;

bool checkExact() {
    for (auto &eq : geqs) {
        if (evalSide(eq.side[0], 0) != evalSide(eq.side[1], 0)) return false;
    }
    return true;
}

void recordSolution() {
    int usedSymMask = 0;
    for (int i=0;i<13;i++) if (presentMask>>i & 1) {
        int sym;
        if (role[i]==0) sym = digitVal[i];
        else if (role[i]==1) sym = 10;
        else if (role[i]==2) sym = 11;
        else sym = 12;
        possMask[i] |= (1<<sym);
        usedSymMask |= (1<<sym);
    }
    int unusedMask = ((1<<13)-1) ^ usedSymMask;
    for (int i=0;i<13;i++) if (!(presentMask>>i & 1)) possMask[i] |= unusedMask;
    stopAll = true;
    for (int i=0;i<13;i++) {
        if (__builtin_popcount((unsigned)possMask[i]) < 2) { stopAll=false; break; }
    }
}

bool dfsDigits(int idx) {
    if (idx==(int)digitLetters.size()) {
        if (checkExact()) recordSolution();
        return stopAll;
    }
    int ch = digitLetters[idx];
    for (int d=0; d<10; d++) {
        if (usedDigit[d]) continue;
        if (d==0 && forbiddenZero[ch]) continue;
        usedDigit[d]=true; digitVal[ch]=d;
        if (boundsOK()) {
            if (dfsDigits(idx+1)) return true;
        }
        usedDigit[d]=false; digitVal[ch]=-1;
    }
    return false;
}

bool tryRoles(int e) {
    // role already set for e=3; ops assigned; remaining present letters are digits
    memset(forbiddenZero,0,sizeof(forbiddenZero));
    geqs.assign(n, Eq());
    for (int i=0;i<n;i++) {
        const string &s=eqs[i];
        int eqPos=-1, cnt=0;
        for (int j=0;j<(int)s.size();j++) if (role[s[j]-'a']==3){eqPos=j;cnt++;}
        if (cnt!=1) return false;
        if (eqPos==0 || eqPos==(int)s.size()-1) return false;
        if (!parseSide(s,0,eqPos,geqs[i].side[0],true)) return false;
        if (!parseSide(s,eqPos+1,(int)s.size(),geqs[i].side[1],true)) return false;
    }
    digitLetters.clear();
    for (int i=0;i<13;i++) if ((presentMask>>i & 1) && role[i]==0) digitLetters.push_back(i);
    if (digitLetters.size()>10) return false;
    // heuristic order: most constrained first: forbidden zero, frequency in equations, leading positions; start with simple score
    int freq[13]={};
    for (auto &s : eqs) for (char c : s) freq[c-'a']++;
    sort(digitLetters.begin(), digitLetters.end(), [&](int a,int b){
        int sa = freq[a]*2 + (forbiddenZero[a]?10:0);
        int sb = freq[b]*2 + (forbiddenZero[b]?10:0);
        if (sa!=sb) return sa>sb;
        return a<b;
    });
    memset(digitVal,-1,sizeof(digitVal));
    memset(usedDigit,0,sizeof(usedDigit));
    dfsDigits(0);
    return true;
}

string solveCase(const vector<string>& E) {
    eqs=E; n=(int)E.size();
    presentMask=0;
    for (auto &s:E) for(char c:s) presentMask |= 1<<(c-'a');
    vector<int> cand;
    for (int l=0;l<13;l++) if (presentMask>>l & 1) {
        bool ok=true;
        for (auto &s:E) {
            int cnt=0; for(char c:s) if(c-'a'==l) cnt++;
            if (cnt!=1){ok=false;break;}
        }
        if (ok) cand.push_back(l);
    }
    memset(possMask,0,sizeof(possMask));
    stopAll=false;
    bool anySolution=false;
    // We need track whether at least one solution found even if stopAll; recordSolution sets poss.
    // try each candidate
    for (int e : cand) {
        if (stopAll) break;
        vector<int> others;
        for (int l=0;l<13;l++) if ((presentMask>>l & 1) && l!=e) others.push_back(l);
        // enumerate operator assignments: 0,1,2 operators from others
        memset(role,0,sizeof(role));
        role[e]=3;
        int k=others.size();
        // 0 ops
        if (k<=10) {
            for(int l:others) role[l]=0;
            tryRoles(e);
        }
        // 1 op
        if (k-1<=10) {
            for (int i=0;i<k && !stopAll;i++) {
                for (int sym=1;sym<=2 && !stopAll;sym++) {
                    role[others[i]]=sym;
                    for(int j=0;j<k;j++) if(j!=i) role[others[j]]=0;
                    tryRoles(e);
                }
                role[others[i]]=0;
            }
        }
        // 2 ops
        if (k>=2 && k-2<=10) {
            for (int i=0;i<k && !stopAll;i++) for (int j=0;j<k && !stopAll;j++) if(i!=j) {
                role[others[i]]=1; role[others[j]]=2;
                for(int z=0;z<k;z++) if(z!=i && z!=j) role[others[z]]=0;
                tryRoles(e);
                role[others[i]]=0; role[others[j]]=0;
            }
        }
        // check any found for this candidate? possMask nonzero indicates some solution
        if (possMask[presentMask? __builtin_ctz((unsigned)presentMask):0] !=0) anySolution=true;
    }
    // determine anySolution: maybe check all poss masks; if all zero -> none
    bool found=false;
    for (int i=0;i<13;i++) if (possMask[i]) { found=true; break; }
    if (!found) return "noway";
    string out;
    const char *syms="0123456789+*=";
    for (int i=0;i<13;i++) if (__builtin_popcount((unsigned)possMask[i])==1) {
        int sym=__builtin_ctz((unsigned)possMask[i]);
        out += char('a'+i); out += syms[sym]; out += '\n';
    }
    if (!out.empty()) out.pop_back();
    return out;
}

int main(int argc, char**argv){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    // optional stress mode
    if (argc>1 && string(argv[1])=="stress") {
        // not used yet
    }
    if (!(cin>>T)) return 0;
    vector<string> lines;
    while (T--) {
        cin>>n;
        vector<string> E(n);
        for (int i=0;i<n;i++) cin>>E[i];
        string res = solveCase(E);
        if (res.empty()) continue; // solvable with no fixed relation: output nothing
        size_t start=0;
        while (start<=res.size()) {
            size_t pos=res.find('\n',start);
            if (pos==string::npos) { lines.push_back(res.substr(start)); break; }
            lines.push_back(res.substr(start,pos-start));
            start=pos+1;
        }
    }
    for (auto &ln : lines) cout<<ln<<"\n";
}
