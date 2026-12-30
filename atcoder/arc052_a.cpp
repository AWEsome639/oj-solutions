#include <cstdio>
#include <string>
int main(){
    char buf[64]; if(scanf("%63s",buf)!=1) return 0;
    std::string s(buf);
    int i=0, n=(int)s.size();
    while(i<n && !(s[i]>='0'&&s[i]<='9')) i++;
    int v=0;
    while(i<n && s[i]>='0'&&s[i]<='9'){ v=v*10+(s[i]-'0'); i++; }
    printf("%d\n",v);
    return 0;
}
