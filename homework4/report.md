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
#include <cmath>
using namespace std;

template <class T> class ChainNode;
template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;

template <class T>
class ChainNode {
public:
    T coef;
    int exp;
    ChainNode<T>* link;

    ChainNode(T c = T(), int e = 0, ChainNode<T>* next = nullptr) {
        coef = c;
        exp = e;
        link = next;
    }
};

template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;
    ChainNode<T>* header;

    Chain() {
        header = new ChainNode<T>(T(), -1, nullptr);
        header->link = header;
    }

    ~Chain() {
        clear();
        delete header;
    }

    void clear() {
        ChainNode<T>* p = header->link;
        while (p != header) {
            ChainNode<T>* next = p->link;
            delete p;
            p = next;
        }
        header->link = header;
    }

    void insertBack(T c, int e) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        ChainNode<T>* node = new ChainNode<T>(c, e, header);
        last->link = node;
    }

    iterator Begin() const;
    iterator End() const;
};

template <class T>
class ChainIterator {
private:
    ChainNode<T>* curr;

public:
    ChainIterator(ChainNode<T>* p = nullptr) {
        curr = p;
    }

    ChainNode<T>& operator*() const {
        return *curr;
    }

    ChainNode<T>* operator->() const {
        return curr;
    }

    ChainIterator<T>& operator++() {
        curr = curr->link;
        return *this;
    }

    ChainIterator<T> operator++(int) {
        ChainIterator<T> temp = *this;
        curr = curr->link;
        return temp;
    }

    bool operator==(const ChainIterator<T>& rhs) const {
        return curr == rhs.curr;
    }

    bool operator!=(const ChainIterator<T>& rhs) const {
        return curr != rhs.curr;
    }
};

template <class T>
typename Chain<T>::iterator Chain<T>::Begin() const {
    return iterator(header->link);
}

template <class T>
typename Chain<T>::iterator Chain<T>::End() const {
    return iterator(header);
}

template <class T>
class Polynomial {
private:
    Chain<T> poly;

    void addTerm(T c, int e) {
        if (c != 0) {
            poly.insertBack(c, e);
        }
    }

    void copyFrom(const Polynomial<T>& a) {
        poly.clear();
        poly.header->coef = T();
        poly.header->exp = -1;
        for (typename Chain<T>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            addTerm(it->coef, it->exp);
        }
    }

public:
    Polynomial() {
        poly.header->coef = T();
        poly.header->exp = -1;
    }

    Polynomial(const Polynomial<T>& a) {
        poly.header->coef = T();
        poly.header->exp = -1;
        copyFrom(a);
    }

    ~Polynomial() {
        poly.clear();
    }

    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            copyFrom(a);
        }
        return *this;
    }

    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> res;
        typename Chain<T>::iterator aIt = poly.Begin();
        typename Chain<T>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() || bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                res.addTerm(aIt->coef + bIt->coef, aIt->exp);
                ++aIt;
                ++bIt;
            } else if (aIt->exp > bIt->exp) {
                res.addTerm(aIt->coef, aIt->exp);
                ++aIt;
            } else {
                res.addTerm(bIt->coef, bIt->exp);
                ++bIt;
            }
        }
        return res;
    }

    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> res;
        typename Chain<T>::iterator aIt = poly.Begin();
        typename Chain<T>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() || bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                res.addTerm(aIt->coef - bIt->coef, aIt->exp);
                ++aIt;
                ++bIt;
            } else if (aIt->exp > bIt->exp) {
                res.addTerm(aIt->coef, aIt->exp);
                ++aIt;
            } else {
                res.addTerm(-(bIt->coef), bIt->exp);
                ++bIt;
            }
        }
        return res;
    }

    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> res;
        for (typename Chain<T>::iterator aIt = poly.Begin(); aIt != poly.End(); ++aIt) {
            Polynomial<T> temp;
            for (typename Chain<T>::iterator bIt = b.poly.Begin(); bIt != b.poly.End(); ++bIt) {
                temp.addTerm(aIt->coef * bIt->coef, aIt->exp + bIt->exp);
            }
            res = res + temp;
        }
        return res;
    }

    float Evaluate(float x) const {
        float sum = 0.0f;
        for (typename Chain<T>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            sum += static_cast<float>(it->coef) * pow(x, it->exp);
        }
        return sum;
    }

    void readFrom(istream& is) {
        poly.clear();
        poly.header->coef = T();
        poly.header->exp = -1;

        int n;
        if (!(is >> n)) return;
        for (int i = 0; i < n; i++) {
            T c;
            int e;
            is >> c >> e;
            addTerm(c, e);
        }
    }

    void writeTo(ostream& os) const {
        int count = 0;
        for (typename Chain<T>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            count++;
        }

        os << count;
        for (typename Chain<T>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
    }
};

template <class T>
istream& operator>>(istream& is, Polynomial<T>& x) {
    x.readFrom(is);
    return is;
}

template <class T>
ostream& operator<<(ostream& os, const Polynomial<T>& x) {
    x.writeTo(os);
    return os;
}

int main() {
    Chain<int> demo;
    demo.insertBack(10, 2);
    demo.insertBack(20, 1);
    Chain<int>::iterator xHere = demo.Begin();
    Chain<int>::iterator xEnd = demo.End();
    while (xHere != xEnd) {
        cout << xHere->coef << "^" << xHere->exp << " ";
        ++xHere;
    }
    cout << "\n";

    Polynomial<int> p1, p2;
    cout << "輸入 p1 (n c1 e1 c2 e2 ...): ";
    cin >> p1;
    cout << "輸入 p2 (n c1 e1 c2 e2 ...): ";
    cin >> p2;

    cout << "p1 = " << p1 << "\n";
    cout << "p2 = " << p2 << "\n";

    Polynomial<int> sum = p1 + p2;
    Polynomial<int> diff = p1 - p2;
    Polynomial<int> prod = p1 * p2;

    cout << "p1 + p2 = " << sum << "\n";
    cout << "p1 - p2 = " << diff << "\n";
    cout << "p1 * p2 = " << prod << "\n";

    float x;
    cout << "輸入 x 值計算 p1(x): ";
    cin >> x;
    cout << "p1(" << x << ") = " << p1.Evaluate(x) << "\n";

    Polynomial<int> pCopy(p1);
    Polynomial<int> pAssign;
    pAssign = p2;
    cout << "copy of p1 = " << pCopy << "\n";
    cout << "assigned p2 = " << pAssign << "\n";

    return 0;
}
```
## 效能分析

### 時間複雜度
- 加法與減法： $O(m+n)$ ，其中m與n分別代表兩個多項式的非零項數量。由於採用雙指標線性掃描合併，只需掃描兩個陣列一次。
- 乘法：若每次逐項相乘後都呼叫一次加法合併，最壞的情況為 $O(m^2n+mn^2)$ 。
- Eval運算： $O(n*log(exp))$ ，其中n為非零項數量，pow計算指數項需花費 $O(\log(exp))$ 的時間。
- 複製建構子、指派運算子、輸入/輸出：皆為 $O(n)$ ，需走訪多項式每個節點。

### 空間複雜度
- 內部儲存： $O(n)$ ，其中n為多項式的非零項個數。
- 加減乘輔助空間： $O(m+n)$ 或 $O(mn)$ ，視運算結果的非零項而定。

## 測試與驗證

<img width="344" height="206" alt="image" src="https://github.com/user-attachments/assets/69722d9e-9531-4dbd-9a2a-79e43758f5c2" />

## 申論及開發報告

1.使用到含首節點環狀鏈結串列：多項式在輸入前無法預估項數大小，且加減乘運算時常需要合併同類項或插入新項，若用固定長度陣列會浪費空間或溢位，若用動態陣列又要搬移元素。使用含 header 節點（exp = -1）的環狀鏈結串列，不僅能統一空串列與非空串列的處理，在比對指數合併時也能直接用 header 當作終點判斷，寫起來比較直覺。

2.遇到的問題：在實作 Polynomial 與 Chain 類別、搭配樣板（template）與 ChainIterator 走訪節點時，一開始寫法太複雜或類別宣告順序沒排好，甚至在建置時遇到編譯器內部錯誤（Segmentation fault）或型別／樣板宣告錯誤，導致程式無法順利編譯完成。

3.解決方法：將 ChainNode、Chain、ChainIterator、Polynomial 依序整理清楚，把不需要的複雜語法簡化，並確認樣板型別與運算子多載的寫法一致，讓程式能夠順利建置並完成輸入輸出、複製、指派、加減乘與代入求值等功能。
