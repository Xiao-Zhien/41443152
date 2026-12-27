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
