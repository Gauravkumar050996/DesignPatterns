#include <iostream>

class DriveStrategy
{
public:
    virtual void Drive() = 0;
};

class NormalDriveStrategy : public DriveStrategy
{
public:
    void Drive() override {
        std::cout << "Driving a normal vehicle" << std::endl;
    }
};

class SpecializedDriveStrategy : public DriveStrategy
{
public:
    void Drive() override {
        std::cout << "Driving a specialized vehicle" << std::endl;
    }
};


class Vehicle
{
DriveStrategy* driveStrategy;
public:
   Vehicle(DriveStrategy* strategy) : driveStrategy(strategy) {}
   
   void Drive() {
       driveStrategy->Drive();
   }

};




class NormalCar : public Vehicle
{
public:
    NormalCar() : Vehicle(new NormalDriveStrategy()) {}
};

class SportsCar : public Vehicle
{
public:
    SportsCar() : Vehicle(new SpecializedDriveStrategy()) {}
};

class offRoadVehicle : public Vehicle
{
public:
    offRoadVehicle() : Vehicle(new SpecializedDriveStrategy()) {}
};

int main()
{
    Vehicle* normalCar = new NormalCar();
    Vehicle* sportsCar = new SportsCar();
    Vehicle* offRoadCar = new offRoadVehicle();

    normalCar->Drive();
    sportsCar->Drive();
    offRoadCar->Drive();

    return 0;
}