#include <iostream>
#include <string>

// Liskov Substitution Principle
// Objects of a superclass should be replaceable with objects of its subclasses 
// without affecting the correctness of the program.
/* Bad design
class Vehicle {
public:
    virtual void startEngine() = 0;
};

class Bicycle : public Vehicle {
public:
    void startEngine() override {
        std::cout << "Error--> Bicycle does not have engine!!\n";
    }
};
*/

// Good design
class Vehicle {
    int numWheels{0};

public:
    virtual void start() = 0;
};

class Bicycle : public Vehicle {
public:
    void start() override {
        std::cout << "Pedalling the bicycle\n";
    }
};

class Car : public Vehicle {
public:
    void start() override {
        std::cout << "Starting the car engine\n";
    }
};