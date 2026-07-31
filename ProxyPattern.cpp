#include <iostream>
#include <memory>
#include <string>

// Proxy Pattern: a proxy implements the same interface as the real object and
// controls access to it. This example is a protection proxy.

class EmployeeService {
public:
    virtual ~EmployeeService() = default;

    virtual void showEmployeeDetails() const = 0;
    virtual void setEmployeeDetails() = 0;
    virtual void createEmployee() = 0;
};

class RealEmployeeService final : public EmployeeService {
public:
    void showEmployeeDetails() const override {
        std::cout << "Showing employee details.\n";
    }

    void setEmployeeDetails() override {
        std::cout << "Setting employee details.\n";
    }

    void createEmployee() override {
        std::cout << "Creating employee.\n";
    }
};

class EmployeeServiceProxy final : public EmployeeService {
public:
    explicit EmployeeServiceProxy(std::string user)
        : user_(std::move(user)), service_(std::make_unique<RealEmployeeService>()) {}

    void showEmployeeDetails() const override {
        if (!isAdmin()) {
            deny("view employee details");
            return;
        }
        service_->showEmployeeDetails();
    }

    void setEmployeeDetails() override {
        if (!isAdmin()) {
            deny("set employee details");
            return;
        }
        service_->setEmployeeDetails();
    }

    void createEmployee() override {
        if (!isAdmin()) {
            deny("create an employee");
            return;
        }
        service_->createEmployee();
    }

private:
    bool isAdmin() const { return user_ == "admin"; }

    static void deny(const std::string& action) {
        std::cout << "Access denied: you do not have permission to " << action << ".\n";
    }

    std::string user_;
    std::unique_ptr<EmployeeService> service_;
};

int main() {
    EmployeeServiceProxy admin("admin");
    admin.createEmployee();
    admin.showEmployeeDetails();
    admin.setEmployeeDetails();

    EmployeeServiceProxy guest("guest");
    guest.showEmployeeDetails();

    return 0;
}
