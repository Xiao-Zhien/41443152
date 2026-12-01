# 41443152

# 多項式抽象資料型實作-含首節點環狀鏈結串列(Polynomial ADT with Circular Linked List & Header Node)
## 解題說明

### 問題描述
  本提要求使用C++實作一個Polynomial類別，以含首節點(header Node)的環狀鏈結串列來表示與運算整數係數的單變數多項式，多項式的外部輸入與輸出格式固定為整數序列：
  
  $n,c_{1},e_{1},c_{2},e_{2}, ... ,c_{n},e_{n}$

  其中n為項數， $c_{i}$ 為第i項的整數係數， $e_{i}$ 為第i項的係數，且指數滿足嚴格遞減順序 $e_{1}>e_{2}>...>e_{n}$
  
  題目要求：
  
  1.輸入與輸出運算子多載(operator>>、operator<<)。
  
  2.複製建構子(Copy Constructor)、指派建構子(Assignment Operator)與解構子(Destructor)。
  
  3.多項式加法、減法與乘法。
  
  4.代入求值。

### 解題策略
  1.節點與環狀串列結構(ChainNode、Chain、ChaonIterator)：
  
  - 每個節點包含coef、exp、link三個資料成員。
    
  - Chain建立一個首節點，exp設為-1作為終止哨兵，初始時header->link指向自己形成空環，新增節點時接在尾端並指回header。
  
  - ChainIterator 提供 Begin()、End()、*、->、++、==、!= 介面，讓走訪環狀串列更直覺。
  
  2.多項式加減乘與求值：

  - 係數為 0 的項不存入串列，避免產生零項。

  - 加法與減法利用雙迭代器同步掃描兩個已按指數遞減排序的環狀串列，指數相同時係數相加或相減（相消為 0 則略過），指數較大者優先放入結果；遇到 header（exp = -1）時另一邊剩餘項會自然接續完成。
    
  - 乘法透過雙層迭代器逐項相乘（係數相乘、指數相加），再累加合併同類項。

  - Evaluate(float x) 走訪每一項計算 coef * pow(x, exp) 並加總回傳。
  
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

1.使用含 Header Node 的環狀鏈結串列：與動態陣列相比，環狀鏈結串列在插入節點時不需要整塊搬移陣列或倍增複製；加上 header 節點並將其 exp 設為 -1，能統一空串列與非空串列的邊界處理，在加減法比對指數時也可簡化終止判斷。

2.動態記憶體管理與深層拷貝：因為節點皆以 new 配置，在複製建構子與指派運算子中必須執行深層拷貝（Deep Copy），並於 operator= 中檢查自我指派（this != &a）與先清除舊節點，避免懸置指標或記憶體洩漏；解構子則負責釋放所有節點。

3.實作細節與編譯注意事項：題目原稿中 operator= 尾端誤植了 const，在 C++ 中賦值運算子會修改 *this，因此需移除尾端 const 才能正常修改自身內容；此外，在部分 MinGW/GCC 版本中，若在類別內混用多層 friend 樣板宣告，偶爾會觸發編譯器內部錯誤，改以公開介面與輔助函式配合外部 operator>> / operator<< 可維持功能完整且建置穩定。
