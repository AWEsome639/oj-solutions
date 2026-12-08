#include <cstdio>
#include <string>
#include <vector>
using namespace std;
int main(){
    char buf[256];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int n=s.size();
    vector<char> matched(n,0);
    vector<int> stk;   // 未匹配左括号的下标
    for(int i=0;i<n;i++){
        char c=s[i];
        if(c=='(' || c=='['){ stk.push_back(i); }
        else {
            // 右括号：找最近未匹配的左括号
            if(!stk.empty()){
                int j=stk.back();
                char l=s[j];
                if((l=='('&&c==')')||(l=='['&&c==']')){
                    matched[j]=matched[i]=1;
                    stk.pop_back();
                }
                // 不对应：配对失败，不弹栈
            }
        }
    }
    string out;
    for(int i=0;i<n;i++){
        if(matched[i]){ out+=s[i]; continue; }
        char c=s[i];
        if(c=='('){ out+="()"; }
        else if(c=='['){ out+="[]"; }
        else if(c==')'){ out+="()"; }
        else { out+="[]"; }
    }
    printf("%s\n", out.c_str());
    return 0;
}
