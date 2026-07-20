#include<iostream>

using namespace std;

// Factory Pattern is a creational design pattern that provides an interface for creating objects in a superclass,
// 
// but allows subclasses to alter the type of objects that will be created. 
// This pattern is mainly used when the client code needs to create objects without knowing the 
// exact class of the object that will be created.
//  It promotes loose coupling between the client code and the concrete classes that implement the objects.


class Product {
public:
    virtual void use() = 0;
    virtual ~Product() = default;
};  

class ConcreteProductA : public Product {
public:
    void use() override {
        cout << "Using ConcreteProductA" << endl;
    }
};  

class ConcreteProductB : public Product {
public:
    void use() override {
        cout << "Using ConcreteProductB" << endl;
    }
};          

class Factory {
public:
    virtual Product* createProduct() = 0;
    virtual ~Factory() = default;
};     


class ConcreteFactoryA : public Factory {
public:
    Product* createProduct() override {
            return new ConcreteProductA();
        }
    };

class ConcreteFactoryB : public Factory {
public:
    Product* createProduct() override {
            return new ConcreteProductB();
    }
};

int main() {
    
     cout << "Factory Pattern Example" << endl;
    ConcreteFactoryA factoryA;
    ConcreteFactoryB factoryB;
    Product* productA = factoryA.createProduct();
    if(productA) {
        productA->use();
        delete productA;
    }
    Product* productB = factoryB.createProduct();
    if(productB) {
        productB->use();
        delete productB;
    }
   
    return 0;
}