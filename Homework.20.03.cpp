#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Item {
    string Name;
public:
    Item(const string& name = "") : Name(name) {}
    string GetName() const { return Name; }
};

class ItemSlot {
    Item* item;
public:
    ItemSlot() : item(nullptr) {}
    void SetItem(Item* i) { item = i; }
    Item* GetItem() const { return item; }
};

class Inventory {
    int slots_num;
    ItemSlot* slots;
public:

    Inventory(int n = 5) : slots_num(n) {
        slots = new ItemSlot[slots_num];
    }
    ~Inventory() { delete[] slots; }

    void AddItem(Item* item, int pos) {
        if (pos >= 0 && pos < slots_num) {
            slots[pos].SetItem(item);
        }
    }

    void Print() const {
        cout << "Inventory: ";
        for (int i = 0; i < slots_num; i++) {
            if (slots[i].GetItem())
                cout << slots[i].GetItem()->GetName() << " | ";
            else
                cout << "[empty] | ";
        }
        cout << endl;
    }
};

class Actor {
public:
    virtual void Print() const = 0;
    virtual ~Actor() {}
};

class Character : public Actor {
    Inventory inventory;
    string name;
public:
    Character(const string& n, int slots = 5) : name(n), inventory(slots) {}
    Inventory& GetInventory() { return inventory; }

    void Print() const override {
        cout << "Character: " << name << endl;
        inventory.Print();
    }
};

class DroppedItem : public Actor {
    Item item;
public:
    DroppedItem(const string& name) : item(name) {}
    void Print() const override {
        cout << "Dropped item: " << item.GetName() << endl;
    }
};

class Scene {
    vector<Actor*> actors;
public:
    void AddActor(Actor* actor) {
        actors.push_back(actor);
    }

    void Print() const {
        cout << "Scene contains:" << endl;
        for (auto a : actors) {
            a->Print();
        }
    }
};

int main()
{

    Item sword("Sword");
    Item shield("Shield");

    Character hero("Knight", 3);
    hero.GetInventory().AddItem(&sword, 0);
    hero.GetInventory().AddItem(&shield, 1);

    DroppedItem potion("Health Potion");

    Scene scene;
    scene.AddActor(&hero);
    scene.AddActor(&potion);

    scene.Print();

    return 0;
}
