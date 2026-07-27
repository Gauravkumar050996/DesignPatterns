#include<iostream>
#include<string>


using namespace std;

//Builder Pattern is a creational design pattern that lets you construct complex objects step by step. The pattern allows you to produce different types and representations of an object using the same construction code.

//Product class
class Car
{
    private:
    string Engine;
    string transmission;
    
    bool isGPS;
    bool Sunroof;
    bool isLeatherSeats;
    bool MusicSystem;

    public:
    Car(string engine, string transmission, bool gps, bool sunroof, bool leatherSeats, bool musicSystem) : Engine(engine), transmission(transmission), isGPS(gps), Sunroof(sunroof), isLeatherSeats(leatherSeats), MusicSystem(musicSystem)     
    {
        
    }

    void showCarDetails() const
    {
        cout<<"Engine: "<<Engine<<endl;
        cout<<"Transmission: "<<transmission<<endl;
        cout<<"GPS: "<<(isGPS ? "Yes" : "No")<<endl;
        cout<<"Sunroof: "<<(Sunroof ? "Yes" : "No")<<endl;
        cout<<"Leather Seats: "<<(isLeatherSeats ? "Yes" : "No")<<endl;
        cout<<"Music System: "<<(MusicSystem ? "Yes" : "No")<<endl;
    }
};

//Builder class
class CarBuilder
{
    private:
    string Engine;      
    string transmission;
    bool isGPS = false;
    bool Sunroof = false;       
    bool isLeatherSeats = false;
    bool MusicSystem = false;  
    // Constructor with mandatory parameters

    public:
    CarBuilder(string engine, string transmission) : Engine(engine), transmission(transmission)
    {

    }
    
    // Setter methods for optional parameters
    CarBuilder& setGPS(bool gps)
    {
        this->isGPS = gps;
        return *this;
    }
    
    CarBuilder& setSunroof(bool sunroof)
    {
        this->Sunroof = sunroof;
        return *this;
    }

    CarBuilder& setLeatherSeats(bool leatherSeats)
    {
        this->isLeatherSeats = leatherSeats;
        return *this;
    }

    CarBuilder& setMusicSystem(bool musicSystem)
    {
        this->MusicSystem = musicSystem;
        return *this;
    }

    Car* build()
    {
        return new Car(Engine, transmission, isGPS, Sunroof, isLeatherSeats, MusicSystem);
    }

};




int main()
{
    CarBuilder* carBuilder = new CarBuilder("Petrol", "Automatic");
    carBuilder->setGPS(true).setMusicSystem(true).setLeatherSeats(true).setSunroof(true);
    Car* car = carBuilder->build();
    car->showCarDetails();
   
    delete car;
    delete carBuilder;

    return 0;
}