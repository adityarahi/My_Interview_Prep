#include <iostream>
#include <string>

// Dependency Inversion Principle
// High-level logic blocks must not depend on low-level detail modules; 
// both must rely strictly on generic abstractions.
// Violation: Instantiating explicit concrete low-level implementations 
// inside a high-level manager class.

/* bad design
class SmallCutterArm {
public:
    void cut() {
        std::cout << "Cutting...\n";
    }
};

class Robot {
public:
    virtual void start() = 0;
}

class PizzaCutterRobot: public Robot {
public:
    SmallCutterArm arm;
    void cut() {
        std::cout << "Cutting with pizza cutter arm\n";
        arm.cut();
    }
};
*/

// good design
class Robot {
public:
    virtual void start() = 0;
    virtual ~Robot() {}
};

class CutterInterface {
public:
    virtual void cut() = 0;
    virtual ~CutterInterface() {}
};

class SmallCutterArm : public CutterInterface{
public:
    void cut() override {
        std::cout << "SmallCutterArm: Cutting...\n";
    }
};

class BigCutterArm : public CutterInterface{
public:
    void cut() override {
        std::cout << "BigCutterArm: Cutting...\n";
    }
};

class PizzaCutterRobot: public Robot {
    CutterInterface* cutter;
public:
    PizzaCutterRobot(CutterInterface* c) : cutter(c) {}   
    void cut() {
        std::cout << "Cutting with any arm\n";
        cutter->cut();
    }
};