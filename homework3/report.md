# 41443152

# 多項式抽象資料型實作-含首節點環狀鏈結串列(Polynomial ADT with Circular Linked List & Header Node)
## 解題說明

### 問題描述
  本提要求使用C++實作一個Polynomial類別，以含首節點(header Node)的環狀鏈結串列來表示與運算整數係數的單變數多項式，多項式的外部輸入與輸出格式固定為整數序列：
  
  $n,c_{1},e_{1},c_{2},e_{2}, ... ,c_{n},e_{n}$

  其中 $a_{i}$ 為非零的浮點數係數(float coefficient)， $a_{i}$ 為非負整數指數(non-negative integer exponent)
  
  題目要求：
  
  1.多項式相加(Add)：計算兩個多項式的和。
  
  2.代入求值(Eval)：給定數值x，計算多項式的結果。
  
  3.輸入與輸出運算子多載(>>與<<)：自訂格式進行多項式的輸入與輸出。
  
  4.動態記憶體管理(newTerm)：當陣列容量不足時，自動進行兩倍擴充(Capacity Doubling)。

### 解題策略
  1.內部資料結構設計：
  
  - 使用Term類別儲存單一項目係數(coef)與指數(exp)。
    
  - Polynomial類別內部維護動態陣列Term *termArry，並用terms記錄目前非零項數量、capacity記錄當前陣列大小。
  
  2.多項式相加演算法：

  - 使用雙指標i與j分別跑兩個多項式的termArray。

  - 比較兩者指數：

    a.若指數相同，將係數相加；若結果不為0，則存入結果多項式。

    b.其中一方指數較大，則優先將該項放入結果多項式。

  - 跑完結束，將剩下沒被處理完的項依序補入結果多項式。
  
  3.動態擴充機制：

  - 呼叫newTerm()新增項目時，若ters == capacity，則配置兩倍大的新陣列，將舊資料複製過去後釋放就記憶體，確保不會溢位。
    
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
- Add運算： $O(m+n)$ ，其中m與n分別代表兩個多項式的非零項數量。由於採用雙指標線性掃描合併，只需掃描兩個陣列一次。
- Eval運算： $O(n*log(exp))$ ，其中n為非零項數量，pow計算指數項需花費 $O(\log(exp))$ 的時間。
- newTerm運算：平攤時間複雜度(Amortized Time Complexity)為 $O(\1)$ ，因為使用容量加倍(Capacity Doubling)策略。

### 空間複雜度
- 內部儲存： $O(n)$ ，其中n為多項式的非零項個數。
- Add運算輔助空間： $O(m+n)$ ，用於建立結果多項式c的動態陣列空間。

## 測試與驗證

<img width="359" height="327" alt="螢幕擷取畫面 2026-11-04 124431" src="https://github.com/user-attachments/assets/77bddb3d-e332-4a18-9e48-ba5f312534bd" />

## 申論及開發報告

1.使用到動態陣列擴充：多項式在輸入前無法預估項數大小，若寫死固定長度會浪費記憶體或造成溢位。採用倍數擴充策略（Capacity Doubling）可以在空間利用率與複製時間之間達到最佳平衡。

2.遇到的問題：在封裝 Term 與 Polynomial 時，若將 Term 的成員 coef 與 exp 設為 private，當我在外部編寫 operator<< 輸出運算子試圖直接印出 p.termArray[i].coef 時，編譯器會報錯，說該私有成員無法存取。

3.解決方法：在 Polynomial 中撰寫公開的 Getter 函式，讓外部的輸出函數透過公開介面安全地取得資料，維持物件導向封裝性。
