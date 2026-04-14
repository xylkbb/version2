#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// ── PROTOTYPES ─────────────────────────────
void printDivider();
void printStats(string name, int hp, int maxHP, int attack, int level);
void takeDamage(int &hp, int dmg);
void heal(int &hp, int maxHP, int amount);
int rollDice(int sides);
int calcDamage(int baseAttack);
bool isAlive(int hp);

// ── MAIN ───────────────────────────────────
int main() {
    srand(time(0));

    // Player stats
    string playerName = "Hero";
    int playerHP = 100;
    int playerMaxHP = 100;
    int playerAtk = 10;
    int playerLevel = 1;

    // Enemy data
    string enemyNames[3] = {"Goblin", "Orc", "Skeleton"};
    int enemyMaxHPs[3]   = {40, 70, 55};
    int enemyAtks[3]     = {6, 10, 8};

    bool hasPotion = true;

    cout << "=== DUNGEON BATTLE START ===" << endl;
    printDivider();

    // Loop through enemies
    for (int e = 0; e < 3 && isAlive(playerHP); e++) {

        string enemyName = enemyNames[e];
        int enemyHP = enemyMaxHPs[e];
        int enemyMaxHP = enemyMaxHPs[e];
        int enemyAtk = enemyAtks[e];

        cout << "\nA wild " << enemyName << " appears!" << endl;
        printDivider();

        int round = 1;

        // Battle loop
        while (isAlive(playerHP) && isAlive(enemyHP)) {

            cout << "\n=== Round " << round << " ===" << endl;

            printStats(playerName, playerHP, playerMaxHP, playerAtk, playerLevel);
            printStats(enemyName, enemyHP, enemyMaxHP, enemyAtk, 1);
            printDivider();

            // Potion system
            if (hasPotion && playerHP < (playerMaxHP * 0.4)) {
                heal(playerHP, playerMaxHP, 35);
                hasPotion = false;
                cout << "You drink a healing potion! HP is now " << playerHP << endl;
            }

            // Player attack
            int playerDmg = calcDamage(playerAtk);
            bool isCrit = (rollDice(10) <= 2); // 20%

            if (isCrit) playerDmg *= 2;

            takeDamage(enemyHP, playerDmg);

            if (isCrit)
                cout << "*** CRITICAL HIT! You deal " << playerDmg << " damage! ***" << endl;
            else
                cout << "You deal " << playerDmg << " damage." << endl;

            if (!isAlive(enemyHP)) break;

            // Enemy attack
            bool dodged = (rollDice(20) <= 3); // 15%

            if (dodged) {
                cout << "You dodged the attack!" << endl;
            } else {
                int enemyDmg = calcDamage(enemyAtk);
                takeDamage(playerHP, enemyDmg);
                cout << enemyName << " deals " << enemyDmg << " damage!" << endl;
            }

            round++;
        }

        if (isAlive(playerHP)) {
            cout << "\n" << enemyName << " defeated!" << endl;
            if (e < 2) cout << "Another enemy approaches..." << endl;
        }
    }

    // Outcome
    printDivider();
    if (isAlive(playerHP)) {
        cout << "ALL ENEMIES DEFEATED! YOU WIN!" << endl;
    } else {
        cout << "You have fallen in the dungeon..." << endl;
    }

    return 0;
}

// ── FUNCTIONS ─────────────────────────────

void printDivider() {
    cout << "----------------------------------------" << endl;
}

void printStats(string name, int hp, int maxHP, int attack, int level) {
    cout << "[" << name << "] HP: " << hp << "/" << maxHP
         << " ATK: " << attack
         << " LVL: " << level << endl;
}

void takeDamage(int &hp, int dmg) {
    hp -= dmg;
    if (hp < 0) hp = 0;
}

void heal(int &hp, int maxHP, int amount) {
    hp += amount;
    if (hp > maxHP) hp = maxHP;
}

int rollDice(int sides) {
    return rand() % sides + 1;
}

int calcDamage(int baseAttack) {
    return baseAttack + rollDice(6);
}

bool isAlive(int hp) {
    return hp > 0;
}