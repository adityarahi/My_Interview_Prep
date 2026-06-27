#include <iostream>
#include <string>

// Interface Segregation Principle
// Clients should not be forced to depend on methods/interfaces they do not use
// Violation: Creating massive, monolithic interfaces 
// featuring dozens of unrelated abstract methods.

/* Bad design
class Robot {
public:
    virtual void spinAround() = 0;
    virtual void rotateArms() = 0;
};

class SpinRobot : public Robot {
public:
    void spinAround() override {
        std::cout << "Robot spins!\n";
    }

    void rotateArms() override {
        std::cout << "Error: Armless robot cannot rotate arms!\n";
    }
};

class ArmsRobot : public Robot {
public:
    void spinAround() override {
        std::cout << "Error: Robot does not have wheels to spin!\n";
    }

    void rotateArms() override {
        std::cout << "Robot rotates arms!\n";
    }
};
*/

// good design
class SpinInterface {
public:
    virtual void spinAround() = 0;
};

class ArmInterface {
public:
    virtual void rotateArms() = 0;
};

class PowerInterface {
public:
    virtual void chargeRobot() = 0;
    virtual void switchOff() = 0;
};

class SpinRobot : public SpinInterface, public PowerInterface {
public:
    void spinAround() override {
        std::cout << "Robot spins!\n";
    }

    void chargeRobot() override {
        std::cout << "Charging spin robot\n";
    }

    void switchOff() override {
        std::cout << "Spin Robot switched off\n";
    }
};

class ArmsRobot : public ArmInterface, public PowerInterface {
public:
    void rotateArms() override {
        std::cout << "Robot rotates arms!\n";
    }

    void chargeRobot() override {
        std::cout << "Charging Arms robot\n";
    }

    void switchOff() override {
        std::cout << "Arms Robot switched off\n";
    }
};