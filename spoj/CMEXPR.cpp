#include <bits/stdc++.h>
using namespace std;
struct Node { char kind; int l, r; };
static string s;
static int pos;
static vector<Node> nodes;
static int newLeaf(char c){ nodes.push_back({c,-1,-1}); return (int)nodes.size()-1; }
static int newOp(char op,int l,int r){ nodes.push_back({op,l,r}); return (int)nodes.size()-1; }
static int parseExpr();
static int parseTerm();
static int parseFactor(){
    if(s[pos]=='('){ pos++; int n=parseExpr(); pos++; return n; }
    return newLeaf(s[pos++]);
}
static int parseTerm(){
    int n=parseFactor();
    while(pos<(int)s.size() && (s[pos]=='*'||s[pos]=='/')){
        char op=s[pos++]; int r=parseFactor(); n=newOp(op,n,r);
    }
    return n;
}
static int parseExpr(){
    int n=parseTerm();
    while(pos<(int)s.size() && (s[pos]=='+'||s[pos]=='-')){
        char op=s[pos++]; int r=parseTerm(); n=newOp(op,n,r);
    }
    return n;
}
static bool isOp(int u){
    char k=nodes[u].kind;
    return k=='+'||k=='-'||k=='*'||k=='/';
}
static int prec(char k){
    if(k=='+'||k=='-') return 1;
    if(k=='*'||k=='/') return 2;
    return 3;
}
static bool rightOk(char p, char c){
    if(p=='+' && (c=='+'||c=='-')) return true;
    if(p=='*' && (c=='*'||c=='/')) return true;
    return false;
}
static bool needLeft(char p, int l){
    return isOp(l) && prec(nodes[l].kind) < prec(p);
}
static bool needRight(char p, int r){
    if(!isOp(r)) return false;
    int pr=prec(nodes[r].kind), pp=prec(p);
    if(pr < pp) return true;
    if(pr == pp && !rightOk(p, nodes[r].kind)) return true;
    return false;
}
static void emit(int u, ostringstream &os){
    if(!isOp(u)){ os << nodes[u].kind; return; }
    char p=nodes[u].kind;
    int l=nodes[u].l, r=nodes[u].r;
    if(needLeft(p,l)){ os << '('; emit(l,os); os << ')'; } else emit(l,os);
    os << p;
    if(needRight(p,r)){ os << '('; emit(r,os); os << ')'; } else emit(r,os);
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    string line; getline(cin,line);
    ostringstream out;
    while(T--){
        if(!getline(cin,line)) line="";
        if(!line.empty() && line.back()=='\r') line.pop_back();
        s=line; pos=0; nodes.clear();
        int root=parseExpr();
        ostringstream os;
        emit(root,os);
        out << os.str() << '\n';
    }
    cout << out.str();
    return 0;
}
