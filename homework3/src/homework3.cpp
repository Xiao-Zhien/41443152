#include <iostream>
#include <cmath>
using namespace std;

// 多項式的一項：coef 是係數，exp 是指數
struct Term {
    int coef;
    int exp;

    Term(int c = 0, int e = 0) {
        coef = c;
        exp = e;
    }

    bool operator==(const Term& other) const {
        return coef == other.coef && exp == other.exp;
    }

    bool operator!=(const Term& other) const {
        return !(*this == other);
    }
};

template <class T> class ChainNode;
template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;

// 1. ChainNode：串列裡的一個節點
template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;

    ChainNode(T d = T(), ChainNode<T>* next = nullptr) {
        data = d;
        link = next;
    }
};

// 3. ChainIterator：幫我們一格一格往下走的指標
template <class T>
class ChainIterator {
private:
    ChainNode<T>* curr;

public:
    ChainIterator(ChainNode<T>* p = nullptr) {
        curr = p;
    }

    T& operator*() const {
        return curr->data;
    }

    ChainIterator<T>& operator++() {
        curr = curr->link;
        return *this;
    }

    bool operator==(const ChainIterator<T>& rhs) const {
        return curr == rhs.curr;
    }

    bool operator!=(const ChainIterator<T>& rhs) const {
        return curr != rhs.curr;
    }
};

// 2. Chain：含 header node 的環狀串列
template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;
    ChainNode<T>* header;

    Chain() {
        header = new ChainNode<T>();
        header->link = header;
    }

    ~Chain() {
        clear();
        delete header;
    }

    void clear() {
        ChainNode<T>* p = header->link;
        while (p != header) {
            ChainNode<T>* temp = p->link;
            delete p;
            p = temp;
        }
        header->link = header;
    }

    void insertBack(T val) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        ChainNode<T>* newNode = new ChainNode<T>(val, header);
        last->link = newNode;
    }

    iterator Begin() const {
        return iterator(header->link);
    }

    iterator End() const {
        return iterator(header);
    }
};

// 4. Polynomial：多項式
template <class T>
class Polynomial {
private:
    Chain<Term> poly;

    void addTerm(int c, int e) {
        if (c != 0) {
            poly.insertBack(Term(c, e));
        }
    }

    void copyFrom(const Polynomial<T>& a) {
        poly.clear();
        poly.header->data = Term(0, -1);
        ChainIterator<Term> it = a.poly.Begin();
        while (it != a.poly.End()) {
            Term t = *it;
            addTerm(t.coef, t.exp);
            ++it;
        }
    }

public:
    Polynomial() {
        poly.header->data = Term(0, -1);
    }

    // (c) 複製建構子
    Polynomial(const Polynomial<T>& a) {
        poly.header->data = Term(0, -1);
        copyFrom(a);
    }

    // (e) 解構子
    ~Polynomial() {
        poly.clear();
    }

    // (d) 指派運算子
    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            copyFrom(a);
        }
        return *this;
    }

    // (f) 加法
    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> ans;
        ChainIterator<Term> aIt = poly.Begin();
        ChainIterator<Term> bIt = b.poly.Begin();

        while (aIt != poly.End() || bIt != b.poly.End()) {
            Term aTerm = *aIt;
            Term bTerm = *bIt;

            if (aTerm.exp == bTerm.exp) {
                ans.addTerm(aTerm.coef + bTerm.coef, aTerm.exp);
                ++aIt;
                ++bIt;
            } else if (aTerm.exp > bTerm.exp) {
                ans.addTerm(aTerm.coef, aTerm.exp);
                ++aIt;
            } else {
                ans.addTerm(bTerm.coef, bTerm.exp);
                ++bIt;
            }
        }
        return ans;
    }

    // (g) 減法
    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> ans;
        ChainIterator<Term> aIt = poly.Begin();
        ChainIterator<Term> bIt = b.poly.Begin();

        while (aIt != poly.End() || bIt != b.poly.End()) {
            Term aTerm = *aIt;
            Term bTerm = *bIt;

            if (aTerm.exp == bTerm.exp) {
                ans.addTerm(aTerm.coef - bTerm.coef, aTerm.exp);
                ++aIt;
                ++bIt;
            } else if (aTerm.exp > bTerm.exp) {
                ans.addTerm(aTerm.coef, aTerm.exp);
                ++aIt;
            } else {
                ans.addTerm(-bTerm.coef, bTerm.exp);
                ++bIt;
            }
        }
        return ans;
    }

    // (h) 乘法
    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> ans;
        ChainIterator<Term> aIt = poly.Begin();
        while (aIt != poly.End()) {
            Term aTerm = *aIt;
            Polynomial<T> temp;

            ChainIterator<Term> bIt = b.poly.Begin();
            while (bIt != b.poly.End()) {
                Term bTerm = *bIt;
                temp.addTerm(aTerm.coef * bTerm.coef, aTerm.exp + bTerm.exp);
                ++bIt;
            }

            ans = ans + temp;
            ++aIt;
        }
        return ans;
    }

    // (i) 代入 x 求值
    float Evaluate(float x) const {
        float sum = 0;
        ChainIterator<Term> it = poly.Begin();
        while (it != poly.End()) {
            Term t = *it;
            sum = sum + t.coef * pow(x, t.exp);
            ++it;
        }
        return sum;
    }

    void readData(istream& is) {
        poly.clear();
        poly.header->data = Term(0, -1);

        int n;
        is >> n;
        for (int i = 0; i < n; i++) {
            int c, e;
            is >> c >> e;
            addTerm(c, e);
        }
    }

    void printData() const {
        int cnt = 0;
        ChainIterator<Term> it = poly.Begin();
        while (it != poly.End()) {
            cnt++;
            ++it;
        }

        cout << cnt;
        it = poly.Begin();
        while (it != poly.End()) {
            Term t = *it;
            cout << " " << t.coef << " " << t.exp;
            ++it;
        }
    }
};

// (a) 輸入
template <class T>
istream& operator>>(istream& is, Polynomial<T>& x) {
    x.readData(is);
    return is;
}

// (b) 輸出
template <class T>
ostream& operator<<(ostream& os, const Polynomial<T>& x) {
    x.printData();
    return os;
}

int main() {
    Chain<int> testList;
    testList.insertBack(10);
    testList.insertBack(20);
    Chain<int>::iterator xHere = testList.Begin();
    Chain<int>::iterator xEnd = testList.End();
    while (xHere != xEnd) {
        cout << (*xHere) << " ";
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
    cout << "p1 + p2 = " << (p1 + p2) << "\n";
    cout << "p1 - p2 = " << (p1 - p2) << "\n";
    cout << "p1 * p2 = " << (p1 * p2) << "\n";

    float x;
    cout << "輸入 x 算 p1(x): ";
    cin >> x;
    cout << "p1(" << x << ") = " << p1.Evaluate(x) << "\n";

    Polynomial<int> p3(p1);
    Polynomial<int> p4;
    p4 = p2;
    cout << "p3 = " << p3 << "\n";
    cout << "p4 = " << p4 << "\n";

    return 0;
}
