#include <iostream>
#include <string>

// Open-Closed Principle
// bad design
/*
class Modifier {
    void cut() {
        std::cout << "I can cut, so I cut\n";
    }
};

core functionality changed and modified: violates open closed principle
Open for extension, closed for modification

class Modifier {
    void cut() {
        std::cout << "I can cut, so I cut\n";
    }
};
*/

// good design
class Modifier {
    void cut() {
        std::cout << "I can cut, so I cut\n";
    }

    void cut() {
        std::cout << "I can cut, so I cut\n";
    }
};


// another example
// bad design
/*
class Shape {
    double rad;
    double length;
    double width;
    string type;

public:
    double findArea() {
        if(type == "circle") {
            return 3.14*rad*rad;
        }
        else return length * width;
    }
    
    double findPerimeter() {
        if(type == "circle") {
            return (2.0 * 3.14* rad);
        }
        else return 2.0*(length + width);
    }
};

Why above is a bad design?
Because if needed to add info for shape such as triangle,
we would have to modfy the functionalities within, which violates the OCP 
*/

// good design
class Shape {
public:
    virtual ~Shape() {}
    virtual double findArea() = 0;
    virtual double findPerimeter() = 0;
};

class Circle : public Shape {
private:
    double radius{0};

public:
    Circle(double rad) : radius(rad) {}
    double findArea() override {
        return 3.14 * radius * radius;
    }
    double findPerimeter() override {
        return (2.0 * 3.14 * radius);
    }
};

class Rectangle : public Shape {
private:
    double length{0};
    double width{0};

public:
    Rectangle(double len, double wid) : length(len), width(wid) {}
    double findArea() override {
        return length * width;
    }
    double findPerimeter() override {
        return 2.0*(length + width);
    }
};