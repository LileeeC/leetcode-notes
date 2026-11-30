# LeetCode 1047. Remove All Adjacent Duplicates In String

- **難度**: Easy
- **標籤**: String、Stack、Two Pointers
- **刷題日期**: 2026-11-30
- **複習狀態**: ⬜ 待複習（建議 D+1 / D+7 / D+30 回顧「`string` 當 stack」與「`s` 的前半段就是 stack」的快慢指標寫法）
- **相關題目**: LC20（stack 配對）、LC27 / LC151（快慢雙指標原地操作）

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)

**題意**: 給一個只含小寫字母的字串 `s`，反覆刪除「兩個相鄰且相同」的字元，直到不能再刪為止，回傳最後的字串。答案保證唯一。

**輸入 / 輸出 (I/O)**:
- `s = "abbaca"` → `"ca"`（先刪 `"bb"` 得到 `"aaca"`，再刪 `"aa"` 得到 `"ca"`）
- `s = "azxxzy"` → `"ay"`（`"xx"` → `"zz"` → 剩 `"ay"`）

**限制條件 (Constraints)**:
- `1 <= s.length <= 10^5`
- `s` 只包含小寫英文字母

**特殊狀況 (Edge Cases)**:
- **連鎖消除**: 刪掉一對之後，原本不相鄰的字元變成相鄰，也要繼續刪（例如 `"abba"` → `""`）
- **全部消光**: 例如 `"aabb"`、`"abba"`，答案是空字串
- **沒有任何相鄰重複**: 例如 `"abc"`，原樣回傳
- **三個相同字元**: 例如 `"aaa"`，前兩個消掉後剩一個 `"a"`

---

## 2. 思路演進 (Intuition & Thought Process)

### 2.1 為什麼用 stack
- 新字元要比較的對象，是「目前保留下來的最後一個字元」，也就是 stack 頂端
- 跟頂端相同就 pop（兩個一起消掉），不同就 push
- 消掉一對之後，頂端自動變成更早的字元，下一個字元會跟它比，**連鎖消除就自動處理好了**
- 跟 LC20 的括號配對是同一個模式：「新元素跟最近一個還沒處理掉的元素配對」

### 2.2 第一版：`res` 都是空字串
```cpp
for (int i = 0; i < n; i++) {
    if (!st.empty()) {
        char c = st.top();
        if (s[i] == c) st.pop();
        else st.push(s[i]);
    }
}
```

**問題**: push 只寫在 `if (!st.empty())` 裡面。一開始 stack 是空的，`if` 不成立，什麼都沒做；下一輪還是空的……stack 永遠是空的，`res` 當然也是空的。

**修法**: 要 pop 只有一種情況，其他情況一律 push

```cpp
if (!st.empty() && st.top() == s[i]) st.pop();
else st.push(s[i]);
```

`!st.empty() && st.top() == s[i]` 靠短路求值保護：stack 是空的時候不會執行 `st.top()`。

**判斷技巧**: 先想清楚「什麼情況要 pop」，其餘全部歸到 `else` 的 push，就不會漏掉 stack 為空的情況。

### 2.3 用兩個 `stack<char>` 的問題：順序是反的
- `std::stack` 只能從頂端拿，拿出來的順序是反的
- 第一版用另一個 stack `tmp` 再倒一次，把順序轉回來，再組成字串
- 結果正確，但要多跑兩個迴圈

### 2.4 解法 A：直接把 `string` 當 stack（推薦）
`std::string` 本身就有 stack 需要的所有操作：

| stack 操作 | `std::stack` | `std::string` |
|---|---|---|
| 放到頂端 | `st.push(c)` | `res.push_back(c)` |
| 看頂端 | `st.top()` | `res.back()` |
| 移除頂端 | `st.pop()` | `res.pop_back()` |
| 是否為空 | `st.empty()` | `res.empty()` |

字串的順序本來就是從底到頂，**不用反轉**，處理完直接回傳。

**推演**: `s = "abbaca"`

| `c` | 頂端 | 動作 | `res` |
|---|---|---|---|
| `a` | （空） | push | `"a"` |
| `b` | `a` | push | `"ab"` |
| `b` | `b` | 相同 → pop | `"a"` |
| `a` | `a` | 相同 → pop | `""` |
| `c` | （空） | push | `"c"` |
| `a` | `c` | push | `"ca"` |

第 4 步就是連鎖消除：兩個 `b` 消掉之後，兩個 `a` 變成相鄰，也被消掉。

### 2.5 解法 B：原地快慢雙指標（$O(1)$ 額外空間）

**核心觀念**: **`s` 的前半段 `s[0..slow-1]` 直接當 stack 用**
- `slow` 就是 stack 的大小
- `slow--` 讓 stack 變短，等於 pop 掉最上面的元素；被 pop 的字元其實還留在原位，只是落到 `slow` 之後就不算數了，下次 push 時會被覆蓋
- `slow` 之後的字元都是不算數的舊資料
- 最後 `s.resize(slow)` 截掉後半段

**跟 `string` 當 stack 的對照**:

| 動作 | `string` 當 stack | 原地雙指標 |
|---|---|---|
| stack 的內容 | `res` | `s[0..slow-1]` |
| stack 的大小 | `res.size()` | `slow` |
| 看頂端 | `res.back()` | `s[slow - 1]` |
| push `c` | `res.push_back(c)` | `s[slow] = c; slow++;` |
| pop | `res.pop_back()` | `slow--` |
| 是否為空 | `res.empty()` | `slow == 0` |

**B1：先比再移（比較直觀）**
- 先拿新字元 `s[fast]` 跟頂端 `s[slow - 1]` 比
- 相同 → `slow--`（pop）
- 不同 → `s[slow++] = s[fast]`（push）
- 結構跟解法 A 一模一樣，只是把 `res` 換成 `s` 的前半段

**B2：先移再比**
- 先把新字元放到 `s[slow]`
- 再跟前一個 `s[slow - 1]` 比：相同就 `slow--`，剛放的字元和前一個一起消掉；不同就 `slow++`，確認放入

**B2 推演**: `s = "abbaca"`，**粗體**是有效部分 `s[0..slow-1]`

| fast | `s[fast]` | 第 1 步：`s[slow] = s[fast]` | 第 2 步：比較 | `slow` | 這一輪結束後的 `s` | stack 內容 |
|---|---|---|---|---|---|---|
| 開始 | | | | 0 | `a b b a c a` | `""` |
| 0 | `a` | `s[0] = 'a'` | `slow = 0`，不比較 | 0 → **1** | **`a`** `b b a c a` | `"a"` |
| 1 | `b` | `s[1] = 'b'` | `'b'` vs `s[0]='a'`，不同 | 1 → **2** | **`a b`** `b a c a` | `"ab"` |
| 2 | `b` | `s[2] = 'b'` | `'b'` vs `s[1]='b'`，**相同** | 2 → **1** | **`a`** `b b a c a` | `"a"` |
| 3 | `a` | `s[1] = 'a'` | `'a'` vs `s[0]='a'`，**相同** | 1 → **0** | `a a b a c a` | `""` |
| 4 | `c` | `s[0] = 'c'` | `slow = 0`，不比較 | 0 → **1** | **`c`** `a b a c a` | `"c"` |
| 5 | `a` | `s[1] = 'a'` | `'a'` vs `s[0]='c'`，不同 | 1 → **2** | **`c a`** `b a c a` | `"ca"` |
| 結束 | | `s.resize(2)` | | 2 | **`c a`** | `"ca"` |

- **fast = 2**: 兩個 `b` 消掉，只是 `slow` 從 2 退到 1。`s[1]`、`s[2]` 實際上還是 `b`，但已經在 `slow` 之後，不算數
- **fast = 3**: 新的 `a` 寫到 `s[1]`，覆蓋掉被消掉的 `b`，再跟 `s[0]` 的 `a` 比較，觸發連鎖消除
- **fast = 4**: stack 空了，`c` 寫到 `s[0]`，覆蓋掉舊的 `a`

**為什麼原地覆蓋不會弄壞還沒讀的字元**: `slow` 每一輪最多 `+1`，`fast` 每一輪一定 `+1`，所以 `slow <= fast` 永遠成立。寫入的位置 `s[slow]` 一定是 `fast` 已經讀過的位置（或剛好是目前這格），不會蓋到後面還沒讀的字元。跟 LC27、LC151 快慢指標能原地操作是同一個原因。

**B1 和 B2 的比較**:
- 兩者結果完全相同
- B1「先比再移」：邏輯跟 stack 的 push / pop 一一對應，比較好理解，也不會寫入之後才發現要消掉
- B2「先移再比」：每一輪一定寫入一次，比較的是陣列裡相鄰的兩格，程式碼看起來比較對稱

---

## 3. 複雜度分析 (Complexity Analysis)

令 $n$ = `s.length`。

| 解法 | 時間複雜度 | 額外空間 | 說明 |
|---|---|---|---|
| A. `string` 當 stack | $O(n)$ | $O(n)$ | 空間就是回傳的字串本身，通常不另外計算 |
| B. 原地快慢雙指標 | $O(n)$ | $O(1)$ | 直接在 `s` 上操作；`s` 是 by value 傳入的複本，可以放心修改 |
| C. 兩個 `stack<char>` | $O(n)$ | $O(n)$ | 兩個 stack 加上結果字串，還要多跑兩個迴圈反轉 |

每個字元最多被 push 一次、pop 一次，所以三種寫法都是線性時間。

---

## 4. 易錯點與盲點總結 (Key Takeaways)

1. **先想清楚什麼情況要 pop，其餘一律 push**: 第一版把 push 寫在 `if (!st.empty())` 裡面，stack 一開始是空的，永遠 push 不進去。
2. **短路求值保護 `top()` / `back()`**: `!st.empty() && st.top() == c`，空的時候不會讀頂端。
3. **`std::stack` 取出的順序是反的**: 要組成字串得再反轉一次；用 `string` 當 stack 就沒有這個問題。
4. **`string` 本身就能當 stack**: `push_back`、`back`、`pop_back`、`empty`，處理字串題時常常比 `std::stack<char>` 方便。
5. **stack 會自動處理連鎖消除**: 消掉一對之後，頂端變成更早的字元，自然會跟下一個字元比較，不需要另外重掃。
6. **原地雙指標的 stack 是 `s[0..slow-1]`**: `slow--` 就是 pop，被 pop 的字元不用清掉，`slow` 之後的內容都不算數。
7. **原地操作要記得 `resize`**: 最後 `s.resize(slow)` 截掉後半段的舊資料。
8. **原地覆蓋安全的條件是 `slow <= fast`**: 寫入的位置永遠是已經讀過的位置。

---

## 5. 程式碼實作 (C++)

### 解法 A：`string` 當 stack（推薦）

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        string res;                                  // 直接當 stack 用
        for (char c : s) {
            if (!res.empty() && res.back() == c) {
                res.pop_back();                      // 跟頂端相同 → 消掉
            } else {
                res.push_back(c);                    // 否則放到頂端
            }
        }
        return res;
    }
};
```

### 解法 B1：原地快慢雙指標（先比再移）

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        int slow = 0;                                // s[0..slow-1] 就是 stack
        for (int fast = 0; fast < (int)s.size(); fast++) {
            if (slow > 0 && s[slow - 1] == s[fast]) {
                slow--;                              // 跟頂端相同 → pop
            } else {
                s[slow++] = s[fast];                 // 否則 push
            }
        }
        s.resize(slow);                              // 截掉 slow 之後不算數的部分
        return s;
    }
};
```

### 解法 B2：原地快慢雙指標（先移再比）

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        int slow = 0;
        for (int fast = 0; fast < (int)s.size(); fast++) {
            s[slow] = s[fast];                       // 先放到 stack 頂端的下一格
            if (slow > 0 && s[slow] == s[slow - 1]) {
                slow--;                              // 跟前一個相同 → 兩個一起消掉
            } else {
                slow++;                              // 確認放入
            }
        }
        s.resize(slow);
        return s;
    }
};
```

### 解法 C：兩個 `stack<char>`（修正後的第一版）

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        stack<char> st;
        stack<char> tmp;
        string res;
        int n = s.size();

        for (int i = 0; i < n; i++) {
            if (!st.empty() && st.top() == s[i]) {
                st.pop();                            // 跟頂端相同 → 消掉
            } else {
                st.push(s[i]);                       // stack 是空的，或頂端不同，都要 push
            }
        }
        n = st.size();
        for (int i = 0; i < n; i++) {                // 倒到 tmp，順序反轉回來
            tmp.push(st.top());
            st.pop();
        }
        for (int i = 0; i < n; i++) {                // 從 tmp 依序取出，組成結果
            res += tmp.top();
            tmp.pop();
        }
        return res;
    }
};
```
