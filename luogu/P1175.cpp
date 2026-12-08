#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <cmath>
using namespace std;
int prec(char c){ if(c=='+'||c=='-')return 1; if(c=='*'||c=='/')return 2; if(c=='^')return 3; return 0;}
long long ipow(long long a,long long b){long long r=1;while(b){if(b&1)r*=a;a*=a;b>>=1;}return r;}
long long floordiv(long long a,long long b){ long long q=a/b,r=a%b; if(r!=0 && ((r>0)!=(b>0))) q--; return q; }
int main(){
    char s[1005]; if(!fgets(s,sizeof(s),stdin)) return 0;
    int n=strlen(s);
    vector<string> out; vector<char> op;
    for(int i=0;i<n;){
        if(isspace((unsigned char)s[i])){i++;continue;}
        if(isdigit((unsigned char)s[i])){
            string num; while(i<n&&isdigit((unsigned char)s[i]))num+=s[i++]; out.push_back(num);
        } else if(s[i]=='('){op.push_back('(');i++;}
        else if(s[i]==')'){while(!op.empty()&&op.back()!='('){out.push_back(string(1,op.back()));op.pop_back();}if(!op.empty())op.pop_back();i++;}
        else {
            char c=s[i];
            while(!op.empty()&&op.back()!='('&&(prec(op.back())>prec(c)||(prec(op.back())==prec(c)&&c!='^'))){out.push_back(string(1,op.back()));op.pop_back();}
            op.push_back(c);i++;
        }
    }
    while(!op.empty()){out.push_back(string(1,op.back()));op.pop_back();}
    auto print=[&](){for(size_t i=0;i<out.size();i++){if(i)printf(" ");printf("%s",out[i].c_str());}puts("");};
    print();
    while(out.size()>1){
        // 找第一个运算符
        int pos=-1;
        for(size_t i=0;i<out.size();i++){if(out[i].size()==1 && strchr("+-*/^",out[i][0])){pos=i;break;}}
        if(pos<2)return 0;
        string b=out[pos-1],a=out[pos-2];char c=out[pos][0];
        long long A=stoll(a),B=stoll(b),R=0;
        if(c=='+')R=A+B; else if(c=='-')R=A-B; else if(c=='*')R=A*B;
        else if(c=='/')R=floordiv(A,B); else R=ipow(A,B);
        vector<string> nx;
        for(int i=0;i<pos-2;i++)nx.push_back(out[i]);
        nx.push_back(to_string(R));
        for(size_t i=pos+1;i<out.size();i++)nx.push_back(out[i]);
        out.swap(nx); print();
    }
    return 0;
}
