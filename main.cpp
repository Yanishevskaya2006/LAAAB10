#include <iostream>
#include <cmath>
#include <windows.h>

using namespace std;


class Triangle {
public:
    virtual double perimeter() const = 0;
    virtual double area() const = 0;
    virtual void display() const = 0;
    virtual double medianLength(int vertex) const = 0; 
    virtual double middleLine(int side) const = 0;    
    virtual ~Triangle() {}
};


class TriangleBySides : public Triangle {
protected:
    double a, b, c;

public:
    TriangleBySides(double aa, double bb, double cc) : a(aa), b(bb), c(cc) {}

    double perimeter() const override {
        return a + b + c;
    }

    double area() const override {
        double s = perimeter() / 2.0;
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    double medianLength(int vertex) const override {
        switch (vertex) {
        case 1: return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
        case 2: return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
        case 3: return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
        default: return 0;
        }
    }

    double middleLine(int side) const override {
        switch (side) {
        case 1: return 0.5 * a;
        case 2: return 0.5 * b;
        case 3: return 0.5 * c;
        default: return 0;
        }
    }

    void display() const override {
        cout << "Трикутник за сторонами: a=" << a << " b=" << b << " c=" << c << endl;
        cout << "Периметр = " << perimeter() << ", Площа = " << area() << endl;
        cout << "Медіана до a = " << medianLength(1) << endl;
        cout << "Середня лінія паралельна a = " << middleLine(1) << endl;
    }
};


class RightTriangle : public TriangleBySides {
public:
    RightTriangle(double aa, double bb, double cc) : TriangleBySides(aa, bb, cc) {}

    double inRadius() const { 
        return (a + b - c) / 2.0;
    }

    double circumRadius() const { 
        return c / 2.0; 
    }

    void display() const override {
        cout << "Прямокутний трикутник: a=" << a << " b=" << b << " c=" << c << endl;
        cout << "Периметр = " << perimeter() << ", Площа = " << area() << endl;
        cout << "Вписане коло r = " << inRadius() << ", Описане коло R = " << circumRadius() << endl;
        cout << "Медіана до a = " << medianLength(1) << endl;
        cout << "Середня лінія паралельна a = " << middleLine(1) << endl;
    }
};


int main() {
    
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ukr");

    double a, b, c;
    cout << "Введіть три сторони трикутника: ";
    cin >> a >> b >> c;

    TriangleBySides tri(a, b, c);
    cout << "\n=== Трикутник за сторонами ===\n";
    tri.display();

    cout << "\n=== Прямокутний трикутник ===\n";
    RightTriangle rt(a, b, c);
    rt.display();

    return 0;
}
