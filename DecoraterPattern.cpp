#include<iostream>

//This Design Pattern allows a user to add new functionality to an existing object without altering its structure. 
// This type of design pattern comes under structural pattern as this pattern acts as a wrapper to existing class.
//it saves the class explosion problem. It is also known as Wrapper pattern as it wraps the original class and 
// provides additional functionality keeping class methods signature intact.


class BasePizza{
    public:
    virtual int cost() = 0;
    virtual ~BasePizza() = default;
};


class Margherita: public BasePizza{ //is-a relationship with BasePizza class
    public:
    Margherita(){
        std::cout << "Margherita constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "Margherita cost called" << std::endl;
        return 100;
    }
};


class farmHouse: public BasePizza{ //is-a relationship with BasePizza class
    public:
    farmHouse(){
        std::cout << "farmHouse constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "farmHouse cost called" << std::endl;
        return 150;
    }
};


class VeggieDelight: public BasePizza{ //is-a relationship with BasePizza class
    public:
    VeggieDelight(){
        std::cout << "VeggieDelight constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "VeggieDelight cost called" << std::endl;
        return 200;
    }
};


class PizzaDecorator: public BasePizza{ //is-a relationship with BasePizza class
    protected:
    BasePizza* pizza; //has -a relationship with BasePizza class
    public:
    PizzaDecorator(BasePizza* p): pizza(p){
        std::cout << "PizzaDecorator constructor called" << std::endl;
    }
    virtual ~PizzaDecorator() {
        delete pizza; // Clean up the wrapped pizza object
    }
};

class CheeseTopping: public PizzaDecorator{ //is-a relationship with PizzaDecorator class
    public:
    CheeseTopping(BasePizza* p): PizzaDecorator(p){
        std::cout << "CheeseTopping constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "CheeseTopping cost called" << std::endl;
        return pizza->cost() + 20;
    }
    // ~CheeseTopping() {
    //     delete pizza; // Clean up the wrapped pizza object
    // }
};

class MushroomTopping: public PizzaDecorator{ //is-a relationship with PizzaDecorator class
    public:
    MushroomTopping(BasePizza* p): PizzaDecorator(p){
        std::cout << "MushroomTopping constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "MushroomTopping cost called" << std::endl;
        return pizza->cost() + 30;
    }
    // ~MushroomTopping() {
    //     delete pizza; // Clean up the wrapped pizza object
    // }
};

class OlivesTopping: public PizzaDecorator{ //is-a relationship with PizzaDecorator class
    public:
    OlivesTopping(BasePizza* p): PizzaDecorator(p){
        std::cout << "OlivesTopping constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "OlivesTopping cost called" << std::endl;
        return pizza->cost() + 15;
    }
    // ~OlivesTopping() {
    //     delete pizza; // Clean up the wrapped pizza object
    // }
};

class ExtraVeggiesTopping: public PizzaDecorator{ //is-a relationship with PizzaDecorator class
    public:
    ExtraVeggiesTopping(BasePizza* p): PizzaDecorator(p){
        std::cout << "ExtraVeggiesTopping constructor called" << std::endl;
    }
    int cost() override{
        std::cout << "ExtraVeggiesTopping cost called" << std::endl;
        return pizza->cost() + 25;
    }

    // ~ExtraVeggiesTopping() {
    //     delete pizza; // Clean up the wrapped pizza object
    // }
};



int main() {
    std::cout << "Decorator Pattern Example" << std::endl;

    BasePizza* pizza = new farmHouse();
    pizza = new CheeseTopping(pizza);
    pizza = new MushroomTopping(pizza);
    pizza = new OlivesTopping(pizza);
    pizza = new ExtraVeggiesTopping(pizza);
    std::cout << "Cost of farmHouse pizza: " << pizza->cost() << std::endl;

    delete pizza;
    return 0;
}   