#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

//________________________
// 1. Animal Base Class & Inheritance Tree
//________________________

class Animal
{
protected:
    string species;
    string gender; // "male" or "female"
    int age;       // Age in months (starts at 0)
    bool alive;

public:
    Animal(string sp, string gen, int a = 0)
        : species(sp), gender(gen), age(a), alive(true)
    {
    }

    virtual ~Animal()
    {
    }

    // Pure virtual functions implemented by category/species subclasses
    virtual int getBreedInterval() const = 0;
    virtual int getMaxLifespan() const = 0;

    string getSpecies() const
    {
        return species;
    }

    string getGender() const
    {
        return gender;
    }

    int getAge() const
    {
        return age;
    }

    bool isAlive() const
    {
        return alive;
    }

    void ageOneMonth()
    {
        if (alive)
        {
            age++;
        }
    }

    void markDead()
    {
        alive = false;
    }

    bool canGiveBirth() const
    {
        if (!alive || gender != "female")
        {
            return false;
        }

        int interval = getBreedInterval();
        return (age > 0 && age % interval == 0);
    }

    virtual void printInfo(int id) const
    {
        cout << "Animal #" << id << ": I am a " << gender << " "
             << species << ", " << age << " months old\n";
    }
};

// Category Subclasses
class Mammal : public Animal
{
public:
    Mammal(string sp, string gen, int a = 0)
        : Animal(sp, gen, a)
    {
    }

    int getBreedInterval() const override
    {
        return 12; // Female mammals give birth once every 12 months
    }
};

class Bird : public Animal
{
public:
    Bird(string sp, string gen, int a = 0)
        : Animal(sp, gen, a)
    {
    }

    int getBreedInterval() const override
    {
        return 9; // Female birds give birth once every 9 months
    }
};

class Fish : public Animal
{
public:
    Fish(string sp, string gen, int a = 0)
        : Animal(sp, gen, a)
    {
    }

    int getBreedInterval() const override
    {
        return 6; // Female fish give birth once every 6 months
    }
};

// Concrete Species Subclasses
class Cat : public Mammal
{
public:
    Cat(string gen, int a = 0)
        : Mammal("cat", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 180;
    }
};

class Dog : public Mammal
{
public:
    Dog(string gen, int a = 0)
        : Mammal("dog", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 156;
    }
};

class Eagle : public Bird
{
public:
    Eagle(string gen, int a = 0)
        : Bird("eagle", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 240;
    }
};

class Parakeet : public Bird
{
public:
    Parakeet(string gen, int a = 0)
        : Bird("parakeet", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 96;
    }
};

class Goldfish : public Fish
{
public:
    Goldfish(string gen, int a = 0)
        : Fish("goldfish", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 120;
    }
};

class Shark : public Fish
{
public:
    Shark(string gen, int a = 0)
        : Fish("shark", gen, a)
    {
    }

    int getMaxLifespan() const override
    {
        return 300;
    }
};

//________________________
// 2. Linked List Node & Ark Manager Class
//________________________

struct AnimalNode
{
    Animal* data;
    AnimalNode* next;

    AnimalNode(Animal* a)
        : data(a), next(nullptr)
    {
    }
};

class Ark
{
private:
    AnimalNode* head;
    AnimalNode* tail;
    int population;
    int monthsElapsed;
    const int MAX_CAPACITY = 50;

    // Minor internal vector solely for monthly event recap messages
    vector<string> monthlyLog;

    // Helper factory to instantiate the right subclass from a species name
    Animal* createAnimal(string species, string gender, int age = 0)
    {
        if (species == "cat")
        {
            return new Cat(gender, age);
        }
        else if (species == "dog")
        {
            return new Dog(gender, age);
        }
        else if (species == "eagle")
        {
            return new Eagle(gender, age);
        }
        else if (species == "parakeet")
        {
            return new Parakeet(gender, age);
        }
        else if (species == "goldfish")
        {
            return new Goldfish(gender, age);
        }
        else if (species == "shark")
        {
            return new Shark(gender, age);
        }
        return nullptr;
    }

    void removeDeadAnimals()
    {
        while (head != nullptr && !head->data->isAlive())
        {
            AnimalNode* temp = head;
            head = head->next;
            delete temp->data;
            delete temp;
            population--;
        }

        if (head == nullptr)
        {
            tail = nullptr;
            return;
        }

        AnimalNode* curr = head;
        while (curr->next != nullptr)
        {
            if (!curr->next->data->isAlive())
            {
                AnimalNode* temp = curr->next;
                curr->next = temp->next;
                if (temp == tail)
                {
                    tail = curr;
                }
                delete temp->data;
                delete temp;
                population--;
            }
            else
            {
                curr = curr->next;
            }
        }
    }

public:
    Ark()
        : head(nullptr), tail(nullptr), population(0), monthsElapsed(0)
    {
    }

    ~Ark()
    {
        clearList();
    }

    void clearList()
    {
        AnimalNode* curr = head;
        while (curr != nullptr)
        {
            AnimalNode* nextNode = curr->next;
            delete curr->data;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        population = 0;
    }

    void addAnimal(Animal* a)
    {
        if (a == nullptr || population >= MAX_CAPACITY)
        {
            delete a;
            return;
        }

        AnimalNode* newNode = new AnimalNode(a);
        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
        population++;
    }

    // Initializes the starting 12 animals (1 male + 1 female of each species at 0 months)
    void setupStartingArk()
    {
        clearList();
        monthsElapsed = 0;
        monthlyLog.clear();

        addAnimal(new Cat("female", 0));
        addAnimal(new Cat("male", 0));
        addAnimal(new Dog("female", 0));
        addAnimal(new Dog("male", 0));
        addAnimal(new Eagle("female", 0));
        addAnimal(new Eagle("male", 0));
        addAnimal(new Parakeet("female", 0));
        addAnimal(new Parakeet("male", 0));
        addAnimal(new Goldfish("female", 0));
        addAnimal(new Goldfish("male", 0));
        addAnimal(new Shark("female", 0));
        addAnimal(new Shark("male", 0));
    }

    int getMonthsElapsed() const
    {
        return monthsElapsed;
    }

    int getPopulation() const
    {
        return population;
    }

    // Advances simulation by 1 month: aging, deaths, and births
    void advanceMonth()
    {
        monthsElapsed++;
        monthlyLog.clear();

        // 1. Age all animals and check mortality
        AnimalNode* curr = head;
        while (curr != nullptr)
        {
            Animal* a = curr->data;
            a->ageOneMonth();

            // Natural lifespan check or low (2%) monthly illness/accident chance
            int roll = rand() % 100;
            if (a->getAge() >= a->getMaxLifespan())
            {
                a->markDead();
                monthlyLog.push_back("A " + a->getGender() + " " + a->getSpecies() + " died of old age.");
            }
            else if (roll < 2)
            {
                a->markDead();
                monthlyLog.push_back("A " + a->getGender() + " " + a->getSpecies() + " died from illness.");
            }

            curr = curr->next;
        }

        removeDeadAnimals();

        // 2. Check births (only iterate over animals alive prior to this month's births)
        AnimalNode* originalTail = tail;
        curr = head;
        bool hitCapWarning = false;

        while (curr != nullptr)
        {
            Animal* parent = curr->data;
            if (parent->canGiveBirth())
            {
                if (population < MAX_CAPACITY)
                {
                    string babyGender = (rand() % 2 == 0) ? "male" : "female";
                    Animal* baby = createAnimal(parent->getSpecies(), babyGender, 0);
                    addAnimal(baby);
                    monthlyLog.push_back("A baby " + babyGender + " " + parent->getSpecies() + " was born!");
                }
                else if (!hitCapWarning)
                {
                    monthlyLog.push_back("Ark reached max capacity of 50 - no further births allowed.");
                    hitCapWarning = true;
                }
            }

            if (curr == originalTail)
            {
                break;
            }
            curr = curr->next;
        }

        // Display monthly event recap
        cout << "\n--- Month " << monthsElapsed << " Summary ---\n";
        if (monthlyLog.empty())
        {
            cout << "nothing happend. No births/deaths.\n";
        }
        else
        {
            for (size_t i = 0; i < monthlyLog.size(); i++)
            {
                cout << "* " << monthlyLog[i] << "\n";
            }
        }
    }

    // Option 2: Check full animal inventory
    void checkInventory() const
    {
        cout << "\n--- Ark Inventory (" << population << "/" << MAX_CAPACITY << " animals) ---\n";
        AnimalNode* curr = head;
        int index = 1;
        while (curr != nullptr)
        {
            curr->data->printInfo(index);
            curr = curr->next;
            index++;
        }
    }

    // Added Feature: Species Population & Breeding Readiness Dashboard
    void showSpeciesSummary() const
    {
        string allSpecies[6] = {"cat", "dog", "eagle", "parakeet", "goldfish", "shark"};
        cout << "\n--- Species Population & Breeding Summary ---\n";

        for (int i = 0; i < 6; i++)
        {
            int males = 0;
            int females = 0;
            AnimalNode* curr = head;

            while (curr != nullptr)
            {
                if (curr->data->getSpecies() == allSpecies[i])
                {
                    if (curr->data->getGender() == "male")
                    {
                        males++;
                    }
                    else
                    {
                        females++;
                    }
                }
                curr = curr->next;
            }

            cout << allSpecies[i] << ": " << (males + females)
                 << " total (" << males << "M / " << females << "F)";

            if (males == 0 && females == 0)
            {
                cout << " [EXTINCT]";
            }
            else if (males == 0 || females == 0)
            {
                cout << " [CANNOT REPRODUCE]";
            }
            else if (males + females <= 2)
            {
                cout << " [ENDANGERED]";
            }
            cout << "\n";
        }
    }

    // Checks win (36 months) or instant loss (extinction / unable to reproduce)
    // Returns: 0 = continue, 1 = win, -1 = lose
    int evaluateGameStatus(string& statusMessage) const
    {
        if (population == 0)
        {
            statusMessage = "GAME OVER: mission failed we'll get em next time";
            return -1;
        }

        string allSpecies[6] = {"cat", "dog", "eagle", "parakeet", "goldfish", "shark"};

        for (int i = 0; i < 6; i++)
        {
            int males = 0;
            int females = 0;
            AnimalNode* curr = head;

            while (curr != nullptr)
            {
                if (curr->data->getSpecies() == allSpecies[i])
                {
                    if (curr->data->getGender() == "male")
                    {
                        males++;
                    }
                    else
                    {
                        females++;
                    }
                }
                curr = curr->next;
            }

            if (males + females == 0)
            {
                statusMessage = "GAME OVER: The " + allSpecies[i] + " species has gone extinct!";
                return -1;
            }

            if (males == 0 || females == 0)
            {
                statusMessage = "GAME OVER: The " + allSpecies[i] + " species can no longer reproduce!";
                return -1;
            }
        }

        if (monthsElapsed >= 36)
        {
            statusMessage = "yay! 36 months have passsed with every species intact!";
            return 1;
        }

        return 0;
    }

    // Save current state to plain-text file
    bool saveGame(const string& filename) const
    {
        ofstream outFile(filename);
        if (!outFile.is_open())
        {
            return false;
        }

        outFile << monthsElapsed << " " << population << "\n";
        AnimalNode* curr = head;
        while (curr != nullptr)
        {
            outFile << curr->data->getSpecies() << " "
                    << curr->data->getGender() << " "
                    << curr->data->getAge() << "\n";
            curr = curr->next;
        }

        outFile.close();
        return true;
    }

    // Reload saved state from plain-text file
    bool loadGame(const string& filename)
    {
        ifstream inFile(filename);
        if (!inFile.is_open())
        {
            return false;
        }

        int savedMonths = 0;
        int savedCount = 0;
        if (!(inFile >> savedMonths >> savedCount))
        {
            return false;
        }

        clearList();
        monthsElapsed = savedMonths;
        monthlyLog.clear();

        for (int i = 0; i < savedCount; i++)
        {
            string sp;
            string gen;
            int a;
            if (inFile >> sp >> gen >> a)
            {
                addAnimal(createAnimal(sp, gen, a));
            }
        }

        inFile.close();
        return true;
    }
};

//________________________
// 3. Main Menu Loop
//________________________

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    Ark ark;
    ark.setupStartingArk();

    int choice = 0;
    bool running = true;

    while (running)
    {
        cout << "\nYou have been on the ark for " << ark.getMonthsElapsed()
             << " months. Would you like to:\n";
        cout << "1 - Let another month pass\n";
        cout << "2 - Check inventory\n";
        cout << "3 - Quit\n";
        cout << "4 - Species summary (Added Feature)\n";
        cout << "5 - Save game (Added Feature)\n";
        cout << "6 - Load saved game (Added Feature)\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1)
        {
            ark.advanceMonth();
            string endMsg;
            int status = ark.evaluateGameStatus(endMsg);
            if (status != 0)
            {
                cout << "\n_________________________\n";
                cout << endMsg << "\n";
                cout << "_________________________\n";
                running = false;
            }
        }
        else if (choice == 2)
        {
            ark.checkInventory();
        }
        else if (choice == 3)
        {
            cout << "Exiting Noah's Ark simulation. Goodbye!\n";
            running = false;
        }
        else if (choice == 4)
        {
            ark.showSpeciesSummary();
        }
        else if (choice == 5)
        {
            if (ark.saveGame("ark_save.txt"))
            {
                cout << "Game successfully saved to ark_save.txt!\n";
            }
            else
            {
                cout << "Error: Could not save game.\n";
            }
        }
        else if (choice == 6)
        {
            if (ark.loadGame("ark_save.txt"))
            {
                cout << "Game successfully loaded from ark_save.txt!\n";
            }
            else
            {
                cout << "Error: No valid save file found (ark_save.txt).\n";
            }
        }
        else
        {
            cout << "Please select a valid menu option (1-6).\n";
        }
    }

    return 0;
}