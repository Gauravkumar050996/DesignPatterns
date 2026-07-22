#include<iostream>
#include<string>

using namespace std;

//Proxy Pattern is a structural design pattern that provides an object representing another object.

class Employee {
public: 
    virtual void showEmployeeDetails(const string& user) = 0;
    virtual void setEmployeeDetails(const string& user) = 0;
    virtual void createEmployee(const string& user) = 0;
    virtual ~Employee() = default;
};


class RealEmployee : public Employee {  //IS-A relationship with Employee class
public:
    void showEmployeeDetails(const string& user) override {
        cout << "Showing Employee Details: " << endl;
    }           
    void setEmployeeDetails(const string& user) override {
        
        cout<< "Setting Employee Details: "<<endl;
    }
    void createEmployee(const string& user) override {
        cout << "Creating Employee: " <<endl;
    }
};

class EmployeeProxy : public Employee {  //IS-A relationship with Employee class
private:
    RealEmployee* realEmployee;  //HAS -A relationship with RealEmployee class
public:

    EmployeeProxy() { 
        realEmployee = new RealEmployee();
    }
    void showEmployeeDetails(const string& user) override {
        
        if(user != "admin") {
            cout << "Access Denied: You do not have permission to view employee details." << endl;
            return;
        }
        
        realEmployee->showEmployeeDetails(user);
    }

    void createEmployee(const string& user) override {
        
        if(user != "admin") {
            cout << "Access Denied: You do not have permission to set employee details." << endl;
            return;
        }
        
        realEmployee->createEmployee(user);
    }
    

    void setEmployeeDetails(const string& user) override {
        
         if(user != "admin" || user.empty()) {
            cout << "Access Denied: You do not have permission to create employee." << endl;
            return;
        }
        
        realEmployee->setEmployeeDetails(user);
    }  

};
    

int main() {

      Employee* employee = new EmployeeProxy();
      employee->createEmployee("admin");
      employee->showEmployeeDetails("admin");
      employee->showEmployeeDetails("non-admin");
}