#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;


class Character {
private:
    string name;
    int health;
    int strength;

public:
    Character(string n = "Unknown", int h = 100, int s = 10) {
        name = n;
        health = h;
        strength = s;
    }

    void display() {
        cout << "Name: " << name << ", Health: " << health << ", Strength: " << strength << endl;
    }

    Character operator + (Character c) {
        string combinedName = name + "-" + c.name;   
        int combinedHealth = health + c.health;
        int combinedStrength = strength + c.strength;
        return Character(combinedName, combinedHealth, combinedStrength);
    }

    Character operator - (Character c) {
        string newName = name + "_vs_" + c.name;
        int newHealth = health - c.strength;
        if (newHealth < 0) newHealth = 0;
        int newStrength = strength;
        return Character(newName, newHealth, newStrength);
    }

    bool operator == (Character c) {
        return (name == c.name && health == c.health && strength == c.strength);
    }
};


float area(int s) {
    return s * s;
}
float area(int b, int l) {
    return b * l;
}
float area(float b1, float h) {
    return 0.5 * b1 * h;
}
float area(float r) {
    return 3.14 * r * r;
}


class Monster {
public:
    string type;
    int health;
    int attackPower;
    Monster(string t) {
        type = t;
        health = 50 + rand() % 20;    
        attackPower = 8 + rand() % 5;  
    }
    void attack(class Hero &h);
    void showStats() {
        cout << type << "'s HP: " << health << "\n";
    }
};

class Hero {
public:
    string name;
    int health;
    int attackPower;
    int level;
    int xp;
    Hero(string n) {
        name = n;
        health = 100;
        attackPower = 15;
        level = 1;
        xp = 0;
    }
    void attack(Monster &m) {
        int damage = rand() % attackPower + 1;
        cout << name << " attacks " << m.type << " for " << damage << " damage!\n";
        m.health -= damage;
    }
};


class Room {
private:
    string description;
    int difficulty;
    static int roomCount;

public:
    Room() {
        description = "An empty, dark room.";
        difficulty = 1;
        roomCount++;
    }

    Room(string desc, int diff) {
        description = desc;
        difficulty = diff;
        roomCount++;
    }

    static int getRoomCount() {
        return roomCount;
    }

    bool enterRoom() {
        cout << "\nYou are in: " << description << endl;
        cout << "Difficulty: " << difficulty << endl;
        return difficulty < 5;
    }
};
int Room::roomCount = 0;


class CharacterInfo {
protected:
    string name;
    int level;

public:
    CharacterInfo(string n = "Unknown", int l = 1) {
        name = n;
        level = l;
    }
};

class CharacterStats {
protected:
    int health;
    int power;

public:
    CharacterStats(int h = 100, int p = 10) {
        health = h;
        power = p;
    }
};

class HeroMI : public CharacterInfo, public CharacterStats {
public:
    HeroMI(string n = "Unknown", int l = 1, int h = 100, int p = 10)
        : CharacterInfo(n, l), CharacterStats(h, p) {}

    void display() const {
        cout << "Hero -> Name: " << name << ", Level: " << level
             << ", Health: " << health << ", Power: " << power << endl;
    }
};


class HeroUnary {
    int id;
    int level;
    int health;

public:
    HeroUnary(int i = 0, int l = 1, int h = 100) {
        id = i;
        level = l;
        health = h;
    }

    void operator++() {
        level++;
        cout << "Hero " << id << " leveled up! New Level: " << level << endl;
    }

    void operator--() {
        health -= 1;
        if (health < 0) health = 0;
        cout << "Hero " << id << " took damage! Health: " << health << endl;
    }

    void display() {
        cout << "Hero " << id 
             << " | Level: " << level 
             << " | Health: " << health << endl;
    }
};

int main() {
    srand(static_cast<unsigned int>(time(0))); // Seed for random number generation
    int choice;
    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Character Operations\n";
        cout << "2. Area Calculations\n";
        cout << "3. Monster and Hero Battle\n";
        cout << "4. Room Exploration\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                Character hero1("Hero1", 100, 20);
                Character hero2("Hero2", 80, 15);
                Character combinedHero = hero1 + hero2;
                combinedHero.display();
                break;
            }
            case 2: {
                cout << "Area of square: " << area(5) << endl;
                cout << "Area of rectangle: " << area(5, 10) << endl;
                cout << "Area of triangle: " << area(5.0f, 10.0f) << endl;
                cout << "Area of circle: " << area(7.0f) << endl;
                break;
            }
            case 3: {
                Hero hero("Hero", 100, 15);
                Monster monster("Dragon");
                hero.attack(monster);
                monster.showStats();
                break;
            }
            case 4: {
                Room room("Dark Cave", 3);
                room.enterRoom();
                break;
            }
            case 5:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}