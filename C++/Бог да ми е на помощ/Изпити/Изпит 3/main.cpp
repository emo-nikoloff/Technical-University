#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

const string FERTILIZE_TASK = "Fertilize";
const string WATER_TASK = "Water";

class Plant
{
private:
    int id;
    string name;
    string type;
    vector<pair<string, int>> careTasks;

protected:
    bool increaseCareTaskPercent(const string &taskName, int taskMaxPercent)
    {
        for (pair<string, int> &task : careTasks)
        {
            if (task.first == taskName)
            {
                if (task.second + 10 <= taskMaxPercent)
                {
                    task.second += 10;

                    return true;
                }

                return false;
            }
        }

        return false;
    }

public:
    Plant(int id, const string &name, const string &type)
        : id(id), name(name), type(type), careTasks({{FERTILIZE_TASK, 0}, {WATER_TASK, 0}})
    {
    }

    int getId() const
    {
        return id;
    }

    virtual void fertilize() = 0;
    virtual void water() = 0;

    virtual void print(ostream &out) const
    {
        out << "---Plant Info---" << '\n';
        out << "Id: " << id << '\n';
        out << "Name: " << name << '\n';
        out << "Type: " << type << '\n';
        out << "Care tasks: " << '\n';

        for (const pair<string, int> &task : careTasks)
        {
            out << '-' << task.first << ": " << task.second << '%' << '\n';
        }
    }

    friend ostream &operator<<(ostream &out, const Plant &plant)
    {
        plant.print(out);
        return out;
    }

    virtual ~Plant() = default;
};

class FloweringPlant : public Plant
{
private:
    string color;

public:
    FloweringPlant(int id, const string &name, const string &type, const string &color)
        : Plant(id, name, type), color(color)
    {
    }

    void fertilize() override
    {
        if (increaseCareTaskPercent(FERTILIZE_TASK, 60))
        {
            cout << "Plant fertilized successfully!" << '\n';
        }
        else
        {
            cout << "Maximum fertilization level reached!" << '\n';
        }
    }

    void water() override
    {
        if (increaseCareTaskPercent(WATER_TASK, 50))
        {
            cout << "Plant watered successfully!" << '\n';
        }
        else
        {
            cout << "Maximum watering level reached!" << '\n';
        }
    }

    void print(ostream &out) const override
    {
        Plant::print(out);
        out << "Color: " << color << '\n';
    }
};

class TreePlant : public Plant
{
private:
    double height;

public:
    TreePlant(int id, const string &name, const string &type, double height)
        : Plant(id, name, type), height(height)
    {
    }

    void fertilize() override
    {
        if (increaseCareTaskPercent(FERTILIZE_TASK, 30))
        {
            cout << "Tree fertilized successfully!" << '\n';
        }
        else
        {
            cout << "Maximum fertilization level reached!" << '\n';
        }
    }

    void water() override
    {
        if (increaseCareTaskPercent(WATER_TASK, 80))
        {
            cout << "Tree watered successfully!" << '\n';
        }
        else
        {
            cout << "Maximum watering level reached!" << '\n';
        }
    }

    void print(ostream &out) const override
    {
        Plant::print(out);
        out << "Height: " << height << '\n';
    }
};

int main()
{
    vector<Plant *> plants = {
        new FloweringPlant(1, "Rose", "Flower", "Red"),
        new TreePlant(2, "Oak", "Deciduous tree", 12.5)};

    for (const Plant *plant : plants)
    {
        cout << *plant << '\n';
    }

    int plantId;
    cout << "Search for a plant by id: ";
    cin >> plantId;

    Plant *selectedPlant = nullptr;

    for (Plant *plant : plants)
    {
        if (plant->getId() == plantId)
        {
            selectedPlant = plant;
            break;
        }
    }

    if (selectedPlant != nullptr)
    {
        int careChoice;

        cout << "How do you want to care for the plant?:" << '\n';
        cout << "1. Fertilize or 2. Water: ";
        cin >> careChoice;

        if (careChoice == 1)
        {
            selectedPlant->fertilize();
        }
        else if (careChoice == 2)
        {
            selectedPlant->water();
        }
        else
        {
            cout << "Invalid care option!" << '\n';
        }

        cout << *selectedPlant;
    }
    else
    {
        cout << "Plant not found!" << '\n';
    }

    for (Plant *plant : plants)
    {
        delete plant;
    }
}
