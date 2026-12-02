// ЛР 12.1, варіант 3.
// Записати символи до бінарного файлу й скопіювати в інший тільки ті,
// яких немає у слові «геометрія». Вивести результат на екран.
#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Читає один символ UTF-8 (1-4 байти), зберігаючи його як компонент.
bool readSymbol(istream& in, string& symbol) {
    char ch;
    if (!in.get(ch)) return false;
    symbol = ch;
    unsigned char first = static_cast<unsigned char>(ch);
    int length = (first < 128) ? 1 : (first < 224 ? 2 : (first < 240 ? 3 : 4));
    for (int i = 1; i < length; ++i) {
        if (!in.get(ch)) return false;
        symbol += ch;
    }
    return true;
}

bool writeSource(const string& name, const string& text) {
    ofstream out(name, ios::binary);
    if (!out) return false;
    out.write(text.data(), text.size());
    return bool(out);
}

int copyFiltered(const string& source, const string& target) {
    if (source == target) return -1;
    ifstream in(source, ios::binary);
    ofstream out(target, ios::binary);
    if (!in || !out) return -1;
    const string word = "геометрія";
    string symbol;
    int copied = 0;
    while (readSymbol(in, symbol)) {
        if (word.find(symbol) == string::npos) {
            out.write(symbol.data(), symbol.size());
            ++copied;
        }
    }
    return out ? copied : -1;
}

void printBinary(const string& name) {
    ifstream in(name, ios::binary);
    if (in) cout << in.rdbuf() << '\n';
    else cout << "Cannot open file.\n";
}

#ifndef UNIT_TEST
int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8); SetConsoleOutputCP(CP_UTF8);
#endif
    string source, target, text;
    cout << "Source binary file (e.g. source.bin): "; getline(cin, source);
    cout << "Target binary file (e.g. result.bin): "; getline(cin, target);
    cout << "Enter characters to save: "; getline(cin, text);
    if (!writeSource(source, text)) { cout << "Cannot write source.\n"; return 1; }
    int count = copyFiltered(source, target);
    if (count < 0) { cout << "File error.\n"; return 1; }
    cout << "Result characters: " << count << "\nResult: ";
    printBinary(target);
    return 0;
}
#endif
