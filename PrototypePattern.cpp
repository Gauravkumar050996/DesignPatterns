#include <iostream>
#include <memory>
#include <string>

// Prototype Pattern: create new objects by copying an existing prototype.

class Document {
public:
    virtual ~Document() = default;

    virtual std::unique_ptr<Document> clone() const = 0;
    virtual void print() const = 0;
};

class Resume final : public Document {
public:
    Resume(std::string name, std::string skill)
        : name_(std::move(name)), skill_(std::move(skill)) {}

    Resume(const Resume&) = default;

    std::unique_ptr<Document> clone() const override {
        return std::make_unique<Resume>(*this);
    }

    void setName(const std::string& name) { name_ = name; }

    void print() const override {
        std::cout << "Resume: " << name_ << " | Skill: " << skill_ << '\n';
    }

private:
    std::string name_;
    std::string skill_;
};

class ApplicationForm final : public Document {
public:
    ApplicationForm(std::string applicant, std::string program)
        : applicant_(std::move(applicant)), program_(std::move(program)) {}

    ApplicationForm(const ApplicationForm&) = default;

    std::unique_ptr<Document> clone() const override {
        return std::make_unique<ApplicationForm>(*this);
    }

    void setApplicant(const std::string& applicant) { applicant_ = applicant; }

    void print() const override {
        std::cout << "Application form: " << applicant_
                  << " | Program: " << program_ << '\n';
    }

private:
    std::string applicant_;
    std::string program_;
};

int main() {
    Resume templateResume("Candidate", "C++");
    std::unique_ptr<Document> copiedDocument = templateResume.clone();

    // The client works with the cloned object without knowing its concrete type.
    auto* copiedResume = dynamic_cast<Resume*>(copiedDocument.get()); //downcasting parent to child
    copiedResume->setName("Avery");

    templateResume.print();
    copiedDocument->print();

    ApplicationForm templateForm("Applicant", "Computer Science");
    std::unique_ptr<Document> copiedFormDocument = templateForm.clone();
    auto* copiedForm = dynamic_cast<ApplicationForm*>(copiedFormDocument.get());
    copiedForm->setApplicant("Jordan");

    templateForm.print();
    copiedFormDocument->print();

    return 0;
}
