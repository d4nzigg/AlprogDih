#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>


#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib") 
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

using namespace std;


class Item {
protected:
    string name;
    string rarity;
    int rarityValue; 

public:
    Item(string n, string r, int val) : name(n), rarity(r), rarityValue(val) {}
    virtual ~Item() {}

    virtual void displayInfo() = 0;
    virtual string toJson() = 0;

    string getName() { return name; }
    string getRarity() { return rarity; }
    int getRarityValue() { return rarityValue; }
};


class Character : public Item {
private:
    string role;

public:
    Character(string n, string r, int val, string roleType) : Item(n, r, val), role(roleType) {}

    void displayInfo() override {
        cout << "[Character] " << name << " | Rarity: " << rarity << " | Role: " << role << endl;
    }

    string toJson() override {
        return "{\"type\":\"Character\", \"name\":\"" + name + "\", \"rarity\":\"" + rarity + "\", \"role\":\"" + role + "\"}";
    }
};

class Memory : public Item {
private:
    string type;

public:
    Memory(string n, string r, int val, string t) : Item(n, r, val), type(t) {}

    void displayInfo() override {
        cout << "[Memory] " << name << " | Rarity: " << rarity << " | Type: " << type << endl;
    }

    string toJson() override {
        return "{\"type\":\"Memory\", \"name\":\"" + name + "\", \"rarity\":\"" + rarity + "\", \"type\":\"" + type + "\"}";
    }
};


class Player {
private:
    string name;
    int pityCounter;
    vector<Item*> inventory;

public:
    Player(string n) : name(n), pityCounter(0) {}

    ~Player() {
        for (Item* item : inventory) {
            delete item;
        }
    }

    void addPity() { pityCounter++; }
    void resetPity() { pityCounter = 0; }
    int getPity() { return pityCounter; }

    void addItem(Item* item) {
        inventory.push_back(item);
    }

    void showInventory() {
        cout << "\n===== " << name << "'S INVENTORY =====\n";
        if (inventory.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }
        for (Item* item : inventory) {
            item->displayInfo(); 
        }
    }

    void searchInventory() {
        if (inventory.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        string target;
        cout << "Enter the exact item name to search (e.g., Himmel): ";
        cin.ignore();
        getline(cin, target);

        bool found = false;
        for (size_t i = 0; i < inventory.size(); i++) {
            if (inventory[i]->getName() == target) {
                cout << "\n[OK] ITEM FOUND AT SLOT " << i + 1 << ":\n";
                inventory[i]->displayInfo();
                found = true;
                break;
            }
        }
        if (!found) cout << "\n[X] Item '" << target << "' not found.\n";
    }

    void sortInventory() {
        int n = inventory.size();
        if (n == 0) {
            cout << "Inventory is empty!\n";
            return;
        }

        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                bool shouldSwap = false;
                if (inventory[j]->getRarityValue() < inventory[j + 1]->getRarityValue()) {
                    shouldSwap = true;
                }
                else if (inventory[j]->getRarityValue() == inventory[j + 1]->getRarityValue()) {
                    if (inventory[j]->getName() < inventory[j + 1]->getName()) {
                        shouldSwap = true;
                    }
                }
                if (shouldSwap) {
                    Item* temp = inventory[j];
                    inventory[j] = inventory[j + 1];
                    inventory[j + 1] = temp;
                }
            }
        }
        cout << "\n[OK] Inventory sorted by Rarity & Name (Descending)!\n";
    }

    string generateJSON() {
        string json = "{\n  \"playerName\": \"" + name + "\",\n";
        json += "  \"pityCounter\": " + to_string(pityCounter) + ",\n";
        json += "  \"inventory\": [\n";
        
        for (size_t i = 0; i < inventory.size(); i++) {
            json += "    " + inventory[i]->toJson();
            if (i < inventory.size() - 1) json += ",";
            json += "\n";
        }
        json += "  ]\n}";
        return json;
    }

 
    void sendDataToServer() {
        string jsonData = generateJSON();
        cout << "\n=== PREPARING TO SEND JSON ===\n";
        cout << jsonData << "\n";
        cout << "==============================\n";


        const char* SERVER_IP = "127.0.0.1"; 
        int PORT = 8080;

#ifdef _WIN32

        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            cout << "[X] WSAStartup failed.\n";
            return;
        }
#endif


        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            cout << "[X] Socket creation error.\n";
            return;
        }


        struct sockaddr_in serv_addr;
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(PORT);
        
        if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
            cout << "[X] Invalid address / Address not supported.\n";
            return;
        }

        cout << "Connecting to Server at " << SERVER_IP << ":" << PORT << "...\n";
        if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
            cout << "[X] Connection Failed. Make sure the server is running!\n";
            return;
        }

        send(sock, jsonData.c_str(), jsonData.length(), 0);
        cout << "[OK] JSON Data successfully sent to server!\n";


#ifdef _WIN32
        closesocket(sock);
        WSACleanup();
#else
        close(sock);
#endif
    }
};

Item* generateGachaDrop(bool pityActive) {
    int roll = rand() % 100 + 1;
    string commons[] = {"Sein", "Heither", "Eisen", "Flamme", "Serie", "Ubel", "Aura"};
    string superRares[] = {"Frieren", "Fern", "Stark", "Himmel"};
    string ultraRares[] = {"Frieren Yukata", "Frieren Mimic", "Hero's Party", "Frieren's Party"};
    
    if (roll <= (pityActive ? 5 : 3)) {
        return new Memory("Frieren's Magic", "Hyper Rare", 4, "Legendary Spell");
    } else if (roll <= (pityActive ? 20 : 15)) {
        return new Memory(ultraRares[rand() % 4], "Ultra Rare", 3, "Legendary Event");
    } else if (roll <= (pityActive ? 55 : 44)) {
        return new Character(superRares[rand() % 4], "Super Rare", 2, "Hero");
    } else {
        return new Character(commons[rand() % 7], "Common", 1, "Mage/Warrior");
    }
}

void pull(Player &p, int amount) {
    cout << "\n===== PULLING " << amount << "x =====\n";
    for (int i = 0; i < amount; i++) {
        bool pityActive = (p.getPity() >= 10);
        Item* droppedItem = generateGachaDrop(pityActive);
        
        droppedItem->displayInfo();
        p.addItem(droppedItem);

        if (droppedItem->getRarityValue() == 4) {
            p.resetPity();
            cout << "*** HYPER RARE JACKPOT! Pity Reset. ***\n";
        } else {
            p.addPity();
        }
    }
    cout << "Current Pity: " << p.getPity() << endl;
}


int main() {
    srand(time(0));
    string playerName;

    cout << "===== FRIEREN GACHA SYSTEM =====\n";
    cout << "Enter Player Name: ";
    getline(cin, playerName);

    Player player(playerName);
    int menu;

    do {
        cout << "\n==============================\n";
        cout << "1. Gacha Pull 1x\n";
        cout << "2. Gacha Pull 5x\n";
        cout << "3. View Inventory\n";
        cout << "4. Sort Inventory (Rarity & Name Descending)\n";
        cout << "5. Search Item by Name\n";
        cout << "6. Send Data to Server (JSON via Sockets)\n";
        cout << "7. Exit\n";
        cout << "Choose Menu: ";
        cin >> menu;

        switch(menu) {
            case 1: pull(player, 1); break;
            case 2: pull(player, 5); break;
            case 3: player.showInventory(); break;
            case 4: player.sortInventory(); break;
            case 5: player.searchInventory(); break;
            case 6: player.sendDataToServer(); break;
            case 7: cout << "\nJourney's End. Thank you for playing!\n"; break;
            default: cout << "\nInvalid Menu!\n";
        }
    } while(menu != 7);

    return 0;
}