#include <iostream>


class Vehicle
{
public:
    virtual void Drive() {
        std::cout << "Driving a normal vehicle" << std::endl;
    }

};


class NormalCar : public Vehicle
{
public:
    
};

class SportsCar : public Vehicle
{
public:
    void Drive() override {
        std::cout << "Driving a specialized vehicle" << std::endl;
    }
};

class offRoadVehicle : public Vehicle
{
public:
    void Drive() override {
        std::cout << "Driving an specialized vehicle" << std::endl;
    }
};

int main()
{
    NormalCar normalCar;
    SportsCar sportsCar;
    offRoadVehicle offRoadVehicle;

    normalCar.Drive();
    sportsCar.Drive();
    offRoadVehicle.Drive();

    return 0;
}