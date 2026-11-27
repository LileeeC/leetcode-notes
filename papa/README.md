# mark：關鍵字區塊標記工具

## 用途

依照「關鍵字檔」裡的關鍵字，找出「主要文件」中符合的區塊，並在這些區塊的每一行開頭加上 `*`，方便快速辨識。

---

## 編譯

需要支援 C++17 的編譯器，例如 g++：

```
g++ -std=c++17 -o mark main.cpp
```

在 Windows 上會產生 `mark.exe`。

---

## 使用方式

```
mark.exe                         讀取目前資料夾的 main.txt 和 key.txt
mark.exe 主要文件                讀取指定的主要文件，關鍵字檔用 key.txt
mark.exe 主要文件 關鍵字檔       讀取指定的兩個檔案
```

在 PowerShell 執行時，前面要加 `.\`，例如：

```
.\mark.exe main.txt key.txt
```

檔名可以是相對路徑或完整路徑。相對路徑是從「執行指令時所在的資料夾」算起。

---

## 輸入檔格式

兩個檔案都是純文字檔，請存成 **UTF-8** 編碼（有沒有 BOM 都可以）。Windows（`\r\n`）和 Linux / macOS（`\n`）的換行格式都支援。

### 主要文件

由「區塊」反覆組成，每個區塊包含：
- **標題行**：開頭**不是** `+` 的一行
- **內容行**：標題行底下零到多行，開頭**是** `+` 的行

```
ABCDrtyuio9876rdchvcx      ← 標題行
+lkjhgfc                   ← 內容行
+ASDW@#$Thjko              ← 內容行
UYGFuytrdfg678             ← 標題行
+8765edfgjkKUYTD           ← 內容行
ABCDABCD                   ← 標題行（沒有內容行）
```

### 關鍵字檔

- 每行一個關鍵字
- 關鍵字**只能由大寫英文字母 `A`–`Z` 組成**
- 空行會被略過
- 含有小寫字母、數字、空白或符號的行會被略過，並顯示警告

```
ABCD
DCBA
```

---

## 標記規則

1. 只拿**標題行**來比對，內容行不參與比對
2. 標題行**以任一關鍵字開頭**就算符合，例如 `ABCDrtyuio` 符合關鍵字 `ABCD`
   - 關鍵字出現在行的中間不算，例如 `xxABCD` 不符合 `ABCD`
   - 大小寫要完全相同
3. 符合時，該標題行和它底下所有內容行的開頭都會加上 `*`
4. 一行最多只加一個 `*`，即使符合多個關鍵字也一樣
5. 主要文件最前面如果是沒有標題行的內容行，這些行不會被標記
6. 主要文件中的空行會原樣輸出，不會被標記

---

## 輸出

- **標準輸出 (stdout)**：標記後的主要文件，行的順序和內容都跟原檔相同，只差在符合的行前面多了 `*`
- **標準錯誤 (stderr)**：讀取統計和警告訊息，例如：
  ```
  main: 8 lines, key: 2 valid keys
  Warning: invalid key skipped: [abcd]
  ```

stderr 的訊息只會顯示在畫面上，把輸出存成檔案時不會被寫進去。

### 把結果存成檔案

Windows PowerShell 5.1 請用：

```
.\mark.exe main.txt key.txt | Out-File -Encoding utf8 output.txt
```

不要直接用 `> output.txt`，那樣會存成 UTF-16 編碼。

Linux / macOS 或 PowerShell 7 以上可以直接用：

```
./mark main.txt key.txt > output.txt
```

---

## 範例

**main.txt**

```
ABCDrtyuio9876rdchvcx
+lkjhgfc
+ASDW@#$Thjko
UYGFuytrdfg678
+8765edfgjkKUYTD
ABCDABCD
DCBAliuyt567
+kjhgdr6&*()
```

**key.txt**

```
ABCD
DCBA
```

**執行**

```
.\mark.exe main.txt key.txt
```

**輸出**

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

## 錯誤訊息與排解

| 訊息 | 原因 | 處理方式 |
|---|---|---|
| `Cannot open file: xxx` | 找不到檔案，或沒有讀取權限 | 確認檔名拼字，以及目前所在的資料夾；也可以改用完整路徑。程式會以結束碼 1 結束 |
| `Warning: invalid key skipped: [xxx]` | 關鍵字含有大寫字母以外的字元 | 修正關鍵字檔的那一行；其他合法的關鍵字仍會正常使用 |
| 輸出完全沒有被標記 | 關鍵字和標題行的大小寫不同，或關鍵字檔沒有任何合法關鍵字 | 檢查 stderr 顯示的 `valid keys` 數量是否為 0 |
| 輸出看起來是亂碼，或第一行一直匹配不到 | 輸入檔不是 UTF-8（例如用 PowerShell 的 `>` 產生的 UTF-16 檔案） | 用文字編輯器把檔案另存成 UTF-8 |
