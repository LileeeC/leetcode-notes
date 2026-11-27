# LeetCode 28. Find the Index of the First Occurrence in a String

- **難度**: Easy
- **標籤**: String、Two Pointers、String Matching、KMP
- **刷題日期**: 2026-11-27
- **複習狀態**: ⬜ 待複習（建議 D+1 / D+7 / D+30 回顧 KMP 的 `lps` 建表）

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)

**題意**: 給兩個字串 `haystack` 和 `needle`，回傳 `needle` 在 `haystack` 中**第一次出現**的起始 index；如果不存在，回傳 `-1`。

**輸入 / 輸出 (I/O)**:
- Input：`haystack = "sadbutsad"`, `needle = "sad"` → Output：`0`
- Input：`haystack = "leetcode"`, `needle = "leeto"` → Output：`-1`

**限制條件 (Constraints)**:
- `1 <= haystack.length, needle.length <= 10^4`
- 兩個字串都只包含小寫英文字母
- 因為長度至少為 1，題目不會給空的 `needle`（不用處理 `needle == ""` 要回傳 `0` 的慣例）

**特殊狀況 (Edge Cases)**:
- `needle` 比 `haystack` 長：直接回傳 `-1`
- 兩者完全相同：回傳 `0`
- `needle` 在最後面才出現（例如 `"abc"` 找 `"c"`）：要確認迴圈有跑到 `i == hlen - nlen`
- 重複字元很多的字串（例如 `"aaaaab"` 找 `"aab"`）：暴力法在這種輸入最慢，也是 KMP 最能發揮的地方

---

## 2. 思路演進 (Intuition & Thought Process)

### 2.1 暴力比對 (Brute Force / Two Pointers)
最直覺的做法：把 `haystack` 每個可能的起點 `i`（`0` 到 `hlen - nlen`）都試一次，從該位置開始和 `needle` 一個一個字元比對。
- 全部比對成功 → 回傳 `i`
- 中途失敗 → `i` 往右移一格，`needle` 從頭再比

**缺點**: 失敗時會把已經比對成功的部分全部丟掉。例如 `haystack = "aaaaab"`、`needle = "aab"`，每個起點都比到最後一個字元才失敗，前面比過的 `a` 一直被重複比對。

### 2.2 KMP 演算法 (Knuth–Morris–Pratt)
**核心觀察**: 比對失敗時，已經比對成功的那段字串就是 `needle` 的某個 prefix，所以它的內容我們是知道的。可以利用 `needle` 自身「前綴 = 後綴」的結構，讓 `haystack` 的指標 `i` **永遠不回頭**，只把 `needle` 的指標 `j` 退回合理的位置。

**LPS 陣列 (Longest Proper Prefix which is also Suffix)**:
- `lps[i]` 表示 `needle[0..i]` 這段子字串中，「既是真前綴、也是真後綴」的最長長度
- 「真 (proper)」代表不能等於整段字串本身

**以 `needle = "aabaaab"` 為例**:

| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| char | a | a | b | a | a | a | b |
| lps | 0 | 1 | 0 | 1 | 2 | 2 | 3 |

- `i = 5` 時，`j = 2`，`needle[5] = 'a'` ≠ `needle[2] = 'b'` → `j = lps[1] = 1`
- 再比 `needle[5] = 'a'` == `needle[1] = 'a'` → `j = 2`，所以 `lps[5] = 2`
- 這一步就是 `while` fallback 的意義：失配時退到「次長的可用前綴」繼續嘗試，而不是直接歸零

**兩階段流程**:
1. **建表**: `needle` 自己跟自己比對，算出 `lps`
2. **搜尋**: 用同一套邏輯拿 `needle` 去比 `haystack`；當 `j == nlen` 代表完整匹配，起點是 `i - nlen + 1`

> 建表和搜尋的程式碼結構幾乎一模一樣，記住一份就能寫出另一份。

### 2.3 STL `std::string::find`
工程實務上直接呼叫標準函式庫最好讀、最不容易寫錯。面試時可以先提這個寫法，再說明面試官想看的應該是手刻的版本。

---

## 3. 複雜度分析 (Complexity Analysis)

令 $M$ = `haystack.length`，$N$ = `needle.length`。

| 解法 | 時間複雜度 | 空間複雜度 | 備註 |
|---|---|---|---|
| A. KMP | $O(M + N)$ | $O(N)$ | 建表 $O(N)$ ＋ 搜尋 $O(M)$ |
| B. 暴力比對 | $O((M - N + 1) \cdot N)$，最差約 $O(M \cdot N)$ | $O(1)$ | 隨機字串的平均表現其實不差 |
| C. `string::find` | 依實作而定，最差 $O(M \cdot N)$ | $O(1)$ | C++ 標準沒有規定演算法 |

**為什麼 KMP 是線性的 (Amortized Analysis)**:
- 外層 `i` 只會前進，總共 $M$ 次
- `j` 每輪最多 `+1`，所以全程最多增加 $M$ 次
- `while` 每跑一次 `j` 至少減 1，而 `j` 不會小於 0，所以 `while` 的總次數不會超過 `j` 的總增加量
- 因此搜尋階段總共是 $O(M)$，建表階段同理是 $O(N)$

**補充**: libstdc++ 的 `find` 大致是先用 `traits::find` 找第一個字元，再用 `compare` 比對剩下的部分，本質上還是暴力法，只是常數小。需要保證效能的話，可以用 C++17 的 `std::boyer_moore_searcher` 搭配 `std::search`。

---

## 4. 易錯點與盲點總結 (Key Takeaways)

1. **KMP fallback 要寫 `j = lps[j - 1]`，不是 `lps[j]`**: `j` 代表「目前已匹配的長度」，失配時要看的是已匹配那段 `needle[0..j-1]` 的 LPS。
2. **fallback 要用 `while`，不能用 `if`**: 退一次之後可能還是不匹配，要一路退到匹配成功或 `j == 0` 為止。
3. **建表的 `i` 從 `1` 開始**: `lps[0]` 一定是 0，因為長度 1 的字串沒有真前綴。
4. **回傳起點是 `i - nlen + 1`**: 匹配完成時 `i` 指向的是匹配段的**最後一個字元**，不是起點。
5. **暴力法的 `hlen - nlen` 要用 `int`**: 如果直接寫 `haystack.size() - needle.size()`，`size_t` 是 unsigned，`needle` 比較長時會 underflow 變成很大的數字，迴圈會越界存取。解法 B 先把長度存成 `int`，剛好避開這個問題。
6. **`string::npos` 的處理**: `npos` 是 `size_t` 的最大值，要先跟 `npos` 比較，再轉成 `int` 回傳。
7. **參數傳遞**: 解法 B 用 by value 傳 `string`，會多複製一次。改成 `const string&` 比較好（解法 A、C 已經是這樣寫）。
8. **面試策略**: 先講暴力法和複雜度 → 指出重複比對的浪費 → 帶出 KMP 和 LPS 的概念 → 提到實務上會用 `find`。

---

## 5. 程式碼實作 (C++)

### 解法 A：KMP 演算法（面試理論最佳解）

```cpp
class Solution {
public:
    int strStr(const string& haystack, const string& needle) {
        int hlen = haystack.size();
        int nlen = needle.size();
        if (hlen < nlen) return -1;

        // Step 1: 建立 LPS 表（needle 自己跟自己比對）
        vector<int> lps(nlen, 0);
        for (int i = 1, j = 0; i < nlen; i++) {
            while (j > 0 && needle[i] != needle[j]) {
                j = lps[j - 1];          // 失配：退回次長的可用前綴
            }
            if (needle[i] == needle[j]) {
                j++;                     // 匹配：前綴長度 +1
            }
            lps[i] = j;
        }

        // Step 2: 用 LPS 在 haystack 中搜尋，i 永不回頭
        for (int i = 0, j = 0; i < hlen; i++) {
            while (j > 0 && haystack[i] != needle[j]) {
                j = lps[j - 1];
            }
            if (haystack[i] == needle[j]) {
                j++;
            }
            if (j == nlen) {
                return i - nlen + 1;     // i 是匹配段的最後一個字元
            }
        }
        return -1;
    }
};
```

### 解法 B：雙指標暴力比對法

```cpp
class Solution {
public:
    int strStr(string haystack, string needle) {
        int hlen = haystack.length();
        int nlen = needle.length();
        // 用 int 計算 hlen - nlen，避免 size_t underflow
        for (int i = 0; i <= hlen - nlen; i++) {
            int start = 0;
            while (start < nlen && haystack[i + start] == needle[start]) {
                start++;
            }
            if (start == nlen) return i;
        }
        return -1;
    }
};
```

### 解法 C：STL `std::string::find`（工程實務寫法）

```cpp
class Solution {
public:
    int strStr(const string& haystack, const string& needle) {
        size_t pos = haystack.find(needle);
        return pos == string::npos ? -1 : (int)pos;
    }
};
```