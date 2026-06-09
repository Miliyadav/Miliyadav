#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────────
// Triangle class
// ─────────────────────────────────────────────
class Triangle {
private:
    int a, b, c;   // side lengths

public:
    // Constructor
    Triangle(int s1, int s2, int s3) : a(s1), b(s2), c(s3) {}

    // Getters
    int get_s1() const { return a; }
    int get_s2() const { return b; }
    int get_s3() const { return c; }

    // All sides equal?
    bool is_equilateral() const {
        return (a == b) && (b == c);
    }

    // At least two sides equal?
    bool is_isosceles() const {
        return (a == b) || (b == c) || (a == c);
    }

    // Contains a right angle? (check all side combinations)
    bool is_rightangled() const {
        long long aa = (long long)a * a;
        long long bb = (long long)b * b;
        long long cc = (long long)c * c;
        return (aa + bb == cc) || (aa + cc == bb) || (bb + cc == aa);
    }

    // Area via Heron's formula; returns -1 for invalid triangle
    double area() const {
        // Validity: all sides positive and triangle inequality
        if (a <= 0 || b <= 0 || c <= 0) return -1.0;
        if (a + b <= c || a + c <= b || b + c <= a) return -1.0;
        double s = (a + b + c) / 2.0;
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    // Is this triangle's area greater than other's?
    bool is_greater_than(const Triangle& other) const {
        return this->area() > other.area();
    }
};

// ─────────────────────────────────────────────
// Helper function (part c)
// ─────────────────────────────────────────────
void test(Triangle* t) {
    double a = t->area();
    cout << "Triangle test:" << endl;
    cout << "  sides: " << t->get_s1() << "  " << t->get_s2() << "  " << t->get_s3() << endl;
    cout << "  equilateral: "  << t->is_equilateral()  << endl;
    cout << "  isosceles: "    << t->is_isosceles()    << endl;
    cout << "  right-angled: " << t->is_rightangled()  << endl;
    if (a < 0)
        cout << "  area: invalid triangle" << endl;
    else
        cout << "  area: " << fixed << setprecision(3) << a << endl;
    cout << endl;
}

// ─────────────────────────────────────────────
// main
// ─────────────────────────────────────────────
int main() {
    // ── Part b ──
    Triangle t1(4, 6, 8);
    test(&t1);

    // ── Part c ──
    Triangle t2(2, 3, 4);
    test(&t1);
    test(&t2);   // fix: was test(&t1) — duplicate call
    cout << "t1 > t2 ? " << t1.is_greater_than(t2) << endl;
    cout << "t2 > t1 ? " << t2.is_greater_than(t1) << endl;
    cout << endl;

    // ── Part d ── fix: store pointers and delete to avoid memory leaks
    Triangle* p1 = new Triangle(3, 2, 4);
    Triangle* p2 = new Triangle(3, 2, 3);
    Triangle* p3 = new Triangle(3, 4, 5);
    Triangle* p4 = new Triangle(6, 6, 6);
    Triangle* p5 = new Triangle(1, 2, 3);
    Triangle* p6 = new Triangle(6, 6, -6);

    test(p1);
    test(p2);
    test(p3);
    test(p4);
    test(p5);
    test(p6);

    delete p1;
    delete p2;
    delete p3;
    delete p4;
    delete p5;
    delete p6;

    return 0;
}
