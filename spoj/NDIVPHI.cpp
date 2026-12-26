#include <bits/stdc++.h>
using namespace std;
static string mulSmall(string s, int p){
    int carry=0;
    for(int i=(int)s.size()-1;i>=0;i--){
        int v=(s[i]-'0')*p+carry;
        s[i]=char('0'+v%10);
        carry=v/10;
    }
    while(carry){ s.insert(s.begin(), char('0'+carry%10)); carry/=10; }
    return s;
}
static bool leq(const string& a, const string& b){
    string x=a, y=b;
    size_t px=x.find_first_not_of('0'); if(px==string::npos) x="0"; else if(px>0) x=x.substr(px);
    size_t py=y.find_first_not_of('0'); if(py==string::npos) y="0"; else if(py>0) y=y.substr(py);
    if(x.size()!=y.size()) return x.size()<y.size();
    return x<=y;
}
static vector<int> genPrimes(int lim){
    vector<int> primes; vector<bool> comp(lim+1,false);
    for(int i=2;i<=lim;i++){
        if(!comp[i]){
            primes.push_back(i);
            if(1LL*i*i<=lim) for(int j=i*i;j<=lim;j+=i) comp[j]=true;
        }
    }
    return primes;
}
int main(){
    vector<string> qs; string s;
    while(cin>>s){
        size_t p=s.find_first_not_of('0');
        if(p==string::npos) s="0"; else if(p>0) s=s.substr(p);
        qs.push_back(s);
    }
    if(qs.empty()) return 0;
    // find max length
    size_t maxlen=0;
    for(auto &q: qs) maxlen=max(maxlen, q.size());
    vector<string> prim; prim.push_back("1");
    vector<int> primes=genPrimes(500);
    string cur="1";
    for(int p: primes){
        cur=mulSmall(cur,p);
        prim.push_back(cur);
        if(cur.size()>maxlen+1) break;
    }
    for(auto &q: qs){
        string ans="1";
        for(auto &pr: prim){
            if(pr=="1"){ ans="1"; continue; }
            if(leq(pr,q)) ans=pr; else break;
        }
        printf("%s\n", ans.c_str());
    }
    return 0;
}
