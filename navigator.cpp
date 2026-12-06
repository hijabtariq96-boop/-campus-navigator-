// Smart Campus Navigator - C++ part
// Ye program campus_data.json ko parh kar department / office / jagah search karta hai.
// JSON file mein har record ek line mein likha hai, isliye hum file ko line by line parhte hain.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// Chhote huroof mein badalna (taake "physics" aur "Physics" dono mil jayein)
string toLower(string s) {
    for (int i = 0; i < s.size(); i++)
        s[i] = tolower(s[i]);
    return s;
}

// Ek line se kisi key ki value nikalna. Misal: key = "name"
string getValue(string line, string key) {
    string pattern = "\"" + key + "\": ";
    int pos = line.find(pattern);
    if (pos == string::npos) return "";          // ye key is record mein nahi hai
    pos = pos + pattern.size();
    if (line[pos] == '"') {                       // value text hai
        int end = line.find('"', pos + 1);
        return line.substr(pos + 1, end - pos - 1);
    }
    int end = line.find_first_of(",}", pos);      // value number ya null hai
    return line.substr(pos, end - pos);
}

// Ek record screen par dikhana (sirf wo cheezein jo maujood hon)
void printRecord(string line) {
    string keys[]   = {"name", "type", "building", "rooms", "offices", "room", "floor",
                       "ground", "first", "notes", "officeList"};
    string titles[] = {"Name", "Type", "Building", "Total Rooms", "Total Offices", "Room", "Floor",
                       "Ground Floor", "First Floor", "Notes", "Offices"};
    cout << "-----------------------------------" << endl;
    for (int i = 0; i < 11; i++) {
        string value = getValue(line, keys[i]);
        if (value != "")
            cout << titles[i] << ": " << value << endl;
    }
}

int main() {
    // 1) File kholna aur saare records vector mein rakhna
    ifstream file("campus_data.json");
    if (!file) {
        cout << "campus_data.json nahi mili. Isay isi folder mein rakhein." << endl;
        return 1;
    }
    vector<string> records;
    string line;
    while (getline(file, line)) {
        if (line.find("\"name\"") != string::npos)   // sirf record wali lines
            records.push_back(line);
    }
    file.close();

    // 2) Menu
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Smart Campus Navigator ===" << endl;
        cout << "1. Search" << endl;
        cout << "2. Sab ke naam dekhein" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string word;
            cout << "Kya search karna hai? ";
            getline(cin, word);
            word = toLower(word);
            int found = 0;
            for (int i = 0; i < records.size(); i++) {
                if (toLower(records[i]).find(word) != string::npos) {
                    printRecord(records[i]);
                    found++;
                }
            }
            if (found == 0) cout << "Kuch nahi mila." << endl;
        }
        else if (choice == 2) {
            for (int i = 0; i < records.size(); i++)
                cout << i + 1 << ". " << getValue(records[i], "name") << endl;
        }
    }
    cout << "Khuda hafiz!" << endl;
    return 0;
}
