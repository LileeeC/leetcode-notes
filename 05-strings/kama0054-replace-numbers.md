# [卡碼網 0054] 替換數字 (Replace Numbers)

- **難度**：Easy
- **標籤**：`String` `Two Pointers` `In-place`
- **刷題日期**：2026-11-26
- **複習狀態**：🟢 原地擴容＋從後往前雙指標最佳解已掌握

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)
* **題目目標**: 給定一個僅包含小寫英文字母與數字字元的字串 `s`，請將字串中的所有字母保持不變，並將每一個數字字元（`'0'` ~ `'9'`）替換為 `"number"`。
* **範例**:
  - 輸入：`s = "a1b2c3"` $\rightarrow$ 輸出：`"anumberbnumbercnumber"`
  - 輸入：`s = "a5b"` $\rightarrow$ 輸出：`"anumberb"`
* **輸入限制**:
  - $1 \le \text{s.length} \lt 10000$
  - `s` 僅包含小寫英文字母與數字字元。
* **特殊狀況 (Edge Cases) **:
  - **全數字字串**: 例如 `s = "123"`，擴容後長度為原長度的 $6$ 倍（每個數字從 $1$ 格變 $6$ 格，淨增加 $5$ 格），輸出 `"numbernumbernumber"`。
  - **無數字字串**: 例如 `s = "abc"`，`count = 0`，擴容大小不變，原樣輸出 `"abc"`。

---

## 2. 思路演進 (Intuition & Thought Process)

### 🟡 思路一：開新字串累加法（工程實務開發首選）
* **直覺**: 統計數字個數 `count` 後，建立新字串 `ans`，透過 `ans.reserve(s.size() + count * 5)` 預先配置足夠記憶體，再走訪原字串，遇到數字執行 `ans += "number"`，否則 `ans += c`。
* **優缺點**: 可讀性最高、最不容易寫錯邊界，適合日常工作開發；但額外空間複雜度為 $O(N)$，無法滿足面試官「**不得使用額外空間、必須原地（In-place）修改**」的要求。

### 🔴 思路二：原地從前往後直接插入（$O(N^2)$ 效能陷阱）
* **直覺**: 在原字串 `s` 上從左往右掃描，遇到數字直接呼叫 `s.insert()` 或 `s.replace()` 插入 `"number"`。
* **瓶頸**: 每次把 $1$ 個字元替換成 $6$ 個字元，後方的所有字元都必須整體往右搬移 $5$ 格；最壞情況下（全數字）時間複雜度退化為 $O(N^2)$。

### 🟢 最佳化解法：先 `resize` 擴容 ＋ 從後往前雙指標填充（$O(N)$ 時間，$O(1)$ 額外空間）
* **核心思想**: 陣列與字串的原地擴充題型，標準套路是**「先計算最終總長度並一次擴容，再由後往前填充」**。因為寫入指標 `sNewIndex` 永遠位於讀取指標 `sOldIndex` 的右側，尚未讀取的字元絕對不會被覆蓋，且每個字元僅需搬移一次。
* **演算法步驟**:
  1. **統計數字個數**: 走訪原字串 `s`，計算數字字元總數 `count`（可用 `<cctype>` 的 `std::isdigit` 或 `c >= '0' && c <= '9'`）。
  2. **記錄舊尾端並擴容**: 記下原字串最後一格索引 `int sOldIndex = static_cast<int>(s.size()) - 1`，呼叫 `s.resize(s.size() + count * 5)` 將字串直接撐大至最終長度，並設定新尾端索引 `int sNewIndex = static_cast<int>(s.size()) - 1`。
  3. **從後往前雙指標覆蓋**: 在 `sOldIndex >= 0` 條件下：
     - 若 `s[sOldIndex]` 為數字字元，從 `sNewIndex` 往左依序寫入 `'r'`, `'e'`, `'b'`, `'m'`, `'u'`, `'n'`。
     - 若為一般小寫字母，直接搬移 `s[sNewIndex--] = s[sOldIndex]`。
     - 每次迴圈將 `sOldIndex--`。

---

## 3. 複雜度分析 (Complexity Analysis)
* **時間複雜度**: $O(N)$ — 其中 $N$ 為原字串長度。第一階段統計數字個數花費 $O(N)$，`resize` 擴容與第二階段雙指標從後往前線性掃描各花費 $O(N)$，總時間複雜度為 $O(N)$。
* **空間複雜度**: $O(1)$（不計回傳／原地擴容後的輸出字串本身）— 直接在原字串 `s` 的連續記憶體空間上原地覆蓋，僅使用常數個索引變數。

---

## 4. 易錯點與盲點總結 (Key Takeaways)
* **為何必須先呼叫 `s.resize(...)`（省略會發生緩衝區溢位）**:
  - C++ 的 `std::string` 透過下標 `s[idx]` 寫入時**不會自動擴容，也不會檢查邊界**。若未先 `resize` 撐大字串長度，直接往超出原 `s.size()` 的位置寫入會觸發 **Buffer Overflow（緩衝區溢位）與未定義行為（UB） **，輕則改壞相鄰記憶體或印出截斷亂碼（`cout << s` 只會輸出到原本的 `s.size()`），重則直接導致 `Segmentation Fault / Heap-Buffer-Overflow` 當機。
* **為何要從後往前倒序寫入 `"rebmun"`**:
  - 因為 `sNewIndex` 是由右向左遞減移動（`sNewIndex--`），因此必須先寫入單字的最後一個字母 `'r'`，最後寫入 `'n'`，正向讀取時才會是正確的 `"number"`。
* **同類型經典延伸題**:
  - 此「計算最終長度 $\rightarrow$ 由後往前雙指標填充」技巧與 **LeetCode 88（Merge Sorted Array 合併兩個有序陣列） ** 完全相通。

---

## 5. 程式碼實作 (C++)

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s;
    while (std::cin >> s) {
        int oldSize = s.size();
        int count = 0; // 統計數字字元個數

        for (char c : s) {
            if (c >= '0' && c <= '9') {
                count++;
            }
        }

        // 1. 將字串原地擴充至最終大小（每個數字多佔 5 個字元空間）
        s.resize(oldSize + count * 5);

        int sOldIndex = oldSize - 1;
        int sNewIndex = static_cast<int>(s.size()) - 1;

        // 2. 從後往前雙指標填充，避免覆蓋尚未讀取的字元
        while (sOldIndex >= 0) {
            if (s[sOldIndex] >= '0' && s[sOldIndex] <= '9') {
                s[sNewIndex--] = 'r';
                s[sNewIndex--] = 'e';
                s[sNewIndex--] = 'b';
                s[sNewIndex--] = 'm';
                s[sNewIndex--] = 'u';
                s[sNewIndex--] = 'n';
            } else {
                s[sNewIndex--] = s[sOldIndex];
            }
            sOldIndex--;
        }

        std::cout << s << '\n';
    }
    return 0;
}
```