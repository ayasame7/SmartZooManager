#include <iostream>
#include <vector>
#include <map>
#include <list>
#include <algorithm>
#include <string>
#include <memory>

/* ===== Abstract Base Class ===== */
class Animal
{
protected:
    std::string m_name{};
    int m_age{};
    bool m_healthy{};
    static int count;

public:
    Animal() /* Default Constructor */
        : m_name{ "Unknown"}
        , m_age{ 0 }
        , m_healthy {false}
    {
        count++;
        std::cout << "Default Constructor called: " << std::endl;
    }

    explicit Animal(std::string name, int age, bool healthy) /* Parameterized Constructor */
        : m_name{ std::move(name) }
        , m_age{ age }
        , m_healthy {healthy}
    {
        count++;
        std::cout << "Animal created: " << m_name << std::endl;
    }

    Animal (const Animal& other)  /* Copy Constructor */
        : m_name {other.m_name}
        , m_age {other.m_age}
        , m_healthy {other.m_healthy}
    {
        count++;
        std::cout << "Animal copied: " << m_name << std::endl;
    }

    Animal (Animal&& other) noexcept  /* Move Constructor */
        : m_name{std::move(other.m_name) }
        , m_age{ other.m_age }
        , m_healthy {other.m_healthy}
    {
        count++;
        std::cout << "Animal moved: " << m_name << std::endl;
    }

    Animal& operator=(const Animal& other)  /* Copy Assignment */
    {
        if(this != &other)
        {
            m_name = other.m_name;
            m_age = other.m_age;
            m_healthy = other.m_healthy;
            std::cout << "Animal assigned (copy): " << m_name << std::endl;
        }
        return *this;
    }

    Animal& operator=(Animal&& other) noexcept  /* Move Assignment */
    {
        if (this != &other)
        {
            m_name = std::move(other.m_name);
            m_age = other.m_age;
            m_healthy = other.m_healthy;
            std::cout << "Animal assigned (move): " << m_name << std::endl;
        }
        return *this;
    }

    bool operator>(const Animal& other)  /* > Assignment */
    {
        return this->m_age > other.m_age;
    }

    virtual ~Animal() /* Destructor */
    {
        std::cout << "Animal destroyed: " << m_name << std::endl;
        count--;
    }

    void setAge(int a) /* Setter Function */
    {
        this->m_age = a;
    }

    void setHealthy(bool h)
    {
        this->m_healthy = h;
    }

    int getAge() const /* Getter Function */
    {
        return m_age;
    }

    std::string getName()
    {
        return m_name;
    }

    bool isHealthy() const
    {
        return m_healthy;
    }

    virtual void makeSound() const = 0;  /* Pure Virtual Function */
    
    virtual void eat() const  /* Virtual Function */
    {
        std::cout << m_name << " is eating." << std::endl;
    }

    friend void showInfo(const Animal& other); /* Friend Function */

    static int getCount()
    {
        return count;
    }
   
};

void showInfo(const Animal& other)
{
    std::cout << "Animal info-> " << "name " << other.m_name << " and age " << other.m_age << std::endl;
    std::cout << other.m_name << (other.m_healthy ? " is healthy" : " is sick") << std::endl;
}

int Animal::count = 0;

class Lion final : public Animal
{
public:
    Lion(std::string name, int age, bool healthy)
        :Animal(std::move(name), age, healthy)
    {

    }

    void makeSound() const override
    {
        std::cout << m_name << " makes roar" << std::endl;
    }

    void eat() const override
    {
        std::cout << m_name << " eats meat" << std::endl;
    }
};

class Parrot : public Animal
{
public:
    Parrot(std::string name, int age, bool healthy)
        :Animal(std::move(name), age, healthy)
    {

    }

    void makeSound() const override
    {
        std::cout << m_name << " makes squawk" << std::endl;
    }

    void eat() const override
    {
        std::cout << m_name << " eats carrots" << std::endl;
    }
};

class Elephant : public Animal
{
public:
    Elephant(std::string name, int age, bool healthy)
        :Animal(std::move(name), age, healthy)
    {

    }

    void makeSound() const override
    {
        std::cout << m_name << " makes trumpet" << std::endl;
    }

    void eat() const override
    {
        std::cout << m_name << " eats plants" << std::endl;
    }
};

class Staff
{
protected:
    std::string name {};
    std::string job {};
    int workingHours {};

public:
    Staff() = default;

    Staff(std::string n, std::string j, int wH)
        : name{ n }
        , job{ j }
        , workingHours{ wH }
    {

    }

    std::string getName()
    {
        return name;
    }

    std::string getJob()
    {
        return job;
    }

    int getWorkingHours()
    {
        return workingHours;
    }

    virtual void displayInfo() const = 0;

    virtual void assignedAnimal(std::shared_ptr<Animal> animal){}
    
    virtual void listAssignedAnimals() const {}

    virtual void checkAnimal(std::shared_ptr<Animal> animal){}
    
    virtual void listTreatedAnimals() const {}
    
    virtual ~Staff() = default;
};

class Keeper : public Staff
{
private:
    std::vector < std::shared_ptr<Animal>> assignedAnimals; /* Smart pointer for managing memory automatically */
public:
    Keeper(std::string n, std::string j, int wH)
        :Staff(n, j, wH)
    {

    }

    /* Function to assign an animal to a certain keeper */
    void assignedAnimal(std::shared_ptr<Animal> animal) override
    {
        assignedAnimals.push_back(animal);
    }

    /* Function to list the assigned animals to a certain keeper */
    void listAssignedAnimals() const override
    {
        if (assignedAnimals.empty())
        {
            std::cout << "No Animals assigned yet" << std::endl;
        }
        else
        {
            for (const auto& a : assignedAnimals)
            {
                a->getName();
            }
        }
        
    }

    void displayInfo() const override
    {
        std::cout << "Name: " << name << "    Role: " << job << "    Working hours: " << workingHours << std::endl;
    }
};

class Vet : public Staff
{
private:
    std::vector < std::shared_ptr<Animal>> treatedAnimals; /* STL container (vector) */
public:
    Vet(std::string n, std::string j, int wH)
        :Staff(n, j, wH)
    {

    }

    /* Function to check if the animal is sick (need treatment) or not. */
    void checkAnimal(std::shared_ptr<Animal> animal) override
    {
        std::cout << "Vet " << name << " is checking " << animal->getName() << std::endl;

        if (!animal->isHealthy())
        {
            std::cout << animal->getName() << " is sick" << " Starting treatment...." << std::endl;
            animal->setHealthy(true);
            std::cout << animal->getName() << " is now healthy" << std::endl;
        }
        else
        {
            std::cout << animal->getName() << " is already healthy" << std::endl;
        }

        treatedAnimals.push_back(animal);
    }

    void listTreatedAnimals() const override
    {
        if (treatedAnimals.empty()) /* STL iterator */
        {
            std::cout << "No Animals treated yet" << std::endl;
        }
        else
        {
            for (const auto& a : treatedAnimals)
            {
                a->getName();
            }
        }

    }

    void displayInfo() const override
    {
        std::cout << "Name: " << name << "    Role: " << job << "    Working hours: " << workingHours << std::endl;
    }
};

/* Template Class */
template <typename Animal, typename Staff>
class ZooManager
{
    std::vector<std::shared_ptr<Animal>> animals;
    std::vector<std::shared_ptr<Staff>> staffList;

public:
    ZooManager() = default;

    void addAnimal(std::shared_ptr<Animal> a)
    {
        animals.push_back(a);
    }
    
    void addStaff(std::shared_ptr<Staff> s)
    {
        staffList.push_back(s);
    }

    void showAllAnimals() const
    {
        for (const auto &a : animals)
        {
            showInfo(*a);
            a->makeSound();
            a->eat();
        }

        std::cout << "Total animals: " << animals.size() << std::endl;
    }

    void showAllStaff() const
    {
        for (const auto& s : staffList)
        {
            for (const auto& a : animals)
            {
                s->assignedAnimal(a);
                s->listAssignedAnimals();
                s->checkAnimal(a);
                s->listTreatedAnimals();
            }
            s->displayInfo();
        }

        std::cout << "Total Stafflist: " << staffList.size() << std::endl;
    }


    void sortByAge() /* STL algorthim */
    {
        sort(animals.begin(), animals.end(), [](const auto &a, const auto &b)
            {
                return a->getAge() < b->getAge();
            });
    }
};

/* Inline Function */
inline void printLine()
{
    std::cout << "================" << std::endl;
}

int main()
{
    /*
    Lion simba {"Simba" , 5, true};
    Animal& animal { simba };

    showInfo(animal);
    animal.makeSound();
    animal.eat();
    animal.getAge();

    Lion mofasa {"mofasa", 7, true};
    simba = mofasa;
    simba.makeSound();
    simba.eat();

    Parrot polly{ "Polly" , 2, false};
    polly.setAge(4);
    showInfo(polly);

    Elephant ele{"Ele" , 3, false};

    Animal* zoo[3] = { &simba, &polly, &ele };

    for(auto a : zoo)
    {
        a->makeSound();
        a->eat();
    }

    std::cout << "Is the Lion greater than the parrot? " << (simba > polly ? "Yes" : "No") << std::endl;
    */
    ZooManager<Animal, Staff> z;
    
    z.addAnimal(std::make_shared<Lion>("Lara", 1, true));
    z.addAnimal(std::make_shared<Parrot>("Paro", 3, false));

    z.addStaff(std::make_shared<Keeper>("Ali", "Keeper", 8));
    z.addStaff(std::make_shared<Vet>("Aya", "Vet", 7));

    printLine();
  
    z.showAllAnimals();
    z.showAllStaff();
    z.sortByAge();

    std::cout << "Total animals: " << Animal::getCount() << std::endl;
}

