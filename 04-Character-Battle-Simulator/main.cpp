
/*
    ============================================================
                 MINI PROJECT 4: CHARACTER BATTLE SIMULATOR
    ============================================================

    Description:
    A turn-based battle simulation between two characters:
    Warrior and Mage.

    Character abilities:
    1. Warrior:
       - Starting HP: 100
       - Attack Power: 12
       - Performs a critical hit (double damage) every third attack.

    2. Mage:
       - Starting HP: 80
       - Attack Power: 10
       - Uses a Fireball attack that adds 5 bonus damage.

    Game Rules:
    - The Warrior attacks first in every round.
    - The Mage attacks only if still alive.
    - The battle continues until one character is defeated.
    - The character with remaining HP wins.

    Concepts Practiced:
    - Classes and Objects
    - Encapsulation
    - Inheritance
    - Polymorphism
    - Constructors
    - Virtual Functions
    - Function Overriding
    - References
    - Loops and Conditional Statements

    ============================================================
*/

#include <iostream>
#include <string>

using namespace std;


// ============================================================
// 1. BASE CLASS: CHARACTER
// ============================================================
// This class represents a general game character.
//
// It contains common attributes and behaviours that can be
// shared by different character types, such as Warrior and Mage.
//
// Encapsulation is used by keeping attributes private and
// providing public getter and setter methods.
// ============================================================

class Character {

private:

    string name;       // Character's name
    int hp;            // Character's current health points
    int attackPower;   // Character's basic attack damage


public:

    // --------------------------------------------------------
    // Constructor
    // Initializes a character with a name, HP and attack power.
    // --------------------------------------------------------

    Character(const string& n, int h, int p)
        : name(n),
          hp(h > 0 ? h : 0),
          attackPower(p > 0 ? p : 0) {
    }


    // Virtual destructor:
    // Allows safe destruction of derived objects through
    // a base-class pointer.
    virtual ~Character() = default;


    // --------------------------------------------------------
    // GETTER METHODS
    // These methods allow access to private attributes.
    // --------------------------------------------------------

    string getName() const {
        return name;
    }

    int getHp() const {
        return hp;
    }

    int getAttackPower() const {
        return attackPower;
    }


    // --------------------------------------------------------
    // SETTER METHOD
    // Updates HP while preventing negative health values.
    // --------------------------------------------------------

    void setHp(int h) {

        if (h < 0) {
            hp = 0;
        }
        else {
            hp = h;
        }
    }


    // --------------------------------------------------------
    // TAKE DAMAGE
    // Reduces the character's HP when attacked.
    // --------------------------------------------------------

    void takeDamage(int damage) {

        // Only positive damage can reduce health.
        if (damage > 0) {
            setHp(hp - damage);
        }
    }


    // --------------------------------------------------------
    // CHECK IF ALIVE
    // Returns true if HP is greater than zero.
    // Otherwise, the character is defeated.
    // --------------------------------------------------------

    bool isAlive() const {
        return hp > 0;
    }


    // --------------------------------------------------------
    // DISPLAY CHARACTER STATUS
    // Shows the character's name and current HP.
    // --------------------------------------------------------

    void display() const {

        cout << getName()
             << " - HP: " << hp << endl;
    }


    // --------------------------------------------------------
    // VIRTUAL ATTACK METHOD
    // Provides the default attack behaviour.
    //
    // Derived classes can override this method to implement
    // their own special attacks.
    // --------------------------------------------------------

    virtual void attack(Character& target) {

        cout << name << " attacks "
             << target.getName()
             << " for " << attackPower
             << " damage." << endl;

        // Apply damage to the opponent.
        target.takeDamage(attackPower);
    }

};


// ============================================================
// 2. DERIVED CLASS: WARRIOR
// ============================================================
// Warrior inherits common properties and methods from Character.
//
// Special Ability:
// Every third attack is a critical hit that deals double damage.
// ============================================================

class Warrior : public Character {

private:

    int turnCount;   // Counts how many times the Warrior attacks


public:

    // --------------------------------------------------------
    // Constructor
    // Warrior starts with 100 HP and 12 attack power.
    // --------------------------------------------------------

    Warrior(const string& n)
        : Character(n, 100, 12),
          turnCount(0) {
    }


    // --------------------------------------------------------
    // OVERRIDE ATTACK METHOD
    // Replaces the default attack with the Warrior's special
    // critical-hit ability.
    // --------------------------------------------------------

    void attack(Character& target) override {

        // Increase the attack counter.
        turnCount++;

        // Start with the normal attack power.
        int damage = getAttackPower();


        // Check whether this is every third attack.
        if (turnCount % 3 == 0) {

            // Double the damage for a critical hit.
            damage *= 2;

            cout << getName()
                 << " lands a CRITICAL HIT on "
                 << target.getName()
                 << " for " << damage
                 << " damage!" << endl;

        }
        else {

            // Normal Warrior attack.
            cout << getName()
                 << " strikes " << target.getName()
                 << " for " << damage
                 << " damage." << endl;
        }


        // Apply the calculated damage to the target.
        target.takeDamage(damage);
    }

};


// ============================================================
// 3. DERIVED CLASS: MAGE
// ============================================================
// Mage inherits from the Character base class.
//
// Special Ability:
// Mage uses a Fireball attack that deals 5 additional damage.
// ============================================================

class Mage : public Character {

public:

    // --------------------------------------------------------
    // Constructor
    // Mage starts with 80 HP and 10 basic attack power.
    // --------------------------------------------------------

    Mage(const string& n)
        : Character(n, 80, 10) {
    }


    // --------------------------------------------------------
    // OVERRIDE ATTACK METHOD
    // Implements the Mage's special Fireball attack.
    // --------------------------------------------------------

    void attack(Character& target) override {

        // Add 5 bonus damage to the basic attack power.
        int damage = getAttackPower() + 5;


        // Display the special attack message.
        cout << getName()
             << " casts a FIREBALL on "
             << target.getName()
             << " for " << damage
             << " damage!" << endl;


        // Apply Fireball damage to the opponent.
        target.takeDamage(damage);
    }

};


// ============================================================
// 4. BATTLE TURN FUNCTION
// ============================================================
// Executes one complete attack.
//
// Parameters:
// attacker - Character who performs the attack.
// defender - Character who receives the attack.
//
// Both parameters are references to Character objects.
//
// Because attack() is virtual, the correct derived-class
// attack method is selected at runtime (polymorphism).
// ============================================================

void turn(Character& attacker, Character& defender) {

    // The attacker performs its attack.
    attacker.attack(defender);

    // Display the defender's updated health.
    defender.display();
}


// ============================================================
// 5. MAIN FUNCTION
// ============================================================
// Program execution starts here.
//
// Creates the Warrior and Mage, runs the battle round by round,
// and displays the winner when the battle ends.
// ============================================================

int main() {


    // --------------------------------------------------------
    // CREATE CHARACTER OBJECTS
    // --------------------------------------------------------

    Warrior warrior("Conan");
    Mage mage("Merlin");


    // Stores the current round number.
    int round = 1;


    // --------------------------------------------------------
    // DISPLAY GAME INTRODUCTION
    // --------------------------------------------------------

    cout << "========================================" << endl;
    cout << "       CHARACTER BATTLE SIMULATOR       " << endl;
    cout << "========================================" << endl;


    cout << "\nCHARACTER INFORMATION" << endl;

    cout << "----------------------------------------" << endl;

    cout << warrior.getName()
         << " | Warrior | HP: " << warrior.getHp()
         << " | Attack: " << warrior.getAttackPower()
         << endl;

    cout << mage.getName()
         << " | Mage | HP: " << mage.getHp()
         << " | Attack: " << mage.getAttackPower() + 5
         << " (Fireball)" << endl;

    cout << "----------------------------------------" << endl;

    cout << "\nThe battle begins!" << endl;


    // --------------------------------------------------------
    // BATTLE LOOP
    // Continues while both characters are alive.
    // --------------------------------------------------------

    while (warrior.isAlive() && mage.isAlive()) {


        // Display the current round.
        cout << "\n========== ROUND "
             << round
             << " ==========" << endl;


        // ----------------------------------------------------
        // WARRIOR'S TURN
        // Warrior always attacks first.
        // ----------------------------------------------------

        turn(warrior, mage);


        // ----------------------------------------------------
        // MAGE'S TURN
        // Mage attacks only if still alive after the Warrior's
        // attack.
        // ----------------------------------------------------

        if (mage.isAlive()) {

            turn(mage, warrior);
        }


        // Move to the next round.
        round++;
    }


    // --------------------------------------------------------
    // DISPLAY FINAL BATTLE RESULT
    // --------------------------------------------------------

    cout << "\n========================================" << endl;
    cout << "              BATTLE OVER               " << endl;
    cout << "========================================" << endl;


    // Check which character survived.
    if (warrior.isAlive()) {

        cout << "\nWINNER: " << warrior.getName()
             << " (Warrior)!" << endl;

    }
    else {

        cout << "\nWINNER: " << mage.getName()
             << " (Mage)!" << endl;
    }


    // --------------------------------------------------------
    // DISPLAY FINAL HEALTH STATUS
    // --------------------------------------------------------

    cout << "\nFINAL CHARACTER STATUS" << endl;

    cout << "----------------------------------------" << endl;

    warrior.display();
    mage.display();

    cout << "----------------------------------------" << endl;


    cout << "\nThank you for playing!" << endl;


    return 0;
}
