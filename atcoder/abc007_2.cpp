#include <cstdio>
#include <string>
int main(){
    char buf[32]; if(scanf("%31s",buf)!=1) return 0;
    std::string s(buf);
    int pos=-1;
    for(int i=(int)s.size()-1;i>=0;i--) if(s[i]>'a'){ pos=i; break; }
    if(pos>=0){ s[pos]=(char)(s[pos]-1); printf("%s\n",s.c_str()); return 0; }
    if(s.size()>1){ printf("%s\n", s.substr(0,s.size()-1).c_str()); return 0; }
    printf("-1\n");
    return 0;
}
