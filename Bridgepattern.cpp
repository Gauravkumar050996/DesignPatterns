#include<iostream>

using namespace std;


//implementor 

class Sender {
    public:

    virtual void Send()  = 0;

};


class EmailSender : public Sender {
    
    public:

    void Send() override{
        std::cout<<"Email Notification Sent : \n";
    }
};

class SMSSender : public Sender {

    public:

    void Send() override {
        std::cout<<"SMS Notification Sent : \n";
    } 
};


class WhatsAppSender : public Sender {

    public:

    void Send() override {
        std::cout<<"WhatsApp Notification Sent : \n";
    }
};

//Abstraction 

class Notification {
   
    protected:
    Sender& Message;  //HAS- A relationship with Sender class
    
    public:
    Notification(Sender& msg) : Message(msg) {

    }

    virtual void Notify() = 0;

};


class AlertNotification : public Notification{

    public:
    AlertNotification(Sender& msg) : Notification(msg) {

    }

    void Notify() override {

        cout<<" Alert ";
        Message.Send();
    }
};


class PromotionNotification : public Notification{

    public:
    PromotionNotification(Sender& msg) : Notification(msg) {

    }

    void Notify() override {

        cout<<" Promotion ";
        Message.Send();
    }
};

class OTPNotification : public Notification{

    public:
    OTPNotification(Sender& msg) : Notification(msg) {

    }

    void Notify() override {

        cout<<" OTP ";
        Message.Send();
    }
};


int main()
{
    EmailSender Emailmsg;
    SMSSender SMSmsg;
    WhatsAppSender Alertmsg;

    OTPNotification OTPNotice(Emailmsg);
    PromotionNotification PromotionNotice(Alertmsg);
    AlertNotification AlertNotice(Alertmsg);
    


    OTPNotice.Notify();
    PromotionNotice.Notify();
    AlertNotice.Notify();





}



