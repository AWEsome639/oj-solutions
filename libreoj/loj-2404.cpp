#include <bits/stdc++.h>
using namespace std;

int monthDays[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

long long parseDate(const string &s) {
    // 2017MMDD
    int mm = (s[4]-'0')*10 + (s[5]-'0');
    int dd = (s[6]-'0')*10 + (s[7]-'0');
    long long day = 0;
    for (int i = 1; i < mm; i++) day += monthDays[i];
    day += dd;
    return day * 86400LL;
}

long long parseClock(const string &s) {
    int h = (s[0]-'0')*10 + (s[1]-'0');
    int m = (s[3]-'0')*10 + (s[4]-'0');
    int sec = (s[6]-'0')*10 + (s[7]-'0');
    return h*3600LL + m*60 + sec;
}

int parsePause(const string &s) {
    int a, b;
    sscanf(s.c_str(), "%d'%d\"", &a, &b);
    return a*60 + b;
}

int longRunScore(char g, long long sec) {
    if (g == 'M') {
        int th[10] = {750,780,810,840,870,910,950,990,1030,1080};
        int sc[10] = {20,18,16,14,12,10,8,6,4,2};
        for (int i = 0; i < 10; i++) if (sec <= th[i]) return sc[i];
        return 0;
    } else {
        int th[10] = {400,417,434,451,470,485,500,515,530,540};
        int sc[10] = {20,18,16,14,12,10,8,6,4,2};
        for (int i = 0; i < 10; i++) if (sec <= th[i]) return sc[i];
        return 0;
    }
}

int sunshineScore(int c) {
    if (c >= 21) return 10;
    if (c >= 19) return 9;
    if (c >= 17) return 8;
    if (c >= 14) return 7;
    if (c >= 11) return 6;
    if (c >= 7) return 4;
    if (c >= 3) return 2;
    return 0;
}

int attendScore(int c) {
    if (c >= 18) return 5;
    if (c >= 15) return 4;
    if (c >= 12) return 3;
    if (c >= 9) return 2;
    if (c >= 6) return 1;
    return 0;
}

string grade(int total) {
    if (total >= 95) return "A";
    if (total >= 90) return "A-";
    if (total >= 85) return "B+";
    if (total >= 80) return "B";
    if (total >= 77) return "B-";
    if (total >= 73) return "C+";
    if (total >= 70) return "C";
    if (total >= 67) return "C-";
    if (total >= 63) return "D+";
    if (total >= 60) return "D";
    return "F";
}

struct Student {
    string pid;
    char gender;
    int specialty;
    int longScore;
    char fitness;
    int finalTest;
    int camp;
    int valid;
    long long lastEnd;
    bool hasLast;
};

int main() {
    int n;
    scanf("%d", &n);
    map<string, Student> stu;
    vector<string> order;
    for (int i = 0; i < n; i++) {
        string pid, tstr, fit;
        char gender;
        int s, f, c;
        cin >> pid >> gender >> s >> tstr >> fit >> f >> c;
        Student st;
        st.pid = pid;
        st.gender = gender;
        st.specialty = s;
        st.longScore = longRunScore(gender, parsePause(tstr));
        st.fitness = fit[0];
        st.finalTest = f;
        st.camp = c;
        st.valid = 0;
        st.hasLast = false;
        stu[pid] = st;
        order.push_back(pid);
    }
    int m;
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        string date, pid, st, et, pause, dists;
        int steps;
        cin >> date >> pid >> st >> et >> dists >> pause >> steps;
        if (stu.find(pid) == stu.end()) continue;
        Student &stt = stu[pid];
        long long startAbs = parseDate(date) + parseClock(st);
        long long endAbs = parseDate(date) + parseClock(et);
        double distKm = stod(dists);
        long long distMeter = (long long)llround(distKm * 1000.0);
        int pauseSec = parsePause(pause);
        long long elapsed = endAbs - startAbs;
        bool ok = true;
        long long need = (stt.gender == 'M' ? 3000 : 1500);
        if (distMeter < need) ok = false;
        if (elapsed <= 0) ok = false;
        else {
            double speed = (double)distMeter / (double)elapsed;
            if (speed < 2.0 - 1e-9 || speed > 5.0 + 1e-9) ok = false;
        }
        if (pauseSec > 270) ok = false;
        if (steps <= 0) ok = false;
        else {
            double stride = (double)distMeter / (double)steps;
            if (stride > 1.5 + 1e-9) ok = false;
        }
        if (stt.hasLast && startAbs < stt.lastEnd + 6LL*3600) ok = false;
        if (ok) {
            stt.valid++;
            stt.lastEnd = endAbs;
            stt.hasLast = true;
        }
    }
    for (int i = 0; i < n; i++) {
        Student &stt = stu[order[i]];
        int fitnessScore = (stt.fitness == 'P' ? 10 : 0);
        int total = stt.specialty + stt.longScore + sunshineScore(stt.valid)
                  + fitnessScore + attendScore(stt.camp + stt.valid) + stt.finalTest;
        cout << stt.pid << " " << total << " " << grade(total) << "\n";
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n)
