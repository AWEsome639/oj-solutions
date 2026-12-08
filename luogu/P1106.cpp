#include <cstdio>
#include <string>
using namespace std;
int main(){
    char buf[300];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int k; if(scanf("%d",&k)!=1)return 0;
    // 单调栈贪心：删除比后面大的数字
    string st;
    for(char c:s){
        while(k>0 && !st.empty() && st.back()>c){ st.pop_back(); k--; }
        st.push_back(c);
    }
    // 若还有剩余删除次数，从末尾删
    while(k>0 && !st.empty()){ st.pop_back(); k--; }
    // 去前导 0
    size_t pos=0;
    while(pos+1<st.size() && st[pos]=='0') pos++;
    string res=st.substr(pos);
    if(res.empty()) res="0";
    printf("%s\n", res.c_str());
    return 0;
}
