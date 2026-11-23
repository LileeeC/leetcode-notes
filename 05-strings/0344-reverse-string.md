# [0344] 反轉字串 (Reverse String)

- **難度**：Easy
- **標籤**：`Two Pointers` `String`
- **刷題日期**：2026-11-23
- **複習狀態**：🟢 已掌握

---

## 題目說明
給定一個字元陣列 `s`，請使用 $O(1)$ 的額外空間原地（In-place）將輸入陣列反轉。

---

## 程式碼實作 (C++)

```cpp
class Solution {
public:
    void reverseString(vector<char>& s) {
        int l = s.size();
        for (int i = 0; i < l / 2; i++) {
            char tmp = s[i];
            s[i] = s[l - i - 1];
            s[l - i - 1] = tmp;
        }
    }
};
```