#include <iostream>
#include <string>
#include <vector>
#include <cctype>     // isalpha, isdigit, isalnum, ispunct
using namespace std;

bool isKeyword(const string& word) {
    string keywords[] = {"int", "float", "if", "else", "return", "while", "for", "char", "double", "void"};
    for (string k : keywords) {
        if (word == k) return true;
    }
    return false;
}

int main() {
    string code;
    string line;

    cout << "Enter your code (end with empty line):" << endl;
    while (getline(cin, line)) {
        if (line.empty()) break;
        code += line + "\n";
    }

    vector<pair<string, string>> tokens;
    string word = "";

    for (size_t i = 0; i < code.length(); i++) {
        char c = code[i];

        // --- الكلمات أو المتغيرات ---
        if (isalpha(c)) {
            word = "";
            while (isalnum(code[i]) || code[i] == '_') {
                word += code[i];
                i++;
            }
            i--;
            if (isKeyword(word))
                tokens.push_back({"KEYWORD", word});
            else
                tokens.push_back({"IDENTIFIER", word});
        }

        // --- الأرقام ---
        else if (isdigit(c)) {
            word = "";
            while (isdigit(code[i]) || code[i] == '.') {
                word += code[i];
                i++;
            }
            i--;
            tokens.push_back({"NUMBER", word});
        }

        // --- الرموز الخاصة ---
        else if (ispunct(c)) {
            string temp(1, c);
            tokens.push_back({"SPECIAL CHARACTER", temp});
        }
    }

    // --- طباعة النتائج ---
    for (auto t : tokens) {
        cout << "<" << t.first << ", " << t.second << ">" << endl;
    }

    return 0;
}
