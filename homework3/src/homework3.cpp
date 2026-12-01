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
