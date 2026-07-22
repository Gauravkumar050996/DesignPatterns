#include<iostream>


using namespace std;

//adapter pattern is a structural design pattern that allows objects with incompatible interfaces to collaborate.


class WeightInPounds {  //adaptee class
    protected:
    double weight;
public:
    WeightInPounds(double wgt) : weight(wgt) {}
    virtual double getWeightInPounds() const = 0;
    virtual ~WeightInPounds() = default;
};

class WeightInPoundsConcrete : public WeightInPounds {
public:
    WeightInPoundsConcrete(double weight) : WeightInPounds(weight) {}
    double getWeightInPounds() const override {
        return weight;
    }
};

class WeightInKgs {  //Adapter class
public:
    WeightInPounds* weightInPounds;
    WeightInKgs(WeightInPounds* weight) : weightInPounds(weight) {}
    virtual double getWeightInKgs() = 0;
    virtual ~WeightInKgs() = default;
};


class weightInKgsConcrete : public WeightInKgs {
public:
    weightInKgsConcrete(WeightInPounds* weight) : WeightInKgs(weight) {}
    double getWeightInKgs() override {
        return weightInPounds->getWeightInPounds() * 0.453592; // Convert pounds to kilograms
    }
};



int main()
{  
    double weightInPounds = 350.0;
    WeightInPounds* weightInPoundsObj = new WeightInPoundsConcrete(weightInPounds);
    WeightInKgs* weightInKgsObj = new weightInKgsConcrete(weightInPoundsObj);

    cout << "Weight in Pounds: " << weightInPoundsObj->getWeightInPounds() << " lbs" << endl;
    cout << "Weight in Kgs: " << weightInKgsObj->getWeightInKgs() << " kgs" << endl;

    delete weightInPoundsObj;
    delete weightInKgsObj;
   return 0;
}