# LeetCode 232. Implement Queue using Stacks

- **難度**: Easy
- **標籤**: Stack、Queue、Design
- **刷題日期**: 2026-11-30
- **複習狀態**: ⬜ 待複習（建議 D+1 / D+7 / D+30 回顧「`stOut` 空了才搬」與攤銷分析）
- **相關題目**: LC225（用 queue 實作 stack）、LC155（Min Stack）

---

## 1. 題目理解與邊界條件 (Input / Output / Constraints)

**題意**: 只用兩個 stack，實作一個先進先出 (FIFO) 的 queue，支援以下操作：

| 函式 | 要做的事 |
|---|---|
| `void push(int x)` | 把 `x` 放到 queue 的**尾端** |
| `int pop()` | 移除 queue **最前面**的元素，並回傳它 |
| `int peek()` | 回傳 queue **最前面**的元素，但不移除 |
| `bool empty()` | queue 是空的就回傳 `true` |

**操作限制**: 只能用 stack 的標準操作，也就是放到頂端、看頂端、移除頂端、查大小、判斷是否為空。不能從底部取元素、不能用 index，也不能直接改用 `std::queue` 或 `std::deque`。

**輸入格式怎麼看**: 兩個陣列一一對應，第一個是「呼叫哪個函式」，第二個是「傳什麼參數」。

```
["MyQueue", "push", "push", "peek", "pop", "empty"]
[[], [1], [2], [], [], []]
→ [null, null, null, 1, 1, false]
```

| 呼叫 | 參數 | 輸出 | queue 狀態（左邊是前面） |
|---|---|---|---|
| `MyQueue` | `[]` | `null`（建構，沒有回傳值） | `[]` |
| `push` | `[1]` | `null`（`void`） | `[1]` |
| `push` | `[2]` | `null` | `[1, 2]` |
| `peek` | `[]` | `1` | `[1, 2]` |
| `pop` | `[]` | `1` | `[2]` |
| `empty` | `[]` | `false` | `[2]` |

LeetCode 背後實際執行的程式碼：

```cpp
MyQueue* obj = new MyQueue();
obj->push(1);
obj->push(2);
int param_3 = obj->peek();   // 1
int param_4 = obj->pop();    // 1
bool param_5 = obj->empty(); // false
```

**限制條件 (Constraints)**:
- `1 <= x <= 9`：數值很小，不用擔心溢位
- 最多呼叫 100 次：資料量小，這題重點是邏輯
- 所有 `pop` 和 `peek` 的呼叫都合法：**不用處理空 queue 的情況**

**特殊狀況 (Edge Cases)**:
- 沒呼叫過 `peek` 就直接 `pop`：資料都還在 `stIn`，`pop` 必須自己先搬資料
- `push` 和 `pop` 交錯：`stOut` 還有資料時，新 `push` 的元素不能搬過去，否則順序會錯
- 全部取完後再 `push`：兩個 stack 都空了，要能正常重新開始

---

## 2. 思路演進 (Intuition & Thought Process)

### 2.1 前置知識：stack 與 queue

**兩種資料結構的取出順序剛好相反**:
- **Queue（佇列）**: 先進先出 (FIFO, First In First Out)，像排隊，最先進來的最先離開
- **Stack（堆疊）**: 後進先出 (LIFO, Last In First Out)，像疊盤子，最後放上去的最先被拿走

**C++ `std::stack` 的操作（與 Java 對照）**:

| 操作 | C++ `std::stack` | Java `Stack` | 說明 |
|---|---|---|---|
| 放到頂端 | `st.push(x)` | `st.push(x)` | |
| 看頂端 | **`st.top()`** | `st.peek()` | 只看不移除 |
| 移除頂端 | `st.pop()` | `st.pop()` | **C++ 回傳 `void`**，Java 會回傳被移除的值 |
| 是否為空 | **`st.empty()`** | `st.isEmpty()` | |
| 元素個數 | `st.size()` | `st.size()` | |

**C++ `std::queue` 的操作**:

| 操作 | 寫法 | 說明 |
|---|---|---|
| 放到尾端 | `q.push(x)` | |
| 看最前面 | `q.front()` | stack 只有 `top`，`front` 是 queue 的用語 |
| 看最後面 | `q.back()` | |
| 移除最前面 | `q.pop()` | 一樣回傳 `void` |
| 是否為空 / 個數 | `q.empty()` / `q.size()` | |

**C++ 的 `pop()` 不會回傳值**: 要拿到值，必須先讀再移除

```cpp
int x = st.top();   // 先讀
st.pop();           // 再移除
```

**對空的 stack 呼叫 `top()` 或 `pop()` 是未定義行為 (UB)**: `std::stack` 不會幫你檢查，程式可能直接當掉，檢查是呼叫端的責任。

**容器配接器 (Container Adapter)**: `std::stack` 和 `std::queue` 本身不存資料，而是把底層容器（預設是 `std::deque`）包起來，只開放 stack 或 queue 的操作。

**建構函式與成員變數**:
- 建構函式 (Constructor) 名稱跟 class 相同、沒有回傳型別，在物件建立時自動執行一次，負責把物件設定成可以使用的初始狀態
- 兩個 stack 要宣告成 class 的**成員變數**。如果寫在建構函式裡，就變成區域變數，建構函式一結束就消失，其他函式也看不到
- 建立物件時，C++ 會自動呼叫成員變數的預設建構函式，`std::stack` 預設就是空的，所以這題的 `MyQueue()` 什麼都不用寫
- `int` 這類基本型別不會自動歸零，需要在建構函式裡初始化，例如 `MyQueue() : count(0) {}`；STL 容器則會自動初始化成空的

### 2.2 核心想法：反轉兩次就變回原本的順序
- 把元素依序放進一個 stack，取出的順序會反轉，變成 LIFO
- 再把它們倒進第二個 stack，順序又反轉一次，取出的順序就跟放進去時一樣，也就是 FIFO

### 2.3 輸入緩衝 ＋ 輸出緩衝
- **`stIn`（輸入緩衝）**: 所有 `push` 都放這裡
- **`stOut`（輸出緩衝）**: 所有 `pop` / `peek` 都從這裡拿
- **只有 `stOut` 空了，才把 `stIn` 整批倒進 `stOut`**
- `pop` 直接呼叫 `peek`，不用把搬資料的邏輯再寫一次

### 2.4 推演

stack 的寫法是「左邊是底、右邊是頂」：

| 操作 | `stIn` | `stOut` | 回傳 | 說明 |
|---|---|---|---|---|
| `push(1)` | `[1]` | `[]` | | |
| `push(2)` | `[1, 2]` | `[]` | | |
| `push(3)` | `[1, 2, 3]` | `[]` | | |
| `pop()` | `[]` | `[3, 2]` | `1` | `stOut` 是空的，依序搬 3、2、1，變成 `[3, 2, 1]`，取走頂端的 1 |
| `push(4)` | `[4]` | `[3, 2]` | | |
| `pop()` | `[4]` | `[3]` | `2` | `stOut` 不是空的，直接拿頂端；4 留在 `stIn` 等著 |

**最後一步如果不管 `stOut` 有沒有資料都去搬**: 4 會被放到 `stOut` 的頂端，變成 `[3, 2, 4]`，`pop()` 就會錯誤地回傳 4，但 queue 的前面應該是 2。

**規則**: `stOut` 裡的元素都比 `stIn` 裡的更早進來，所以 `stOut` 有東西時一定先拿 `stOut` 的。

### 2.5 第一版程式碼的問題
1. **用了 Java 的函式名稱**: `peek()`、`isEmpty()` 在 C++ 不存在，要改成 `top()`、`empty()`，否則編譯不過
2. **`pop()` 沒有先搬資料**: 如果之前沒呼叫過 `peek()`，`stOut` 是空的，直接 `top()` 會 UB。例如 `push(1) → push(2) → pop()` 就會出錯。修法是在 `pop()` 裡先呼叫 `peek()`
3. **`empty()` 可以直接回傳條件**: `return stIn.empty() && stOut.empty();`，`&&` 的結果本身就是 `bool`

---

## 3. 複雜度分析 (Complexity Analysis)

令 $n$ 為 queue 中的元素個數。

| 操作 | 最差情況 | 攤銷 (Amortized) | 說明 |
|---|---|---|---|
| `push` | $O(1)$ | $O(1)$ | 直接放進 `stIn` |
| `pop` | $O(n)$ | $O(1)$ | `stOut` 空時要搬 $n$ 個元素 |
| `peek` | $O(n)$ | $O(1)$ | 同上 |
| `empty` | $O(1)$ | $O(1)$ | |

**空間複雜度**: $O(n)$，每個元素在任何時刻只會存在其中一個 stack。

### 攤銷分析 (Amortized Analysis) 是什麼
- **定義**: 不看「單一次操作最慢多久」，而是看「一整串操作的總成本」，再平均分到每一次
- **聚合法 (Aggregate Method)**: 每個元素一生最多經歷 4 個 stack 操作：進 `stIn`、離開 `stIn`、進 `stOut`、離開 `stOut`。所以 $n$ 次操作總共最多 $4n$ 步，平均每次 $O(1)$
- **直覺**: 昂貴的搬運不可能一直發生，因為每個元素只會被搬一次。搬完之後，接下來的 `pop` 都很便宜
- **跟平均情況 (Average Case) 的差別**: 平均情況分析會假設輸入是隨機的；攤銷分析**不靠機率**，保證任何操作順序的總成本都不超過上限
- **另一個例子**: `vector::push_back` 滿了要擴容成兩倍並複製全部元素，那一次是 $O(n)$，但擴容很少發生，平均下來是攤銷 $O(1)$

**錯誤寫法的對比**: 如果每次 `pop` 都把 `stIn` 倒進 `stOut`、取完再倒回來，每次都是 $O(n)$，$n$ 次操作就變成 $O(n^2)$。「`stOut` 空了才搬、而且不倒回去」是攤銷 $O(1)$ 的關鍵。

---

## 4. 易錯點與盲點總結 (Key Takeaways)

1. **C++ 和 Java 的 stack 函式名稱不同**: C++ 是 `top()`、`empty()`；`peek()`、`isEmpty()` 是 Java 的。
2. **C++ 的 `pop()` 回傳 `void`**: 要先 `top()` 讀值，再 `pop()` 移除。
3. **對空 stack 呼叫 `top()` 是 UB**: `pop()` 一定要確保 `stOut` 有資料，最簡單的做法是直接呼叫 `peek()`。
4. **只有 `stOut` 空了才搬**: `stOut` 還有資料時就搬，新元素會蓋在舊元素上面，順序就錯了。
5. **搬完不要倒回去**: 倒回去會讓每次 `pop` 都是 $O(n)$。
6. **兩個 stack 要宣告成成員變數**: 寫在建構函式裡就變成區域變數，其他函式看不到。
7. **同名不同物**: `stOut.empty()` 是 `std::stack` 的函式，`MyQueue::empty()` 是自己寫的函式，只是剛好同名。
8. **用既有函式避免重複程式碼**: `pop()` 呼叫 `peek()`，搬資料的邏輯只寫一次。

### 面試延伸題
- **LC225 反過來用 queue 實作 stack**: 把一個 queue 倒進另一個 queue，順序不會改變，所以不能照搬這題的做法。常見解法是只用一個 queue，每次 `push` 完把前面 $n - 1$ 個元素轉到後面，`push` $O(n)$、`pop` $O(1)$
- **攤銷 $O(1)$ 怎麼證明**: 用上面的聚合法說明「每個元素最多 4 個操作」
- **能不能做到最差情況 $O(1)$**: 可以，每次操作只搬一小部分，但實作複雜很多
- **對空 queue 呼叫 `pop` 怎麼處理**: 丟出 `std::out_of_range`、回傳 `std::optional<int>`，或用 `assert`，視「空」是 bug 還是正常情況而定
- **擴充成通用 class**: 用 `template <typename T>`、支援 move（`push(T&&)`、`std::move`）、加上 `size()`
- **$O(1)$ 取最大值 / 最小值**: 每個元素存成 `(值, 該 stack 目前的最大值)`，queue 的最大值是兩個 stack 頂端最大值中較大的那個（連結 LC155、LC239）
- **多執行緒**: 用 `std::mutex` 加鎖；queue 是空的時候要等待資料，就加上 `std::condition_variable`；`peek` 和 `pop` 分兩次呼叫會有 race condition，通常改成一次完成的 `try_pop(T& out)`

---

## 5. 程式碼實作 (C++)

```cpp
class MyQueue {
private:
    stack<int> stIn;    // 輸入緩衝：push 都放這裡
    stack<int> stOut;   // 輸出緩衝：pop / peek 都從這裡拿

public:
    MyQueue() {
        // 兩個 stack 會自動初始化成空的，不用寫任何東西
    }

    void push(int x) {
        stIn.push(x);
    }

    int pop() {
        int x = peek();         // 確保 stOut 有資料，並取得最前面的元素
        stOut.pop();
        return x;
    }

    int peek() {
        if (stOut.empty()) {    // 只有輸出緩衝空了才搬
            while (!stIn.empty()) {
                stOut.push(stIn.top());
                stIn.pop();
            }
        }
        return stOut.top();
    }

    bool empty() {
        return stIn.empty() && stOut.empty();
    }
};

/**
 * Your MyQueue object will be instantiated and called as such:
 * MyQueue* obj = new MyQueue();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->peek();
 * bool param_4 = obj->empty();
 */
```
