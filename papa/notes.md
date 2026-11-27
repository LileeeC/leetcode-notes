# 關鍵字標記程式 開發筆記

- **類型**: 自己設計的練習題（檔案讀取 ＋ 字串比對）
- **語言**: C++17
- **開發日期**: 2026-11-27
- **相關檔案**: `main.cpp`（程式碼）、`README.md`（給使用者的說明文件）
- **相關筆記**: `summary/string-summary.md`（`size_t`、`find` / `rfind` 等字串基礎）

---

## 1. 需求與規格

### 1.1 需求
有兩個文字檔：
- **主要文件**: 由「一行開頭不是 `+` 的標題行 ＋ 若干行開頭是 `+` 的行」反覆組成
- **關鍵字檔**: 每行一個關鍵字

如果某個標題行以任一關鍵字**開頭**，就在該標題行，以及它底下所有 `+` 行的開頭加上 `*`。

### 1.2 規格決定
開發過程中逐一確認、補上的規則：

| 項目 | 決定 |
|---|---|
| 匹配方式 | 前綴匹配：標題行必須「以關鍵字開頭」，關鍵字出現在行的中間不算 |
| 關鍵字內容 | 只能由大寫英文字母 `A`–`Z` 組成；不符合的行略過，並在 `cerr` 顯示警告 |
| 比對對象 | 只比對標題行，`+` 行不拿去比對，直接跟隨所屬標題行的結果 |
| 同一行符合多個關鍵字 | 只加一個 `*` |
| 標題行底下沒有 `+` 行 | 照樣標記標題行本身（例如 `ABCDABCD`） |
| 主要文件開頭就是 `+` 行 | 前面沒有標題行，不標記 |
| 主要文件中的空行 | 保留並原樣輸出；空行視為標題行，但匹配不到任何關鍵字，所以會結束上一個區塊的標記 |
| 關鍵字檔中的空行 | 略過 |
| 輸出 | 印到 stdout；統計和警告訊息印到 stderr |

### 1.3 測資

```
main.txt                      key.txt
ABCDrtyuio9876rdchvcx         ABCD
+lkjhgfc                      DCBA
+ASDW@#$Thjko
UYGFuytrdfg678
+8765edfgjkKUYTD
ABCDABCD
DCBAliuyt567
+kjhgdr6&*()
```

預期輸出：

```
*ABCDrtyuio9876rdchvcx
*+lkjhgfc
*+ASDW@#$Thjko
UYGFuytrdfg678
+8765edfgjkKUYTD
*ABCDABCD
*DCBAliuyt567
*+kjhgdr6&*()
```

---

## 2. 開發過程

1. **從 stdin 讀一份輸入**: 主要文件和關鍵字用一個空白行分隔。用 `getline` 一行一行讀，不能用 `cin >>`，因為 `>>` 會跳過空白和換行，看不到分隔用的空白行。
2. **改成讀一個 `.txt` 檔**: 用 `ifstream` 開檔，讀法不變。
3. **自己寫出第一版比對邏輯**: 雙層迴圈，外層跑關鍵字、內層掃主要文件，匹配到就直接改字串。
4. **改成兩個檔案輸入**: 抽出 `readLines` 函式，並改成「一次掃過 ＋ `marking` 狀態」的寫法。
5. **加上關鍵字格式檢查**: 規格補上「關鍵字只會由大寫字母組成」。

### 2.1 Windows 環境踩到的坑

| 問題 | 原因 | 解法 |
|---|---|---|
| `g++ : 無法辨識 'g++' 詞彙` | 沒裝編譯器，或沒加進 `PATH` | 用 MSYS2 安裝 `mingw-w64-ucrt-x86_64-gcc`，把 `C:\msys64\ucrt64\bin` 加進 `PATH`，重開終端機 |
| 找 `g++` 時打 `where g++` 沒反應 | PowerShell 的 `where` 是 `Where-Object` 的別名 | 改打 `where.exe g++` |
| heredoc `<<'EOF'` 不能用 | 那是 bash 語法 | PowerShell 改用 here-string：`@' ... '@ \| .\mark.exe` |
| `< input.txt` 不能用 | PowerShell 不支援 `<` 輸入導向 | 改用 `Get-Content input.txt \| .\mark.exe`，或讓程式自己開檔 |
| `$Thjko` 消失 | 雙引號字串會把 `$` 當變數展開 | bash 用 `<<'EOF'`，PowerShell 用 `@' ... '@`，都是單引號版本 |
| 中文輸出變亂碼 | 終端機預設 Big5（代碼頁 950） | `chcp 65001`，或把輸出訊息改成英文 |
| 用 `>` 存的檔案讀不到 | Windows PowerShell 5.1 的 `>` 存成 UTF-16 | 用編輯器存成 UTF-8，或用 `Out-File -Encoding utf8` |

---

## 3. 程式架構

| 函式 | 做什麼 | 重點 |
|---|---|---|
| `readLines` | 開檔，把每一行讀進 `vector<string>` | 去掉第一行的 UTF-8 BOM、每行結尾的 `'\r'`；`skipEmpty` 決定要不要略過空行 |
| `isValidKey` | 檢查關鍵字是否只由 `A`–`Z` 組成 | 空字串也算不合法 |
| `isHeader` | 判斷一行是不是標題行 | 開頭不是 `+` 就是標題行，空行也算 |
| `matchesAnyKey` | 判斷一行是否以任一關鍵字開頭 | 找到一個就提早 `return true` |
| `main` | 決定檔名 → 讀檔 → 過濾關鍵字 → 一次掃過並輸出 | 用 `marking` 記住目前區塊的狀態 |

---

## 4. 看不懂的兩個地方

### 4.1 `main` 開頭的檔名設定：`argc` 與 `argv`

```cpp
int main(int argc, char* argv[]) {
    string mainFile = "main.txt";
    string keyFile = "key.txt";
    if (argc >= 2) mainFile = argv[1];
    if (argc >= 3) keyFile = argv[2];
```

- `main` 可以接兩個參數，執行程式時在後面打的東西都會傳進來
- **`argc` (argument count)**: 參數的個數，**程式名稱本身也算一個**
- **`argv` (argument vector)**: 每個參數的字串，`argv[0]` 是程式名稱，`argv[1]` 開始才是你打的參數

| 執行指令 | `argc` | `argv[1]` | `argv[2]` | `mainFile` | `keyFile` |
|---|---|---|---|---|---|
| `.\mark.exe` | 1 | （沒有） | （沒有） | `main.txt` | `key.txt` |
| `.\mark.exe a.txt` | 2 | `a.txt` | （沒有） | `a.txt` | `key.txt` |
| `.\mark.exe a.txt b.txt` | 3 | `a.txt` | `b.txt` | `a.txt` | `b.txt` |

**為什麼一定要先檢查 `argc`**: 參數不夠時，`argv[1]`、`argv[2]` 不是合法的字串。直接拿來建 `string` 是未定義行為 (UB)，程式可能直接當掉。所以先確認 `argc` 夠大，才去讀對應的 `argv`。

**跟之前三元運算子寫法的對應**: 之前的寫法是

```cpp
string mainFile = (argc >= 2) ? argv[1] : "main.txt";
```

`條件 ? A : B` 的意思是「條件成立就取 A，否則取 B」，所以這行跟下面兩行完全等價：

```cpp
string mainFile = "main.txt";
if (argc >= 2) mainFile = argv[1];
```

現在的程式碼改用 `if` 的寫法，比較好讀。

### 4.2 `matchesAnyKey` 和 `marking` 怎麼一起運作

```cpp
bool matchesAnyKey(const string& line, const vector<string>& keys) {
    for (const string& key : keys) {
        if (line.rfind(key, 0) == 0) return true;
    }
    return false;
}
```

**`line.rfind(key, 0) == 0` 是什麼意思**:
- `rfind(key, pos)` 從位置 `pos` 往前找 `key`，找到就回傳位置，找不到回傳 `string::npos`
- `pos = 0` 代表只能從位置 0 開始找，所以它只會檢查「`line` 的最前面是不是 `key`」
- 回傳 `0` 就代表 `line` 以 `key` 開頭
- C++20 有更直觀的 `line.starts_with(key)`，意思一樣

**`main` 裡的迴圈**:

```cpp
bool marking = false;
for (const string& s : mainlist) {
    if (isHeader(s)) {
        marking = matchesAnyKey(s, keylist);
    }
    if (marking) cout << '*';
    cout << s << '\n';
}
```

把 `marking` 想成一個**開關**：
- 遇到標題行：問 `matchesAnyKey` 這行要不要標，答案存進開關
- 遇到 `+` 行：不重新判斷，開關維持上一個標題行設定的狀態
- 每一行輸出前看開關：開著就先印一個 `*`

**用測資跑一次**:

| 行 | 標題行？ | `matchesAnyKey` 的過程 | `marking` | 輸出 |
|---|---|---|---|---|
| `ABCDrtyuio9876rdchvcx` | 是 | `ABCD` 在位置 0 → `true` | true | `*ABCDrtyuio9876rdchvcx` |
| `+lkjhgfc` | 否 | 不呼叫 | true（沿用） | `*+lkjhgfc` |
| `+ASDW@#$Thjko` | 否 | 不呼叫 | true（沿用） | `*+ASDW@#$Thjko` |
| `UYGFuytrdfg678` | 是 | `ABCD` ✗、`DCBA` ✗ → `false` | false | `UYGFuytrdfg678` |
| `+8765edfgjkKUYTD` | 否 | 不呼叫 | false（沿用） | `+8765edfgjkKUYTD` |
| `ABCDABCD` | 是 | `ABCD` 在位置 0 → `true` | true | `*ABCDABCD` |
| `DCBAliuyt567` | 是 | `ABCD` ✗、`DCBA` 在位置 0 → `true` | true | `*DCBAliuyt567` |
| `+kjhgdr6&*()` | 否 | 不呼叫 | true（沿用） | `*+kjhgdr6&*()` |

注意 `ABCDABCD` 這行：它底下沒有 `+` 行，但下一行 `DCBAliuyt567` 是標題行，會重新設定開關，所以不會有「標記延續到下一個區塊」的問題。

---

## 5. 第一版與改版的比較

### 5.1 第一版的寫法

```cpp
for (const string& key : keylist) {
    for (size_t i = 0; i < mainlist.size(); ++i) {
        if (mainlist[i].rfind(key, 0) == 0) {
            mainlist[i] = addstar(mainlist[i]);
            for (size_t j = i + 1; j < mainlist.size() && !mainlist[j].empty() && mainlist[j][0] == '+'; ++j) {
                mainlist[j] = addstar(mainlist[j]);
            }
        }
    }
}
```

### 5.2 第一版的問題

| 問題 | 說明 | 加上「關鍵字只由大寫字母組成」後 |
|---|---|---|
| 邊比對邊修改資料 | 後面的關鍵字比對的是已經加了 `*` 的字串，結果會受關鍵字順序影響。例如關鍵字 `ABCD`、`*ABCD` 會讓同一行變成 `**` | 關鍵字不可能以 `*` 開頭，**實際上不會發生** |
| `+` 行也被拿去比對 | 規格只比對標題行，但內層迴圈每一行都比。例如關鍵字 `+lk` 會把 `+lkjhgfc` 當成標題行 | 關鍵字不可能以 `+` 開頭，**實際上不會發生** |
| 跳過開頭空行的判斷放在 `trimCR` 之前 | Windows 換行的空行讀進來是 `"\r"`，不算 empty，不會被跳過；`trimCR` 之後變成空字串，馬上 `break`，主要文件讀到 0 行 | **仍然會發生**，跟關鍵字內容無關 |
| 計算和輸出混在一起 | `addstar` 修改原始資料；除錯訊息印在 `cout`，會混進正式輸出 | 仍然存在，屬於寫法問題 |

**結論**: 在新規格下，第一版的前兩個問題剛好被輸入限制擋掉了，但這代表程式的正確性**依賴輸入保證**。改版的寫法不管關鍵字長怎樣都正確，規格之後再改也不用擔心。

### 5.3 改版的寫法：一次掃過 ＋ 狀態開關
- 不修改原始資料，只在輸出時決定要不要先印 `*`
- 只有標題行會拿去比對
- 一行最多一個 `*`
- 主要文件只掃一次

**複雜度**: 令主要文件 $M$ 行、關鍵字 $K$ 個、每行最長 $L$ 個字元。兩個版本的時間複雜度都是 $O(M \cdot K \cdot L)$，改版的好處在於正確性和可讀性，不在 big-O。改版的 `matchesAnyKey` 找到一個關鍵字就提早結束，`+` 行也完全不用比對，所以實際上會少做很多事。

---

## 6. 易錯點與 C++ 小知識

1. **讀行一律用 `getline`**: `cin >>` / `fin >>` 會跳過空白和換行，讀不到空行，也會把一行中間有空格的內容切開。
2. **Windows 換行要處理 `'\r'`**: Windows 的換行是 `"\r\n"`，`getline` 只會去掉 `'\n'`。不處理的話，空行會變成 `"\r"`，比對時也會多一個字元。
3. **先 trim 再判斷空行**: 順序反過來，`"\r"` 就不會被當成空行。
4. **UTF-8 BOM**: 有些編輯器會在檔案最前面加 3 個 byte（`EF BB BF`），不去掉的話第一行就匹配不到關鍵字。
5. **空字串會匹配所有行**: `line.rfind("", 0)` 永遠回傳 `0`。所以關鍵字檔的空行一定要略過，`isValidKey` 也把空字串視為不合法。
6. **`cout` 和 `cerr` 分開用**: 正式結果印到 `cout`，統計和警告印到 `cerr`。把輸出導到檔案時，`cerr` 的內容不會混進去。
7. **讀 `argv` 之前先檢查 `argc`**: 參數不夠時讀 `argv[1]` 是未定義行為。
8. **輸入保證不等於可以不檢查**: 第一版在新規格下剛好正確，但只要輸入限制一放寬就會出錯。程式本身最好就是對的，不要靠輸入保證撐著。

---

## 7. 測試清單

| 測試情境 | 輸入重點 | 預期結果 |
|---|---|---|
| 題目範例 | 1.3 的測資 | 與預期輸出完全相同 |
| 標題行底下沒有 `+` 行 | `ABCDABCD` 後面直接接下一個標題行 | `*ABCDABCD`，下一個區塊重新判斷 |
| 主要文件開頭是 `+` 行 | 第一行是 `+orphan` | 不標記 |
| 關鍵字比標題行長 | 標題行 `AB`、關鍵字 `ABCD` | 不匹配，不標記 |
| 不合法的關鍵字 | `abcd`、`AB CD` | 略過，`cerr` 顯示 `Warning: invalid key skipped` |
| 關鍵字檔有空行 | 中間或結尾有空行 | 略過，不會變成「匹配所有行」 |
| 主要文件有空行 | 兩個區塊中間有空行 | 空行原樣輸出，並結束上一個區塊的標記 |
| Windows 換行 ＋ BOM | 用 `\r\n` 存檔，開頭有 BOM | 結果與 Unix 換行相同 |
| 檔案不存在 | 指定不存在的檔名 | `cerr` 顯示 `Cannot open file`，結束碼 1 |

以上情境都已經實際編譯執行過，結果符合預期。

---

## 8. 完整程式碼 (C++)

```cpp
// mark：依照關鍵字檔，在主要文件中標記符合的區塊
//
// 用法：
//   mark.exe                       讀取 main.txt 與 key.txt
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
        if (line.rfind(key, 0) == 0) return true;   // 從位置 0 找到 key，代表 line 以 key 開頭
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
    if (!readLines(mainFile, mainlist, false)) return 1;   // 主要文件保留空行，輸出才會跟原檔一致
    if (!readLines(keyFile, rawKeys, true)) return 1;      // 關鍵字檔略過空行

    // 只留下合法的關鍵字
    vector<string> keylist;
    for (const string& key : rawKeys) {
        if (isValidKey(key)) {
            keylist.push_back(key);
        } else {
            cerr << "Warning: invalid key skipped: [" << key << "]\n";
        }
    }

    cerr << "main: " << mainlist.size() << " lines, key: " << keylist.size() << " valid keys\n";

    bool marking = false;   // 目前這個區塊要不要標 '*'
    for (const string& s : mainlist) {
        if (isHeader(s)) {
            marking = matchesAnyKey(s, keylist);   // 遇到標題行：重新決定這個區塊要不要標
        }
        if (marking) cout << '*';                  // '+' 行沿用所屬標題行的結果
        cout << s << '\n';
    }
    return 0;
}
```
