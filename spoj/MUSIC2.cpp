#include <bits/stdc++.h>
// MUSIC2 - Preludes alternate key names
// Read lines until EOF; each line: "<note> <tonality>"
// For each line, output alternate note name if exists, else "UNIQUE"

using namespace std;

int main() {
    // Map each note to its alternate (enharmonic) name
    map<string, string> alt = {
        {"A#", "Bb"}, {"Bb", "A#"},
        {"C#", "Db"}, {"Db", "C#"},
        {"D#", "Eb"}, {"Eb", "D#"},
        {"F#", "Gb"}, {"Gb", "F#"},
        {"G#", "Ab"}, {"Ab", "G#"}
    };

    string note, tonality;
    int case_num = 1;
    while (cin >> note >> tonality) {
        cout << "Case " << case_num << ": ";
        if (alt.count(note)) {
            cout << alt[note] << " " << tonality << endl;
        } else {
            cout << "UNIQUE" << endl;
        }
        ++case_num;
    }
    return 0;
}
