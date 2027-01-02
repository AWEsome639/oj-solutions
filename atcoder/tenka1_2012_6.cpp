#include <cstdio>
#include <string>
#include <vector>
#include <cctype>
using namespace std;
static bool wordOK(const string&w){
    if(w.empty()) return false;
    if(!islower((unsigned char)w[0])) return false;
    for(size_t i=1;i<w.size();i++){ char c=w[i]; if(!(islower((unsigned char)c)||isdigit((unsigned char)c))) return false; }
    return true;
}
int main(){
    char buf[128];
    if(scanf("%s",buf)!=1) return 0;
    string s=buf;
    string lead, trail;
    size_t b=0,e=s.size();
    while(b<e && s[b]=='_') b++;
    while(e>b && s[e-1]=='_') e--;
    lead=s.substr(0,b); trail=s.substr(e);
    string r=s.substr(b,e-b);
    string out;
    if(r.empty()){ printf("%s\n",s.c_str()); return 0; }
    bool hasU=false; for(char c: r) if(isupper((unsigned char)c)) hasU=true;
    bool hasU2=false; for(char c: r) if(c=='_') hasU2=true;
    if(hasU2){
        vector<string> w; size_t p=0;
        while(true){ size_t q=r.find('_',p); if(q==string::npos){ w.push_back(r.substr(p)); break; } w.push_back(r.substr(p,q-p)); p=q+1; }
        bool ok=true; for(auto&x: w) if(!wordOK(x)) ok=false;
        if(!ok){ printf("%s\n",s.c_str()); return 0; }
        for(size_t i=0;i<w.size();i++){ if(i){ string t=w[i]; t[0]=toupper((unsigned char)t[0]); out+=t; } else out+=w[i]; }
        printf("%s%s%s\n",lead.c_str(),out.c_str(),trail.c_str());
        return 0;
    }
    if(!hasU){ printf("%s\n",s.c_str()); return 0; }
    if(!islower((unsigned char)r[0])){ printf("%s\n",s.c_str()); return 0; }
    {
        string cur; vector<string> w;
        for(size_t i=0;i<r.size();i++){
            char c=r[i];
            if(isupper((unsigned char)c)){ w.push_back(cur); cur=""; cur+=(char)tolower((unsigned char)c); }
            else cur+=c;
        }
        w.push_back(cur);
        bool ok=true; for(auto&x: w) if(!wordOK(x)) ok=false;
        if(!ok){ printf("%s\n",s.c_str()); return 0; }
        for(size_t i=0;i<w.size();i++){ if(i) out+='_'; out+=w[i]; }
    }
    printf("%s%s%s\n",lead.c_str(),out.c_str(),trail.c_str());
    return 0;
}
