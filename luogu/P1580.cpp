// P1580 yyy loves Easter_Egg I
// 规则：第一行里的 @目标 记为 T（队形核心）。之后每行必须"恰好含一个 @，且 @ 的人 == T"才算维持队形；
// 否则该行破坏队形，破坏者为其发送者。破坏发生时：若 T 在此行之前发过言、或破坏者就是 T ⇒ 炸成功。
// 若始终没被破坏：输出 Unsuccessful + T + 行数(N) + Good Queue Shape。
// 名字格式固定为 "yyy loves ***"（三个词），故 @ 后面取三个词即为 @ 对象。
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
using namespace std;
static string trim(const string&s){
    size_t a=0,b=s.size();
    while(a<b && (s[a]==' '||s[a]=='\t'||s[a]=='\r')) a++;
    while(b>a && (s[b-1]==' '||s[b-1]=='\t'||s[b-1]=='\r')) b--;
    return s.substr(a,b-a);
}
// 从 content 里取 "yyy loves ***"（@ 之后三个词）
static string targetOf(const string&content){
    size_t p=content.find('@');
    if(p==string::npos) return "";
    size_t i=p+1;
    string words[3]; int w=0;
    while(w<3 && i<content.size()){
        while(i<content.size() && content[i]==' ') i++;
        size_t st=i;
        while(i<content.size() && content[i]!=' ') i++;
        if(i>st) words[w++]=content.substr(st,i-st);
    }
    if(w<3) return "";
    return words[0]+" "+words[1]+" "+words[2];
}
int main(){
    vector<string> lines;
    string line;
    while(getline(cin,line)){
        if(trim(line).empty()) break;
        lines.push_back(line);
    }
    int n=(int)lines.size();
    if(n==0) return 0;
    string s0l=lines[0];
    size_t c0=s0l.find(':');
    string content0=(c0==string::npos)? s0l : s0l.substr(c0+1);
    string T=targetOf(content0);
    bool tSpoke=false;
    for(int i=1;i<n;i++){
        string l=lines[i];
        size_t cp=l.find(':');
        string sender=trim(cp==string::npos? l : l.substr(0,cp));
        string content=(cp==string::npos)? "" : l.substr(cp+1);
        int ats=0;
        for(char ch:content) if(ch=='@') ats++;
        bool okShape = (ats==1) && (targetOf(content)==T);
        if(!okShape){
            // 破坏队形
            if(tSpoke || sender==T){
                printf("Successful @%s attempt\n", T.c_str());
            } else {
                printf("Unsuccessful @%s attempt\n", T.c_str());
                printf("%d\n", i+1);
                printf("%s\n", sender.c_str());
            }
            return 0;
        }
        if(sender==T) tSpoke=true;
    }
    printf("Unsuccessful @%s attempt\n", T.c_str());
    printf("%d\n", n);
    printf("Good Queue Shape\n");
    return 0;
}
