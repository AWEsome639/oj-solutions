#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string line;
    string out;
    while(getline(cin,line)){
        if(!line.empty() && line.back()=='\r') line.pop_back();
        if(line.find_first_not_of(" \t")==string::npos) continue;
        stringstream ss(line);
        int k; ss>>k;
        if(k==0) break;
        vector<unsigned int> masks;
        string s;
        while(ss>>s){
            unsigned int m=0;
            for(char ch: s) if(ch>='a'&&ch<='z') m |= (1u<<(ch-'a'));
            masks.push_back(m);
        }
        int p=masks.size();
        string D;
        vector<vector<int>> sets;
        if(p>=2){
            vector<int> all(p);
            iota(all.begin(), all.end(), 0);
            sets.push_back(all);
        }
        while(!sets.empty()){
            long long bestDelta=LLONG_MIN; int bestClue=-1;
            for(int c=0;c<26;c++){
                long long delta=0;
                for(const auto& L: sets){
                    int np=0;
                    for(int idx: L) if((masks[idx]>>c)&1u) np++;
                    delta -= llabs(2LL*np - (long long)L.size());
                }
                if(delta>bestDelta){ bestDelta=delta; bestClue=c; }
            }
            bool anySplit=false;
            vector<vector<int>> nsets;
            for(const auto& L: sets){
                vector<int> plus, minus;
                for(int idx: L) ((masks[idx]>>bestClue)&1u) ? plus.push_back(idx) : minus.push_back(idx);
                if(!plus.empty() && !minus.empty()) anySplit=true;
                if(plus.size()>=2) nsets.push_back(move(plus));
                if(minus.size()>=2) nsets.push_back(move(minus));
            }
            if(!anySplit) break;
            D += char('a'+bestClue);
            sets.swap(nsets);
        }
        out += to_string(k);
        out += ' ';
        out += D;
        out += '\n';
    }
    cout << out;
    return 0;
}
