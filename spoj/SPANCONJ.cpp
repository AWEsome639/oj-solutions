#include <bits/stdc++.h>
// SPANCONJ - Spanish Conjugation
// Only regular verbs ending in -ar, -er, -ir
// Input: "<infinitive>, <person> <number>: <conjugated>"
// Output: "correct" or "incorrect, should be <correct form>"

using namespace std;

int main() {
    // Endings: [verbtype][person][number]
    // person: 0=first, 1=second, 2=third
    // number: 0=singular, 1=plural
    map<string, vector<vector<string>>> endings = {
        {"ar", {
            {"o",    "amos"},   // first
            {"as",   "Ais"},    // second
            {"a",    "an"}      // third
        }},
        {"er", {
            {"o",    "emos"},
            {"es",   "Eis"},
            {"e",    "en"}
        }},
        {"ir", {
            {"o",    "imos"},
            {"es",   "Is"},
            {"e",    "en"}
        }}
    };

    // Map person/number to index
    map<string, int> person_map = {{"first", 0}, {"second", 1}, {"third", 2}};
    map<string, int> number_map = {{"singular", 0}, {"plural", 1}};

    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        // Parse infinitive
        size_t comma = line.find(',');
        string infinitive = line.substr(0, comma);
        // Remove leading/trailing spaces
        infinitive.erase(infinitive.find_last_not_of(" \t\r\n")+1);
        infinitive.erase(0, infinitive.find_first_not_of(" \t\r\n"));

        // Parse person/number
        size_t colon = line.find(':', comma+1);
        string pn = line.substr(comma+1, colon-comma-1);
        pn.erase(pn.find_last_not_of(" \t\r\n")+1);
        pn.erase(0, pn.find_first_not_of(" \t\r\n"));

        istringstream iss(pn);
        string person, dummy, number;
        iss >> person >> dummy >> number; // e.g. "first person singular"

        // Parse conjugated
        string conj = line.substr(colon+1);
        conj.erase(conj.find_last_not_of(" \t\r\n")+1);
        conj.erase(0, conj.find_first_not_of(" \t\r\n"));

        // Get verb type
        string vtype = infinitive.substr(infinitive.size()-2);
        string stem = infinitive.substr(0, infinitive.size()-2);

        if (endings.count(vtype) == 0) {
            cout << "incorrect, should be " << endl;
            continue;
        }

        int pi = person_map[person];
        int ni = number_map[number];

        string correct = stem + endings[vtype][pi][ni];

        if (conj == correct) {
            cout << "correct" << endl;
        } else {
            cout << "incorrect, should be " << correct << endl;
        }
    }
    return 0;
}
