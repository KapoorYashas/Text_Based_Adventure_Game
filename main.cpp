#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <random>
#include <algorithm>

// Base Character class
class Character {
protected:
std::string name;
int health;
int maxHealth;
int damage;

public:
Character(const std::string& n, int h, int d)
: name(n), health(h), maxHealth(h), damage(d) {}
virtual ~Character() = default;

// Virtual function for polymorphism
virtual std::string attack() = 0;

// Virtual function for taking damage
virtual void takeDamage(int dmg) {
    health -= dmg;
    if (health < 0) health = 0;
}

// Getters
std::string getName() const { return name; }
int getHealth() const { return health; }
int getMaxHealth() const { return maxHealth; }
int getDamage() const { return damage; }
bool isAlive() const { return health > 0; }

// Display health bar
std::string getHealthBar() const {
    int barLength = 20;
    int filledLength = (health * barLength) / maxHealth;
    std::string bar = "[";
    for (int i = 0; i < barLength; ++i) {
        if (i < filledLength) bar += "█";
        else bar += "░";
   }
    bar += "] " + std::to_string(health) + "/" + std::to_string(maxHealth);
    return bar;
}


};

// Player class inheriting from Character
class Player : public Character {
private:
std::vector<std::string> inventory;
int experience;
int level;

public:
Player(const std::string& n)
: Character(n, 100, 15), experience(0), level(1) {}


// Polymorphic attack function
std::string attack() override {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(damage - 3, damage + 5);
    int actualDamage = dis(gen);
 return name + " swings their sword for " + std::to_string(actualDamage) + " damage!";
}

void addItem(const std::string& item) {
    inventory.push_back(item);
    std::cout << "📦 Added " << item << " to inventory!\n";
}

void showInventory() const {
    std::cout << "\n🎒 Inventory:\n";
    if (inventory.empty()) {
        std::cout << "  Empty\n";
    } else {
        for (size_t i = 0; i < inventory.size(); ++i) {
            std::cout << "  " << i + 1 << ". " << inventory[i] << "\n";
        }
    }
}
std::vector<std::string> getInventory() const {
    return inventory;
}
void removeItem(const std::string& item) {
    auto it = std::remove(inventory.begin(), inventory.end(), item);
    if (it != inventory.end()) {
        inventory.erase(it, inventory.end());
        std::cout << "🗑️ Used " << item << " and removed it from your inventory.\n";
    }
}

void increaseDamage(int amount) {
    damage += amount;
    std::cout << "⚔️ Your attack power increases by " << amount << "!\n";
}

void addShieldBonus() {
    std::cout << "🛡️ Your defense increases temporarily!\n";
    // (Optional: You can add a defense stat if you want to track it)
}

void gainExperience(int exp) {
    experience += exp;
    std::cout << "✨ Gained " << exp << " experience!\n";
    
    // Level up check
    int expNeeded = level * 50;
    if (experience >= expNeeded) {
 level++;
        maxHealth += 20;
        health = maxHealth; // Full heal on level up
        damage += 5;
        experience -= expNeeded;
        std::cout << "🎉 Level up! You are now level " << level << "!\n";
        std::cout << "💪 Health increased to " << maxHealth << ", damage increased to " << damage << "!\n";
    }
}

void heal(int amount) {
    health = std::min(maxHealth, health + amount);
}

int getLevel() const { return level; }
int getExperience() const { return experience; }


};
// Goblin enemy class
class Goblin : public Character {
public:
    Goblin() : Character("Goblin", 30, 8) {}
    std::string attack() override {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(damage - 2, damage + 3);
        int actualDamage = dis(gen);
        return name + " slashes with rusty claws for " + std::to_string(actualDamage) + " damage!";
    }
};

// Orc enemy class
class Orc : public Character {
public:
    Orc() : Character("Orc", 50, 12) {}
    std::string attack() override {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(damage - 3, damage + 4);
        int actualDamage = dis(gen);
        return name + " smashes with a massive club for " + std::to_string(actualDamage) + " damage!";
    }
};

// Dragon boss class
class Dragon : public Character {
public:
    Dragon() : Character("Ancient Dragon", 120, 20) {}
    std::string attack() override {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> attackType(1, 3);
        std::uniform_int_distribution<> dis(damage - 5, damage + 8);
        int actualDamage = dis(gen);
        
        switch (attackType(gen)) {
            case 1:
                return name + " breathes fire for " + std::to_string(actualDamage) + " damage! 🔥";
            case 2:
                return name + " swipes with massive claws for " + std::to_string(actualDamage) + " damage! 🦅";
            case 3:
                return name + " roars and tail-whips for " + std::to_string(actualDamage) + " damage! 🐉";
            default:
                return name + " attacks for " + std::to_string(actualDamage) + " damage!";
        }
    }
};
// Room class for game world
class Room {
private:
std::string name;
std::string description;
std::vector<std::string> items;
std::unique_ptr<Character> enemy;
bool visited;

public:
Room(const std::string& n, const std::string& desc)
: name(n), description(desc), visited(false) {}


void setEnemy(std::unique_ptr<Character> e) {
    enemy = std::move(e);
}

void addItem(const std::string& item) {
    items.push_back(item);
}

std::string getName() const { return name; }
std::string getDescription() const { return description; }
bool hasEnemy() const { return enemy != nullptr && enemy->isAlive(); }
Character* getEnemy() const { return enemy.get(); }
bool isVisited() const { return visited; }
void setVisited(bool v) { visited = v; }

std::vector<std::string> getItems() const { return items; }
void removeItem(const std::string& item) {
    items.erase(std::remove(items.begin(), items.end(), item), items.end());
}


};

// Game class to manage the adventure
class AdventureGame {
private:
Player player;
std::vector<std::unique_ptr<Room>> rooms;
int currentRoom;
bool gameRunning;

public:
AdventureGame(const std::string& playerName)
: player(playerName), currentRoom(0), gameRunning(true) {
initializeRooms();
}


void initializeRooms() {
    // Create rooms
    auto forestEntrance = std::make_unique<Room>("Forest Entrance", 
        "You stand at the edge of a dark forest. Ancient trees loom overhead.");
    forestEntrance->addItem("Health Potion");
    forestEntrance->setEnemy(std::make_unique<Goblin>());
    
    auto deepWoods = std::make_unique<Room>("Deep Woods", 
        "The forest grows denser. Strange sounds echo from the shadows.");
    deepWoods->addItem("Iron Shield");
    deepWoods->addItem("Health Potion");
    deepWoods->setEnemy(std::make_unique<Orc>());
    
    auto dragonLair = std::make_unique<Room>("Dragon's Lair", 
        "You enter a massive cavern filled with treasure. A dragon sleeps on a pile of gold!");
    dragonLair->addItem("Legendary Sword");
    dragonLair->addItem("Dragon's Treasure");
    dragonLair->setEnemy(std::make_unique<Dragon>());
     rooms.push_back(std::move(forestEntrance));
    rooms.push_back(std::move(deepWoods));
    rooms.push_back(std::move(dragonLair));
}
void useItem() {
    std::cout << "\n🎒 Choose an item to use:\n";
    player.showInventory();
    
    std::cout << "Enter item number: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore();

    std::vector<std::string> items = player.getInventory(); // we’ll need a getter for inventory
    if (choice < 1 || choice > (int)items.size()) {
        std::cout << "Invalid choice.\n";
        return;
    }

    std::string item = items[choice - 1];

    if (item == "Health Potion") {
        player.heal(50);
        std::cout << "🧪 You drink a Health Potion and restore 50 HP!\n";
        player.removeItem(item);
    } 
    else if (item == "Iron Shield") {
        std::cout << "🛡️ You equip the Iron Shield! Damage taken reduced in next combat.\n";
        player.addShieldBonus();  // optional feature, see below
        player.removeItem(item);
    } 
    else if (item == "Legendary Sword") {
        std::cout << "⚔️ You wield the Legendary Sword! Damage increased by 10!\n";
        player.increaseDamage(10);
        player.removeItem(item);
    } 
    else {
        std::cout << "You can't use that item right now.\n";
    }
}

void displayRoom() {
    Room* room = rooms[currentRoom].get();
    
    std::cout << "\n" << std::string(50, '=') << "\n";
    std::cout << "📍 " << room->getName() << "\n";
    std::cout << std::string(50, '=') << "\n";
    std::cout << room->getDescription() << "\n";
    
    if (!room->isVisited()) {
        room->setVisited(true);
        if (!room->getItems().empty()) {
            std::cout << "\n💎 Items here: ";
            for (const auto& item : room->getItems()) {
                std::cout << item << " ";
            }
            std::cout << "\n";
        }
    }
    
    if (room->hasEnemy()) {
        std::cout << "\n⚔  A " << room->getEnemy()->getName() << " blocks your path!\n";
    }
}

void combat(Character* enemy) {
    std::cout << "\n🥊 Combat begins!\n";
    
    while (player.isAlive() && enemy->isAlive()) {
        // Display status
        std::cout << "\n" << player.getName() << " " << player.getHealthBar() << "\n";
        std::cout << enemy->getName() << " " << enemy->getHealthBar() << "\n";
        
        std::cout << "\nChoose action: (1) Attack (2) Defend: ";
        int choice;
        std::cin >> choice;
        
        if (choice == 1) {
            // Player attacks
            std::string attackMsg = player.attack();
            std::cout << "\n" << attackMsg << "\n";
            enemy->takeDamage(player.getDamage());
            
            if (!enemy->isAlive()) {
                std::cout << "💀 " << enemy->getName() << " is defeated!\n";
                player.gainExperience(enemy->getMaxHealth() / 2);
                break;
            }
            
             // Enemy counter-attacks
            std::string enemyAttackMsg = enemy->attack();
            std::cout << enemyAttackMsg << "\n";
            player.takeDamage(enemy->getDamage());
        } else {
            // Player defends (takes half damage)
            std::cout << "\n🛡  " << player.getName() << " raises their guard!\n";
            std::string enemyAttackMsg = enemy->attack();
            std::cout << enemyAttackMsg << "\n";
            player.takeDamage(enemy->getDamage() / 2);
            std::cout << "Damage reduced by defense!\n";
        }
        
        if (!player.isAlive()) {
            std::cout << "\n💀 You have been defeated! Game Over.\n";
            gameRunning = false;
            return;
        }
    }
}
void handleInput() {
    std::cout << "\nActions: (1) Move Forward (2) Check Inventory (3) Collect Items (4) Player Status (5) Quit (6) Use Item\n";
    std::cout << "Choose action: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(); // clear newline buffer

    switch (choice) {
        case 1:
            if (rooms[currentRoom]->hasEnemy()) {
                combat(rooms[currentRoom]->getEnemy());
            } else if (currentRoom < rooms.size() - 1) {
                currentRoom++;
                displayRoom();
            } else {
                std::cout << "\n🎉 Congratulations! You've completed the adventure!\n";
                std::cout << "You reached level " << player.getLevel() << " and defeated the dragon!\n";
                gameRunning = false;
            }
            break;

        case 2:
            player.showInventory();
            break;

        case 3: {
            Room* room = rooms[currentRoom].get();
            auto items = room->getItems();
            if (items.empty()) {
                std::cout << "No items to collect here.\n";
            } else {
                for (const auto& item : items) {
                    player.addItem(item);
                    if (item == "Health Potion") {
                        player.heal(30);
                        std::cout << "❤  Restored 30 health!\n";
                    }
                }
                for (const auto& item : items) {
                    room->removeItem(item);
                }
            }
            break;
        }

        case 4:
            std::cout << "\n👤 Player Status:\n";
            std::cout << "Name: " << player.getName() << "\n";
            std::cout << "Level: " << player.getLevel() << "\n";
            std::cout << "Experience: " << player.getExperience() << "\n";
            std::cout << "Health: " << player.getHealthBar() << "\n";
            std::cout << "Damage: " << player.getDamage() << "\n";
            break;

        case 5:
            std::cout << "Thanks for playing!\n";
            gameRunning = false;
            break;

        case 6:
            useItem();  // 👈 new function call
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
    }
}
void run() {
    std::cout << "\n🏰 Welcome to the Adventure, " << player.getName() << "!\n";
    displayRoom();

    while (gameRunning) {
        handleInput();
    }

    std::cout << "\n🏁 Game Over. Thanks for playing!\n";
}

};

int main() {
std::cout << "Enter your character's name: ";
std::string playerName;
std::getline(std::cin, playerName);


AdventureGame game(playerName);
game.run();
return 0;
}
