# [0151] 反轉字串中的單字 (Reverse Words in a String)

- **難度**：Medium
- **標籤**：`Two Pointers` `String`
- **刷題日期**：2026-11-26
- **複習狀態**：🟢 原地快慢雙指標＋兩次反轉最佳解與 STL 寫法皆已掌握
- **延伸練習**：[kama的右旋字符串](https://kamacoder.com/problempage.php?pid=1065)

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)
* **題目目標**: 給定一個輸入字串 `s`，請反轉字串中**單字的順序**，並以**單一空白**連接回傳（單字內部的字母順序保持不變）。
* **空白處理規格**:
  - 單字定義為連續的非空白字元序列，單字之間至少由一個空白分隔。
  - 輸入字串 `s` 可能包含**前導空白（Leading spaces）**、**尾隨空白（Trailing spaces）**，或單字之間有**多個連續空白**。
  - 回傳的結果字串中，頭尾不能有任何空白，且兩個單字之間只能保留**唯一一個空白**。
* **輸入限制**:
  - $1 \le \text{s.length} \le 10^4$
  - `s` 包含英文字母（大小寫）、數字與空白 `' '`。
  - `s` 中至少包含一個單字。
* **特殊狀況 (Edge Cases) **:
  - **前後皆有多餘空白**: 例如 `s = "  hello world  "` $\rightarrow$ 輸出 `"world hello"`。
  - **單字間有多個連續空白**: 例如 `s = "a good   example"` $\rightarrow$ 輸出 `"example good a"`。
  - **結尾無空白的字串**: 例如 `s = "the sky is blue"`，手動掃描字串時容易在迴圈結束後漏掉最後一個單字。

---

## 2. 思路演進 (Intuition & Thought Process)

### 🟡 思路一：手動掃描切分單字 ＋ 反向走訪 `vector<string>`（額外空間 $O(N)$）
* **直覺**: 走訪字串 `s` 並用暫存字串 `word` 累積連續的非空白字元；每次遇到空白且 `!word.empty()` 時將單字推進 `vector<string>`。掃描結束後補上最後一個單字，再從後往前走訪 `vector` 組裝答案。
* **優缺點**: 邏輯直覺易懂，但需配置多個 `std::string` 物件，額外空間複雜度為 $O(N)$。

### 🔵 思路二：C++ STL 字符串流 `std::istringstream`（日常工程實務首選）
* **核心思想**: 利用 `<sstream>` 提供的 `std::istringstream iss(s)`，其 `>>` 提取運算子天然會自動略過所有前導、尾隨與連續空白字元，精準切出每個單字後再反向拼接。
* **適用情境**: 日常業務邏輯開發中程式碼最精簡、幾乎不會寫出邊界 Bug；但同樣需要 $O(N)$ 額外空間與多次 Heap 動態配置。

### 🟢 最佳化解法：快慢雙指標原地移除多餘空白 ＋ 兩次反轉（$O(N)$ 時間，$O(1)$ 額外空間）
* **核心思想**: C++ 的 `std::string` 支援原地修改（Mutable）。透過**「先原地壓縮去除多餘空白 $\rightarrow$ 整體反轉 $\rightarrow$ 逐個單字局部反轉」**，即可在不配置額外陣列的情況下完成任務。
* **演算法步驟**:
  1. **快慢雙指標移除多餘空白（對齊 LC 27 Remove Element 技巧）**:
     - `slow = 0` 指向下一個合法字元的寫入位置，`fast = 0` 負責探路掃描。
     - 遇到非空白字元時：若 `slow != 0`（代表不是第一個單字），先補上一個空白 `s[slow++] = ' '`；接著用 `while` 迴圈將整個單字搬移至 `slow` 位置。
     - 迴圈結束後呼叫 `s.resize(slow)` 截斷尾巴殘留字元。
  2. **整體反轉**: 呼叫 `std::reverse(s.begin(), s.end())`（例如 `"the sky is blue"` $\rightarrow$ `"eulb si yks eht"`）。
  3. **單字局部反轉**: 用雙指標 `start` 與 `end` 定位每個以空白分隔的區間，逐一呼叫 `std::reverse(s.begin() + start, s.begin() + end)` 將每個單字內部字母轉正。

---

## 3. 複雜度分析 (Complexity Analysis)
* **時間複雜度**: $O(N)$ — 其中 $N$ 為字串 `s` 的長度。快慢雙指標移除空白花費 $O(N)$，整體 `std::reverse` 花費 $O(N)$，逐單字局部 `std::reverse` 每個字元至多再被交換一次（合計 $O(N)$），總時間複雜度為 $O(N)$。
* **空間複雜度**: $O(1)$（原地雙指標最佳解）— 直接在原字串 `s` 上原地覆蓋與反轉，僅使用常數個索引變數。（若採用 `vector` 或 `std::istringstream` 寫法，空間複雜度則為 $O(N)$。）

---

## 4. 易錯點與盲點總結 (Key Takeaways)
* **原地移除空白的「單字間補空格」時機**:
  - 切勿在每次搬移完單字後無條件補空白（否則結尾會多出一個空白，還得額外判斷移除）。改在**「準備寫入新單字之前，檢查 `if (slow != 0)` 才先補一個 `' '`**」，即可保證開頭與結尾絕對沒有多餘空白。
* **手動切分單字時的 3 個常見陷阱**:
  1. **漏掉最後一個單字**: 迴圈結束後務必檢查 `if (!word.empty()) tmp.push_back(word);`。
  2. **反向走訪迭代器越界**: 不可寫 `for (auto it = tmp.end(); it >= tmp.begin(); it--)`（`end()` 不可解參考且 `begin()` 再減一會觸發 UB）；應使用索引 `for (int i = static_cast<int>(tmp.size()) - 1; i >= 0; i--)` 或反向迭代器 `rbegin()` / `rend()`。
  3. **組裝結果前忘記清空暫存變數**: 應另外宣告乾淨的 `ans`（搭配 `ans.reserve(s.size())`）拼接結果，避免原 `word` 殘留最後一個單字造成重複。
* **工程與面試的寫法權衡**:
  - 一般業務開發直接用 `std::istringstream` 追求最高可讀性；高併發封包解析（Zero-Copy）、記憶體受限環境與演算法面試則採用**原地快慢雙指標＋兩次反轉**展現底層掌控力。

---

## 5. 程式碼實作 (C++)

### 解法 A：手動掃描切分單字 ＋ 反向走訪 `vector<string>`，額外暫存空間 $O(N)$

```cpp
class Solution {
public:
    string reverseWords(string s) {
        string word;
        vector<string> tmp;
        for(char c : s){
            if(c == ' '){
                if(!word.empty()){
                    tmp.push_back(word);
                    word.clear();
                }
            }else if(c != ' '){
                word += c;
            }
        }
        if(!word.empty()){
            tmp.push_back(word);
            word.clear();
        }
        for(int i = static_cast<int>(tmp.size())-1; i>=0; i--){
            word += tmp[i];
            if(i > 0) word += ' ';
        }
        return word;
    }
};
```

### 解法 B：原地快慢雙指標 ＋ 兩次反轉（面試 $O(1)$ 空間最佳解）

```cpp
class Solution {
public:
    string reverseWords(string s) {
        int n = s.size();
        int slow = 0;

        // 1. 快慢雙指標原地移除頭尾與中間多餘空白
        for(int fast = 0; fast < n; fast++){
            if(s[fast] != ' '){
                if(slow != 0){
                    s[slow++] = ' ';
                }
                while(fast < n && s[fast] != ' '){
                    s[slow++] = s[fast++]; // 將整個單字搬移至 slow 位置
                }
            }
        }
        s.resize(slow);

        // 2. 反轉整個字串
        reverse(s.begin(), s.end());

        // 3. 逐個單字局部反轉回來
        int left = 0;
        for(int right = 0; right <= slow; right++){
            if(right == slow || s[right] == ' '){
                reverse(s.begin()+left, s.begin()+right);
                left = right+1;
            }
        }
        return s;
    }
};
```

### 解法 C：`std::istringstream` 字符串流（日常工程開發簡潔寫法）

```cpp
#include <sstream>
#include <string>
#include <vector>

class Solution {
public:
    string reverseWords(string s) {
        std::istringstream iss(s);
        std::vector<std::string> words;
        std::string word;

        // 自動略過所有前導、尾隨與連續空白，精準提取每個單字
        while (iss >> word) {
            words.push_back(word);
        }

        std::string ans;
        ans.reserve(s.size());

        // 從後往前組裝單字，並以單一空白分隔
        for (int i = static_cast<int>(words.size()) - 1; i >= 0; i--) {
            ans += words[i];
            if (i > 0) {
                ans += ' ';
            }
        }

        return ans;
    }
};
```