#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string line;
    getline(cin, line);
    for (int tc=0; tc<T; tc++){
        string msg;
        getline(cin, msg);
        if (!msg.empty() && msg.back()=='\r') msg.pop_back();
        int N;
        if (scanf("%d", &N) != 1) return 0;
        getline(cin, line);
        if (!line.empty() && line.back()=='\r') line.pop_back();
        // build bit pairs sequence
        string pairs;  // chars 0..3
        for (size_t i=0;i<msg.size();i++){
            char ch = msg[i];
            int v;
            if (ch==' ') v=0;
            else if (ch>='A'&&ch<='Z') v=ch-'A'+1;
            else if (ch>='a'&&ch<='z') v=ch-'a'+27;
            else if (ch>='0'&&ch<='9') v=ch-'0'+53;
            else v=63;
            pairs.push_back((char)(v & 3));
            pairs.push_back((char)((v>>2) & 3));
            pairs.push_back((char)((v>>4) & 3));
        }
        size_t pi=0;
        string out;
        for (int r=0;r<N;r++){
            string img;
            getline(cin, img);
            if (!img.empty() && img.back()=='\r') img.pop_back();
            out.clear();
            for (size_t k=0;k+2<img.size();k+=3){
                int val = (img[k]-'0')*100 + (img[k+1]-'0')*10 + (img[k+2]-'0');
                int bits = pi < pairs.size() ? (int)(unsigned char)pairs[pi++] : 3;
                int nv = (val & ~3) | bits;
                char buf[4]; snprintf(buf, sizeof(buf), "%03d", nv);
                out += buf;
            }
            out += '\n';
            fputs(out.c_str(), stdout);
        }
    }
    return 0;
}
