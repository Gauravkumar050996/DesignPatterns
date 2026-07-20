#include<iostream>
#include<vector>
#include<algorithm>
#include<string>


//Observer Pattern is a behavioral design pattern that allows an object, known as the subject, to maintain a list of its dependents, called observers, 
// and notify them automatically of any state changes, usually by calling one of their methods. 
// This pattern is mainly used to implement distributed event handling systems, in which one object (the subject) 
// changes state and all registered observers are notified and updated automatically.

class Observable;
class IphoneStockObservable;



class Observer{
    public:
    IphoneStockObservable* observable;
    std::string email;
    Observer(IphoneStockObservable* obs, std::string email): observable(obs), email(email){
        std::cout << "Observer constructor called" << std::endl;
    }
    virtual void Update() = 0;

    virtual ~Observer() = default;
};


class EmailObserver: public Observer{
    public:
    EmailObserver(IphoneStockObservable* obs, std::string email): Observer(obs, email){
        std::cout << "EmailObserver constructor called" << std::endl;
    }
    void Update() override{
        std::cout << "Email sent to: " << email << " about IphoneStock update" << std::endl;
    }
};


class SMSObserver: public Observer{
    public:
    SMSObserver(IphoneStockObservable* obs, std::string email): Observer(obs, email){
        std::cout << "SMSObserver constructor called" << std::endl;
    }
    void Update() override{
        std::cout << "SMS sent to: " << email << " about IphoneStock update" << std::endl;
    }
};


class Observable{
    public:
    int StockValue = 0;
    std::vector<Observer*> observers;
    virtual void SetStockValue(int value) = 0;
    virtual void AddObserver(Observer* observer) = 0;
    virtual void RemoveObserver(Observer* observer) = 0;
    virtual void NotifyObserver() = 0;
    virtual ~Observable() = default;
};

class IphoneStockObservable: public Observable{
    public:
    IphoneStockObservable(){
        std::cout << "IphoneStockObservable constructor called" << std::endl;
    }
    void SetStockValue(int value) override{
        if(StockValue == 0){
          NotifyObserver();

        }
        StockValue += value;
        std::cout << "IphoneStock updated with value: " << StockValue << std::endl;
    }
    void AddObserver(Observer* observer) override{
        std::cout << "IphoneStock observer added" << std::endl;
        observers.push_back(observer);
    }
    void RemoveObserver(Observer* observer) override{
        std::cout << "IphoneStock observer removed" << std::endl;
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }
    void NotifyObserver() override{
        
        for(auto observer : observers){
                observer->Update();
            }
        
        std::cout << "All IphoneStock observers notified" << std::endl;
    }
};




int main(){
    IphoneStockObservable* Iphoneobservable  = new IphoneStockObservable();
    Observer* EmailObserverObj = new EmailObserver(Iphoneobservable, "gkr@gmail.com");
    Observer* SMSObserverObj = new SMSObserver(Iphoneobservable, "1234567891");

    Iphoneobservable->AddObserver(EmailObserverObj);
    Iphoneobservable->AddObserver(SMSObserverObj);

    Iphoneobservable->SetStockValue(10);
    Iphoneobservable->SetStockValue(20);
    Iphoneobservable->SetStockValue(30);

    return 0;
}