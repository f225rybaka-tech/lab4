
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;
class Circle {
protected:
    double radius;
public:
    Circle(double r = 1.0) : radius(r) {}
    const double PI = 3.141592653589793;
    double area() const {
        return PI * radius * radius;
    }
    double length() const {
        return 2 * PI * radius;
    }
    virtual void show(ostream& out) const {
        out << "=== Коло ===\n";
        out << "Радіус: " << radius << "\n";
        out << "Площа: " << area() << "\n";
        out << "Довжина кола: " << length() << "\n";
        out << "-----------------------------\n";
    }
};
class Rectangle {
protected:
    double width;
    double height;
public:
    Rectangle(double w = 1.0, double h = 1.0) : width(w), height(h) {}
    double area() const {
        return width * height;
    }
    double perimeter() const {
        return 2 * (width + height);
    }
    virtual void show(ostream& out) const {
        out << "=== Прямокутник ===\n";
        out << "Ширина: " << width << "\n";
        out << "Висота: " << height << "\n";
        out << "Площа: " << area() << "\n";
        out << "Периметр: " << perimeter() << "\n";
        out << "-----------------------------\n";
    }
};
class InscribedRectangle : public Circle, public Rectangle {
public:
    InscribedRectangle(double w, double h)
        : Rectangle(w, h),
        Circle(sqrt(w* w + h * h) / 2.0)  
    {
    }
    void show(ostream& out) const override {
        out << "=== Прямокутник, вписаний у коло ===\n";
        out << "Ширина: " << width << "\n";
        out << "Висота: " << height << "\n";
        out << "Радіус кола: " << radius << "\n";
        out << "Площа прямокутника: " << Rectangle::area() << "\n";
        out << "Периметр прямокутника: " << Rectangle::perimeter() << "\n";
        out << "Площа кола: " << Circle::area() << "\n";
        out << "Довжина кола: " << Circle::length() << "\n";
        out << "=====================================\n\n";
    }
};
int main() {
    setlocale(0, "ukr");
    InscribedRectangle IR(6, 8);
    ofstream file("output.txt");
    if (!file.is_open()) {
        cerr << "Помилка відкриття файлу!\n";
        return 1;
    }
    IR.show(file);
    IR.show(cout);
    file.close();
    return 0;
}
