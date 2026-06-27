#include <iostream>
#include <string>
#include <memory>

using namespace std;

class Position {
public:
    Position(int ax, int ay) : x(ax), y(ay) {} 
    int x{0};
    int y{0};
};

class RouteStrategy {
public:
    virtual ~RouteStrategy() {}
    virtual void buildRoute(Position A, Position B) = 0;
};

class RoadStrategy : public RouteStrategy {
public:
    void buildRoute(Position A, Position B) override {
        cout << "Showing route via road from (" << A.x << "," << A.y << ") to ("
             << B.x << "," << B.y << ")\n";
    }
};

class PublicTransportStrategy : public RouteStrategy{
public:
    void buildRoute(Position A, Position B) override {
        cout << "Showing route via Public Transport from (" << A.x << "," << A.y 
             << ") to (" << B.x << "," << B.y << ")\n";
    }
};

class Navigator {
private:
    unique_ptr<RouteStrategy> strategy;

public:
    // will accept only rvalues: temporaries or things with std::move()
    // void setStrategy(unique_ptr<RouteStrategy>&& strat) {
    //     this->strategy = move(strat);
    // } 
    Navigator(unique_ptr<RouteStrategy> strat_ptr = nullptr) : strategy(move(strat_ptr)) {}

    void setStrategy(unique_ptr<RouteStrategy> strat) {
        this->strategy = move(strat);
    } 

    void executeStrategy(Position A, Position B) {
        if(strategy == nullptr) {
            cout << "Error: No strategy selected..";
            return;
        }
        strategy->buildRoute(A,B);
    }
};

int main() {
    Position A(0,2);
    Position B(7,5);
    Navigator obj;
    unique_ptr<RouteStrategy> road_strat = make_unique<RoadStrategy>();
    obj.setStrategy(move(road_strat));
    obj.executeStrategy(A,B);

    unique_ptr<RouteStrategy> pt_strat = make_unique<PublicTransportStrategy>();
    obj.setStrategy(move(pt_strat));
    obj.executeStrategy(A,B);
    return 0;
}