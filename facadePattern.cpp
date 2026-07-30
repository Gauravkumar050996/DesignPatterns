#include<iostream>


using namespace std;

//facade patten 

class TV{

    public:
    void On(){
        std::cout<<"TV on\n";
    }

    void Off()
    {
        std::cout<<"TV off\n";
    }

    void SetInput()
    {
        std::cout<<"set input HDMI\n";
    }
};

class SoundSystem{

    public:
    void On()
    {
        std::cout<<"Start Sound\n";
    }
    void Off()
    {
        std::cout<<"Stop Sound\n";
    }

    void setMovieMode()
    {
        cout<<"Movie Mode Enabled\n";
    }
};

class Lights
{
public:
    void dim()
    {
        cout<<"Lights Dimmed\n";
    }

    void on()
    {
        cout<<"Lights Bright\n";
    }
};

class DVDPlayer
{
public:
    void on()
    {
        cout<<"DVD ON\n";
    }

    void off()
    {
        cout<<"DVD OFF\n";
    }

    void playMovie()
    {
        cout<<"Playing Movie\n";
    }

    void stop()
    {
        cout<<"Movie Stopped\n";
    }
};


class HomeTheaterFacade {
    private:
    TV Tv;
    SoundSystem Sound;
    Lights lights;
    DVDPlayer dvd;

    public:

    void WatchMovie()
    {
        lights.dim();
        
        Tv.On();
        Tv.SetInput();

        Sound.On();
        Sound.setMovieMode();

        dvd.on();
        dvd.playMovie();
        
    }

    void EndMovie()
    {
        dvd.stop();
        dvd.off();

        Tv.Off();

        Sound.Off();
        
        lights.on();

    }
};


int main()
{
    HomeTheaterFacade theater;

    theater.WatchMovie();

    cout<<"\n";

    theater.EndMovie();
    
    return 0;
}