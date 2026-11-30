# LeetCode 225. Implement Stack using Queues

- **難度**: Easy
- **標籤**: Stack、Queue、Design
- **刷題日期**: 2026-11-30
- **複習狀態**: ⬜ 待複習（建議 D+1 / D+7 / D+30 回顧「轉到後面」的兩行寫法，以及跟 LC232 的差別）
- **相關題目**: LC232（用 stack 實作 queue，本題的反向版本）

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)

**題意**: 只用兩個 queue，實作一個後進先出 (LIFO) 的 stack，支援以下操作：

| 函式 | 要做的事 |
|---|---|
| `void push(int x)` | 把 `x` 放到 stack 的**頂端** |
| `int pop()` | 移除 stack **頂端**的元素，並回傳它 |
| `int top()` | 回傳 stack **頂端**的元素，但不移除 |
| `bool empty()` | stack 是空的就回傳 `true` |

**操作限制**: 只能用 queue 的標準操作：從後面放 (`push`)、從前面看或拿 (`front` / `pop`)、`size`、`empty`。`std::queue` 雖然有 `back()`，但不在題目允許的範圍內。

**範例**:

```
["MyStack", "push", "push", "top", "pop", "empty"]
[[], [1], [2], [], [], []]
→ [null, null, null, 2, 2, false]
```

**限制條件 (Constraints)**:
- `1 <= x <= 9`
- 最多呼叫 100 次
- 所有 `pop` 和 `top` 的呼叫都合法：不用處理空 stack 的情況

**Follow-up**: 能不能只用**一個** queue 完成？可以，見 2.4。

**特殊狀況 (Edge Cases)**:
- 第一次 `push`：queue 原本是空的，搬 0 個元素（一個 queue 的版本是轉 0 次），程式要能正確處理
- `push` 和 `pop` 交錯：每次 `push` 完都要維持「front 就是頂端」的順序
- 全部取完後再 `push`：要能正常重新開始

---

## 2. 思路演進 (Intuition & Thought Process)

### 2.1 為什麼不能照搬 LC232 的做法
- LC232 用兩個 stack 做 queue：stack 倒進另一個 stack，**順序會反轉**，反轉兩次就變回 FIFO
- 這題反過來：queue 倒進另一個 queue，**順序不會改變**，所以倒來倒去都沒辦法把 FIFO 變成 LIFO
- 需要換個想法：**每次 `push` 都重新排列**，讓最新的元素排到 queue 的最前面

### 2.2 基本動作：「轉到後面」
queue 只能從前面拿、從後面放，所以把最前面的元素移到最後面只需要兩行：

```cpp
q.push(q.front());   // 把最前面的值複製一份放到最後面
q.pop();             // 再把原本最前面的那個移除
```

### 2.3 解法 A：兩個 queue（`push` 時重新排列）
**想法**: 讓 `main` 永遠維持「front 就是 stack 頂端」，`tmp` 只當暫存。

`push(x)` 的步驟：
1. 把 `x` 放進空的 `tmp`，這時 `x` 是 `tmp` 的 front
2. 把 `main` 的元素全部依序搬到 `tmp` 後面
3. `swap(main, tmp)`：`main` 變成排好的新 queue，`tmp` 變回空的

**推演**: 原本 `main = [3, 2, 1]`（左邊是 front），`push(4)`：

| 步驟 | `main` | `tmp` |
|---|---|---|
| `tmp.push(4)` | `[3, 2, 1]` | `[4]` |
| 搬 3 | `[2, 1]` | `[4, 3]` |
| 搬 2 | `[1]` | `[4, 3, 2]` |
| 搬 1 | `[]` | `[4, 3, 2, 1]` |
| `swap(main, tmp)` | `[4, 3, 2, 1]` | `[]` |

`pop`、`top` 直接對 `main.front()` 操作即可。

**為什麼要 `swap`**: 不交換的話，下次 `push` 要反過來從 `tmp` 搬到 `main`，程式得判斷資料目前在哪一個 queue。交換之後資料永遠在 `main`，邏輯比較單純。`std::queue` 的 `swap` 只交換內部的指標，不會複製元素，是 $O(1)$。

### 2.4 解法 B：一個 queue（原地轉）
**想法**: 跟解法 A 一樣讓新元素排到最前面，只是不借用另一個 queue，而是把它前面的 $n - 1$ 個元素轉到後面。

**推演**: 原本 `q = [3, 2, 1]`，`push(4)`：

| 步驟 | `q` |
|---|---|
| `q.push(4)` | `[3, 2, 1, 4]` |
| 轉 1 次：3 移到後面 | `[2, 1, 4, 3]` |
| 轉 2 次：2 移到後面 | `[1, 4, 3, 2]` |
| 轉 3 次：1 移到後面 | `[4, 3, 2, 1]` |

**`n` 要先存起來**: 先寫 `int n = q.size();` 再跑迴圈，意思比較清楚，也避免直接寫 `q.size() - 1` 時遇到 `size_t` 是 unsigned 的問題。

**解法 A 和 B 的本質相同**: 都是「`push` 時讓新元素排到最前面」，差別只在重新排列時有沒有借用第二個 queue。

### 2.5 另一種方向：`push` 快、`pop` 慢（補充，未提交）
- `push` 直接放到尾端，所以 stack 頂端是 queue 的**最後一個**
- `pop` 時把前面 $n - 1$ 個搬到另一個 queue（或轉到後面），剩下的最後一個就是頂端，取出後再 `swap`
- `top` 不能用 `back()`，可以「`pop` 出來再 `push` 回去」，或是另外存一個變數記錄最後一次 `push` 的值

```cpp
int pop() {
    while (q1.size() > 1) {     // 前面 n - 1 個先搬到 q2
        q2.push(q1.front());
        q1.pop();
    }
    int x = q1.front();         // 剩下的最後一個就是 stack 頂端
    q1.pop();
    swap(q1, q2);
    return x;
}
```

**推演**: `q1 = [1, 2, 3]`，`pop()`：搬 1、搬 2 → `q1 = [3]`、`q2 = [1, 2]` → 取出 3 → `swap` 後 `q1 = [1, 2]`。

---

## 3. 複雜度分析 (Complexity Analysis)

令 $n$ 為 stack 中的元素個數。

| 操作 | 解法 A（兩個 queue） | 解法 B（一個 queue） | 補充：`pop` 慢的方向 |
|---|---|---|---|
| `push` | $O(n)$ | $O(n)$ | $O(1)$ |
| `pop` | $O(1)$ | $O(1)$ | $O(n)$ |
| `top` | $O(1)$ | $O(1)$ | $O(n)$ |
| `empty` | $O(1)$ | $O(1)$ | $O(1)$ |
| 空間 | $O(n)$ | $O(n)$ | $O(n)$ |

**選擇依據**: 讀取（`pop` / `top`）比較多就讓 `push` 慢；寫入比較多就讓 `pop` 慢。

**跟 LC232 的關鍵差別：這題沒有攤銷 $O(1)$**:
- LC232 的元素搬到 `stOut` 之後順序就對了，接下來可以一直取，每個元素只會被搬一次，所以是攤銷 $O(1)$
- 這題每次 `push`（或每次 `pop`）都要把所有元素重新排一次，同一個元素會被搬很多次，所以慢的那個操作**每次**都是 $O(n)$，$n$ 次操作最差是 $O(n^2)$

---

## 4. 易錯點與盲點總結 (Key Takeaways)

1. **queue 倒進 queue 順序不變**: 這是本題跟 LC232 最大的差別，不能照搬「倒兩次」的做法。
2. **「轉到後面」只要兩行**: `q.push(q.front()); q.pop();`，先複製到後面，再移除前面。
3. **一個 queue 的版本轉 $n - 1$ 次**: 新元素本身不用轉；轉 $n$ 次會讓整個 queue 轉一圈回到原狀，新元素又跑回最後面。
4. **兩個 queue 的版本搬的是「舊的全部」**: 先把 `x` 放進空的 `tmp`，再把 `main` 原本的 $n$ 個元素全部搬過去，這裡的 $n$ 是搬之前 `main` 的大小。
5. **`swap` 讓資料永遠在同一個 queue**: 不用判斷資料在哪邊，而且 `std::queue` 的 `swap` 是 $O(1)$。
6. **`top` 不能用 `back()`**: 題目只允許 queue 的標準操作。
7. **`pop` 呼叫 `top` 避免重複程式碼**: 跟 LC232 的 `pop` 呼叫 `peek` 是同一個習慣。
8. **這題沒有攤銷 $O(1)$**: 面試時被問複雜度，要能說明為什麼 LC232 有、這題沒有。

---

## 5. 程式碼實作 (C++)

### 解法 A：兩個 queue（`push` 時重新排列）

```cpp
class MyStack {
private:
    queue<int> data;   // front 就是 stack 頂端
    queue<int> tmp;    // 暫存用，push 結束後一定是空的
public:
    MyStack() {

    }

    void push(int x) {
        tmp.push(x);                    // 新元素先進空的 tmp，排在最前面
        int n = data.size();
        for(int i = 0; i < n; i++){     // 舊元素依序接在後面
            tmp.push(data.front());
            data.pop();
        }
        swap(data, tmp);                // data 變成新的順序，tmp 變回空的
    }

    int pop() {
        int x = top();
        data.pop();
        return x;
    }

    int top() {
        return data.front();
    }

    bool empty() {
        return data.empty();
    }
};
```

### 解法 B：一個 queue（原地轉）

```cpp
class MyStack {
private: 
        queue<int> q;   // front 就是 stack 頂端
public:
    MyStack() {

    }

    void push(int x) {
        q.push(x);
        int n = q.size();
        for(int i = 0; i < n-1; i++){   // 把 x 前面的 n - 1 個元素轉到後面
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        int x = top();
        q.pop();
        return x;
    }

    int top() {
        return q.front();
    }

    bool empty() {
        return q.empty();
    }
};
```
