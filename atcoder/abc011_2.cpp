#include <cstdio>
#include <string>
#include <cctype>
int main(){
    char buf[64]; if(scanf("%63s",buf)!=1) return 0;
    std::string s(buf);
    for(size_t i=0;i<s.size();i++) s[i] = i==0? toupper(s[i]) : tolower(s[i]);
    printf("%s\n",s.c_str());
    return 0;
}
