// mark：依照關鍵字檔，在主要文件中標記符合的區塊
//
// 用法：
//   mark.exe                      讀取 main.txt 與 key.txt
//   mark.exe 主要文件 關鍵字檔     讀取指定的兩個檔案
//
// 規則：
//   - 主要文件由「標題行（開頭不是 '+'）＋ 若干 '+' 行」反覆組成
//   - 標題行若以任一關鍵字開頭，該行與底下所有 '+' 行開頭都加上 '*'
//   - 關鍵字只能由大寫英文字母 A-Z 組成，不符合的行會被略過並在 cerr 顯示警告

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 讀取整個檔案到 lines：去掉 UTF-8 BOM 和行尾的 '\r'
// skipEmpty = true 時略過空白行
bool readLines(const string& filename, vector<string>& lines, bool skipEmpty) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "Cannot open file: " << filename << '\n';
        return false;
    }
    string line;
    bool firstLine = true;
    while (getline(fin, line)) {
        if (firstLine) {
            if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
            firstLine = false;
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (skipEmpty && line.empty()) continue;   // 先 trim 再判斷空行
        lines.push_back(line);
    }
    return true;
}

// 關鍵字只能由大寫英文字母組成，而且不能是空字串
bool isValidKey(const string& key) {
    if (key.empty()) return false;
    for (char c : key) {
        if (c < 'A' || c > 'Z') return false;
    }
    return true;
}

// 標題行：開頭不是 '+' 的行（空行也算，但它匹配不到任何關鍵字）
bool isHeader(const string& line) {
    return line.empty() || line[0] != '+';
}

// line 是否以 keys 中任何一個關鍵字開頭
bool matchesAnyKey(const string& line, const vector<string>& keys) {
    for (const string& key : keys) {
        if (line.rfind(key, 0) == 0) return true;   // 從位置 0 找到 key
    }
    return false;
}

int main(int argc, char* argv[]) {
    // 預設檔名；執行時有給參數就換成參數
    string mainFile = "main.txt";
    string keyFile = "key.txt";
    if (argc >= 2) mainFile = argv[1];
    if (argc >= 3) keyFile = argv[2];

    vector<string> mainlist;
    vector<string> rawKeys;
    if (!readLines(mainFile, mainlist, false)) return 1;   // 主要文件保留空行
    if (!readLines(keyFile, rawKeys, true)) return 1;      // 關鍵字檔略過空行

    // 只留合法關鍵字
    vector<string> keylist;
    for (const string& key : rawKeys) {
        if (isValidKey(key)) {
            keylist.push_back(key);
        } else {
            cerr << "Warning: invalid key skipped: [" << key << "]\n";
        }
    }

    cerr << "main: " << mainlist.size() << " lines, key: " << keylist.size() << " valid keys\n";

    bool marking = false;   // 目前的區塊要不要標 '*'
    for (const string& s : mainlist) {
        if (isHeader(s)) {
            marking = matchesAnyKey(s, keylist);   
        }
        if (marking) cout << '*';                  
        cout << s << '\n';
    }
    return 0;
}