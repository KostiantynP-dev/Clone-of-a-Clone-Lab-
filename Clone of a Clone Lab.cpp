#include <iostream>
#include <string>
#include <random>
#include <iomanip>

class Person {
private:
    std::string name;
    double height;
    int age;
    int clone_depth;

    static std::mt19937& rng() {
        static std::mt19937 gen{ std::random_device{}() };
        return gen;
    }

    static bool becomes_deformed(int depth) {
        if (depth <= 0) return false;
        double p = 0.1 * depth;
        if (p > 1.0) p = 1.0;
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(rng()) < p;
    }

    void deform() {
        // Mark name visibly
        name += "_deformed";

        // Slightly perturb height and age
        std::uniform_real_distribution<double> hdist(-10.0, 10.0);
        std::uniform_int_distribution<int> adist(-5, 5);

        height += hdist(rng());
        age += adist(rng());

        if (age < 0) age = 0;
        if (height < 0.0) height = 0.0;
    }

public:
    Person(const std::string& n, double h, int a)
        : name(n), height(h), age(a), clone_depth(0) {
    }

    Person(const Person& other)
        : name(other.name),
          height(other.height),
          age(other.age),
          clone_depth(other.clone_depth + 1)
    {
        if (becomes_deformed(clone_depth)) {
            deform();
        }
    }

    Person& operator=(const Person& other) {
        if (this == &other) return *this;
        name = other.name;
        height = other.height;
        age = other.age;
        clone_depth = other.clone_depth + 1;
        if (becomes_deformed(clone_depth)) {
            deform();
        }
        return *this;
    }

    void print() const {
        std::cout << std::fixed << std::setprecision(2)
                  << "Name: " << name
                  << ", Height: " << height
                  << ", Age: " << age
                  << ", Clone depth: " << clone_depth
                  << '\n';
    }
};

int main() {
    // Demonstration: create original and make several clones
    Person original("Alice", 165.0, 30);
    std::cout << "Original:\n";
    original.print();

    // First-level copy via copy constructor
    Person copy1 = original;
    std::cout << "Copy 1 (constructor):\n";
    copy1.print();

    // Second-level copy (copy of a copy)
    Person copy2 = copy1;
    std::cout << "Copy 2 (constructor of copy1):\n";
    copy2.print();

    // Assignment copy
    Person assigned("Temp", 170.0, 25);
    assigned = copy2;
    std::cout << "Assigned (copy2 assigned to temp):\n";
    assigned.print();

    return 0;
}               