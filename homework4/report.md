# 41443152

# 稀疏矩陣抽象資料型實作-雙向環狀鏈結串列(Sparse Matrix with Circular Linked List)
## 解題說明

### 問題描述
  本提要求使用C++實作一個 Matrix 類別，以含共同標頭節點(header node)的雙向環狀鏈結串列(同時串接列優先 right 與行優先 down )來表示與運算稀疏矩陣。外部輸入格式為先輸入總列數、總行數與非零項個數，再逐筆輸入非零三元組(row,col,value)。
  
  題目要求：
  
  1.輸入與輸出運算子多載(operator>>、operator<<)。
  
  2.複製建構子(Copy Constructor)、指派運算子(Assignment Operator)與解構子(Destructor)。
  
  3.矩陣加法(operator+)、減法(operator-)與乘法(operator*)。
  
  4.矩陣轉置(Transpose())。

### 解題策略
  1.節點與雙向環狀串列結構(MatrixNode、Matrix)：
  
  - 每個節點包含row、col、value以及兩個指標right(列優先)、down(行優先)。
    
  - Matrix 建立一個共用標頭節點 head ，以 head->row 儲存總列數 、 head->col 儲存總行數 、 head->value 儲存非零項個數。初始時head->right與head->down皆指向自己形成空環。
  
  - 新增非零元素時，透過Insert(r,c,v)同時維持right與down兩條環狀串列的順序。
  
  2.多項式加減乘與求值：

  - 數值為 0 的項不存入串列，避免浪費空間。

  - 加法與減法共用 AddSub(b, sign)（sign = 1 為加法、sign = -1 為減法），利用雙指標同步掃描兩個已按 (row, col) 排序的 right 環狀串列；同位置時相加或相減（若結果為 0 則自動略過）。
    
  - 乘法先檢查維度是否相容（A 的行數等於 B 的列數），接著逐一抓出 A 的同一列區段（沿 right）與 B 的同一行區段（沿 down），用雙指標比對索引計算內積，非零結果再插入新矩陣。。

  - Transpose() 走訪所有非零節點，將 (row, col) 對調為 (col, row) 後插入新矩陣。。
  
## 程式實作
```cpp
#include <iostream>
using namespace std;

// 節點：right 串成列環狀串列，down 串成行環狀串列
struct MatrixNode {
    int row, col, value;
    MatrixNode *right, *down;
    MatrixNode(int r = 0, int c = 0, int v = 0) {
        row = r; col = c; value = v;
        right = this; down = this;
    }
};

class Matrix {
private:
    MatrixNode* head; // 共用標頭：row=總列數, col=總行數, value=非零項數

    void Clear() {
        MatrixNode* cur = head->right;
        while (cur != head) {
            MatrixNode* next = cur->right;
            delete cur;
            cur = next;
        }
        head->right = head;
        head->down = head;
        head->value = 0;
    }

    // 依 (row, col) 順序接進 right 與 down 兩個環狀串列
    void Insert(int r, int c, int v) {
        if (v == 0) return;
        MatrixNode* node = new MatrixNode(r, c, v);

        // 接 right（列優先）
        MatrixNode* rp = head;
        while (rp->right != head &&
               (rp->right->row < r || (rp->right->row == r && rp->right->col < c))) {
            rp = rp->right;
        }
        node->right = rp->right;
        rp->right = node;

        // 接 down（行優先）
        MatrixNode* cp = head;
        while (cp->down != head &&
               (cp->down->col < c || (cp->down->col == c && cp->down->row < r))) {
            cp = cp->down;
        }
        node->down = cp->down;
        cp->down = node;

        head->value++;
    }

    // 共用加減法：sign = 1 為加法，sign = -1 為減法
    Matrix AddSub(const Matrix& b, int sign) const {
        if (head->row != b.head->row || head->col != b.head->col) {
            cout << "[錯誤] 維度不合，無法運算\n";
            return Matrix(0, 0);
        }
        Matrix ans(head->row, head->col);
        MatrixNode* pa = head->right;
        MatrixNode* pb = b.head->right;

        while (pa != head && pb != b.head) {
            if (pa->row < pb->row || (pa->row == pb->row && pa->col < pb->col)) {
                ans.Insert(pa->row, pa->col, pa->value);
                pa = pa->right;
            } else if (pb->row < pa->row || (pb->row == pa->row && pb->col < pa->col)) {
                ans.Insert(pb->row, pb->col, sign * pb->value);
                pb = pb->right;
            } else {
                ans.Insert(pa->row, pa->col, pa->value + sign * pb->value);
                pa = pa->right;
                pb = pb->right;
            }
        }
        while (pa != head) { ans.Insert(pa->row, pa->col, pa->value); pa = pa->right; }
        while (pb != b.head) { ans.Insert(pb->row, pb->col, sign * pb->value); pb = pb->right; }
        return ans;
    }

public:
    Matrix(int r = 0, int c = 0) { head = new MatrixNode(r, c, 0); }

    // (c) Copy Constructor
    Matrix(const Matrix& a) {
        head = new MatrixNode(a.head->row, a.head->col, 0);
        for (MatrixNode* cur = a.head->right; cur != a.head; cur = cur->right)
            Insert(cur->row, cur->col, cur->value);
    }

    // (d) Assignment Operator
    Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        Clear();
        head->row = a.head->row;
        head->col = a.head->col;
        for (MatrixNode* cur = a.head->right; cur != a.head; cur = cur->right)
            Insert(cur->row, cur->col, cur->value);
        return *this;
    }

    // (e) Destructor
    ~Matrix() { Clear(); delete head; }

    // (a) 讓使用者輸入：總列數 總行數 非零個數，再依序輸入 (row, col, value)
    friend istream& operator>>(istream& is, Matrix& m) {
        int r, c, terms;
        cout << "請輸入 總列數 總行數 非零項個數：";
        if (!(is >> r >> c >> terms)) return is;
        m.Clear();
        m.head->row = r;
        m.head->col = c;
        for (int i = 0; i < terms; i++) {
            int tr, tc, tv;
            cout << "第 " << i + 1 << " 筆 (row col value)：";
            is >> tr >> tc >> tv;
            if (tr >= 0 && tr < r && tc >= 0 && tc < c)
                m.Insert(tr, tc, tv);
        }
        return is;
    }

    // (b) 依列優先印出非零項
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        os << m.head->row << " x " << m.head->col << " (非零數: " << m.head->value << ")\n";
        for (MatrixNode* cur = m.head->right; cur != m.head; cur = cur->right)
            os << "(" << cur->row << ", " << cur->col << ", " << cur->value << ")\n";
        return os;
    }

    // (f), (g)
    Matrix operator+(const Matrix& b) const { return AddSub(b, 1); }
    Matrix operator-(const Matrix& b) const { return AddSub(b, -1); }

    // (h) 乘法：A 的每一列配 B 的每一行算內積
    Matrix operator*(const Matrix& b) const {
        if (head->col != b.head->row) {
            cout << "[錯誤] A 的行數必須等於 B 的列數\n";
            return Matrix(0, 0);
        }
        Matrix ans(head->row, b.head->col);
        for (MatrixNode* ar = head->right; ar != head; ) {
            int r = ar->row;
            MatrixNode* arEnd = ar;
            while (arEnd != head && arEnd->row == r) arEnd = arEnd->right;

            for (MatrixNode* bc = b.head->down; bc != b.head; ) {
                int c = bc->col;
                MatrixNode* bcEnd = bc;
                while (bcEnd != b.head && bcEnd->col == c) bcEnd = bcEnd->down;

                int sum = 0;
                MatrixNode *pa = ar, *pb = bc;
                while (pa != arEnd && pb != bcEnd) {
                    if (pa->col < pb->row) pa = pa->right;
                    else if (pb->row < pa->col) pb = pb->down;
                    else { sum += pa->value * pb->value; pa = pa->right; pb = pb->down; }
                }
                ans.Insert(r, c, sum);
                bc = bcEnd;
            }
            ar = arEnd;
        }
        return ans;
    }

    // (i) 轉置：行列互換
    Matrix Transpose() const {
        Matrix ans(head->col, head->row);
        for (MatrixNode* cur = head->right; cur != head; cur = cur->right)
            ans.Insert(cur->col, cur->row, cur->value);
        return ans;
    }
};

int main() {
    Matrix A, B;
    cout << "=== 輸入矩陣 A ===\n";
    cin >> A;
    cout << "\n=== 輸入矩陣 B ===\n";
    cin >> B;

    cout << "\n--- 矩陣 A ---\n" << A;
    cout << "\n--- 矩陣 B ---\n" << B;
    cout << "\n--- A + B ---\n" << (A + B);
    cout << "\n--- A - B ---\n" << (A - B);
    cout << "\n--- A * B ---\n" << (A * B);
    cout << "\n--- A 轉置 ---\n" << A.Transpose();

    Matrix C(A); // 複製建構子
    Matrix D;
    D = B;       // 指派運算子
    cout << "\n--- 複製 A ---\n" << C;
    cout << "\n--- 指派 B ---\n" << D;
    return 0;
}
```
## 效能分析

### 時間複雜度
設 $t_A, t_B$ 分別代表兩個稀疏矩陣的非零項數量：
- 輸出 (operator<<) 與解構子 (~Matrix)：$O(t)$，只需沿 right 環狀串列走訪一圈。
- 輸入 (operator>>)、複製建構子、指派運算子：由於每次 Insert() 都會從 head 搜尋正確插入位置以同時維護 right 與 down 順序，最壞時間為 $O(t^2)$。
- 加法與減法 (operator+ / operator-)：雙指標合併過程本身為 $O(t_A + t_B)$，加上每次 Insert() 維持雙向順序，最壞為 $O((t_A + t_B)^2)$。
- 乘法 (operator*)：需比對 A 的每一列區段與 B 的每一行區段，最壞情況為 $O(t_A \cdot t_B)$（含插入重建串列成本）。
- 轉置 (Transpose())：走訪所有非零項並交換 (row, col) 後重新插入，最壞為 $O(t^2)$。
### 空間複雜度
- 內部儲存：$O(t)$，只儲存非零元素與 1 個共用標頭節點，相較於為每一列與每一行建立表頭陣列（hdnode array）的表示法更省記憶體。
- 加減乘與轉置輔助空間：$O(t_A + t_B)$ 或 $O(t_A \cdot t_B)$，視運算結果的非零項數量而定。

## 測試與驗證

=== 輸入矩陣 A ===
請輸入 總列數 總行數 非零項個數：3 3 3
第 1 筆 (row col value)：0 0 2
第 2 筆 (row col value)：1 1 3
第 3 筆 (row col value)：2 2 4

=== 輸入矩陣 B ===
請輸入 總列數 總行數 非零項個數：3 3 3
第 1 筆 (row col value)：0 0 1
第 2 筆 (row col value)：1 2 5
第 3 筆 (row col value)：2 2 -4

--- 矩陣 A ---
3 x 3 (非零數: 3)
(0, 0, 2)
(1, 1, 3)
(2, 2, 4)

--- 矩陣 B ---
3 x 3 (非零數: 3)
(0, 0, 1)
(1, 2, 5)
(2, 2, -4)

--- A + B ---
3 x 3 (非零數: 3)
(0, 0, 3)
(1, 1, 3)
(1, 2, 5)

--- A - B ---
3 x 3 (非零數: 4)
(0, 0, 1)
(1, 1, 3)
(1, 2, -5)
(2, 2, 8)

--- A * B ---
3 x 3 (非零數: 3)
(0, 0, 2)
(1, 2, 15)
(2, 2, -16)

--- A 轉置 ---
3 x 3 (非零數: 3)
(0, 0, 2)
(1, 1, 3)
(2, 2, 4)

--- 複製 A ---
3 x 3 (非零數: 3)
(0, 0, 2)
(1, 1, 3)
(2, 2, 4)

--- 指派 B ---
3 x 3 (非零數: 3)
(0, 0, 1)
(1, 2, 5)
(2, 2, -4)

## 申論及開發報告

1.使用到含首節點環狀鏈結串列：多項式在輸入前無法預估項數大小，且加減乘運算時常需要合併同類項或插入新項，若用固定長度陣列會浪費空間或溢位，若用動態陣列又要搬移元素。使用含 header 節點（exp = -1）的環狀鏈結串列，不僅能統一空串列與非空串列的處理，在比對指數合併時也能直接用 header 當作終點判斷，寫起來比較直覺。

2.遇到的問題：在實作 Polynomial 與 Chain 類別、搭配樣板（template）與 ChainIterator 走訪節點時，一開始寫法太複雜或類別宣告順序沒排好，甚至在建置時遇到編譯器內部錯誤（Segmentation fault）或型別／樣板宣告錯誤，導致程式無法順利編譯完成。

3.解決方法：將 ChainNode、Chain、ChainIterator、Polynomial 依序整理清楚，把不需要的複雜語法簡化，並確認樣板型別與運算子多載的寫法一致，讓程式能夠順利建置並完成輸入輸出、複製、指派、加減乘與代入求值等功能。
