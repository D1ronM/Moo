#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include <ctime>


using namespace std;


void pause() {
    cout << "Нажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

// Функция для очистки буфера ввода
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


int getNonNegativeInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0) {
            cout << "Ошибка: значение не может быть отрицательным или символом! Попробуйте снова." << endl;
            clearInputBuffer();
        }
        else {
            clearInputBuffer();
            return value;
        }
    }
}

char getMenuChoice(const string& prompt, const string& validChoices = "") {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        if (input.length() != 1) {
            cout << "Ошибка: введите один символ!" << endl;
            continue;
        }

        char choice = toupper(input[0]);

        if (validChoices.empty() || validChoices.find(choice) != string::npos) {
            return choice;
        }
        else {
            cout << "Ошибка: неверный выбор! Допустимые варианты: ";
            for (char c : validChoices) {
                cout << c << " ";
            }
            cout << endl;
        }
    }
}

// Функция для получения числового выбора в диапазоне
int getChoiceInRange(const string& prompt, int minVal, int maxVal) {
    int choice;
    while (true) {
        cout << prompt;
        cin >> choice;
        if (cin.fail() || choice < minVal || choice > maxVal) {
            cout << "Ошибка: введите число от " << minVal << " до " << maxVal << "!" << endl;
            clearInputBuffer();
        }
        else {
            clearInputBuffer();
            return choice;
        }
    }
}

class Point {
public:
    int x, y;

    Point(int x = 0, int y = 0) : x(x), y(y) {}
    Point(const Point& other) : x(other.x), y(other.y) {}


    Point operator+(const Point& other) const {
        cout << "Оператор + Point: (" << x << ", " << y << ") + (" << other.x << ", " << other.y << ")" << endl;
        return Point(x + other.x, y + other.y);
    }

    friend Point operator-(const Point& other, const Point& other2) {
        cout << "Оператор - Point: (" << other.x << ", " << other.y << ") - (" << other2.x << ", " << other2.y << ")" << endl;
        return Point(other.x - other2.x, other.y - other2.y);
    }



    friend ostream& operator<<(ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

    friend istream& operator>>(istream& is, Point& p) {
        cout << "Введите координаты точки (в формате:x y): ";
        is >> p.x >> p.y;
        if (is.fail()) {
            // Обработка ошибок ввода
            is.clear();
            clearInputBuffer();
            cout << "Ошибка ввода! Задаются значения по умолчанию (0,0)." << endl;
            p.x = 0;
            p.y = 0;
        }
        else if ((-1 < p.x && p.x < 20) && (-1 < p.y && p.y < 20)) {
            return is;
        }
        else {
            cout << "значения точек поля должны быть в интервале (-1,20)!" << endl;
            cout << "задаётся значение по умолчанию:" << endl;
            p.x = 0;
            p.y = 0;
        }
        return is; // Всегда возвращаем поток
    }



    int distanceTo(const Point& other) const {
        return static_cast<int>(sqrt(pow(other.x - x, 2) + pow(other.y - y, 2)));
    }

    void moveTowards(const Point& target, int speed) {
        int dx = target.x - x;
        int dy = target.y - y;
        int distance = distanceTo(target);

        if (distance > 0) {
            x += (dx * speed) / distance;
            y += (dy * speed) / distance;
        }
    }
    ~Point() {}
};

class SpaceObject {
public:
    virtual ~SpaceObject() = default;
    virtual char getSymbol() const = 0;
    virtual string getName() const = 0;
    virtual Point getPosition() const = 0;
};

class Weapon {
public:
    string name;
    int damage, range;
    int cost;
    bool isMissile;

    Weapon(string n, int dmg, int rng, int c, bool missile = false)
        : name(n), damage(dmg), range(rng), cost(c), isMissile(missile) {
    }

    void displayInfo() const {
        cout << name << " (Урон: " << damage << ", Дальность: " << range << ", Стоимость: " << cost << ")";
        if (isMissile) cout << " [Ракета]";
        cout << endl;
    }
};

// Класс ракеты, наследуется от SpaceObject и Point
class Missile : public SpaceObject, public Point {
private:
    string missileName;
    int speed;
    Point target;
    int damage;
    bool active;
    int maxRange;
    Point startPoint;
    int distanceTraveled;
    int ownerPlayerNumber;

public:
    Missile(string name, Point start, Point tgt, int dmg, int rng, int owner, int spd = 2)
        : Point(start), missileName(name), target(tgt), damage(dmg), speed(spd),
        active(true), maxRange(rng), startPoint(start), distanceTraveled(0), ownerPlayerNumber(owner) {
    }

    char getSymbol() const override { return '*'; }
    string getName() const override { return missileName; }
    Point getPosition() const override { return *this; }
    int getOwner() const { return ownerPlayerNumber; }

    void update() {
        if (active) {
            Point prevPosition = *this;
            moveTowards(target, speed);
            distanceTraveled = startPoint.distanceTo(*this);

            // Если ракета превысила максимальную дальность
            if (distanceTraveled > maxRange) {
                active = false;
                cout << "Ракета " << missileName << " не достигла цели и самоуничтожилась!" << endl;
            }
        }
    }

    bool isActive() const { return active; }
    int getDamage() const { return damage; }

    // Проверка столкновения с кораблём
    bool checkCollision(const Point& shippos) const {
        return distanceTo(shippos) <= 1;
    }

    void explode() {
        active = false;
    }
};

class Module {
public:
    int type;
    string name;
    int value;
    int cost;

    Module(int t, string n, int v, int c)
        : type(t), name(n), value(v), cost(c) {
    }

    // Префиксный инкремент
    Module& operator++() {
        cout << "Префиксный инкремент модуля " << name << ": " << value << " -> " << (int)(value * 1.1) << endl;
        value = (int)(value * 1.1);
        cost += 50;
        return *this;
    }

    // Постфиксный инкремент
    Module operator++(int) {
        cout << "Постфиксный инкремент модуля " << name << ": " << value << " -> " << (int)(value * 1.1) << endl;
        Module temp = *this;
        value = (int)(value * 1.1);
        cost += 50;
        return temp;
    }

    // Префиксный декремент
    Module& operator--() {
        cout << "Префиксный декремент модуля " << name << ": " << value << " -> " << max(1, (int)(value / 1.1)) << endl;
        cost -= 50;
        value = max(1, (int)(value / 1.1));
        return *this;
    }

    // Постфиксный декремент
    Module operator--(int) {
        cout << "Постфиксный декремент модуля " << name << ": " << value << " -> " << max(1, (int)(value / 1.1)) << endl;
        Module temp = *this;
        cost -= 50;
        value = max(1, (int)(value / 1.1));
        return temp;
    }

    void displayInfo() const {
        string typeName;
        switch (type) {
        case 1: typeName = "Броня"; break;
        case 2: typeName = "Двигатель"; break;
        case 3: typeName = "Щит"; break;
        case 4: typeName = "Компьютер"; break;
        case 5: typeName = "Корпус"; break;
        }
        cout << name << " (Тип: " << typeName << ", Значение: " << value << ", Стоимость: " << cost << ")" << endl;
    }
};

class Ship : public Point, public SpaceObject {
private:
    vector<Weapon> weapons;
    vector<Module> modules;
    int playerNumber;
    string shipName;
    int maxHp, maxShields;

public:
    int hp, armor, cost, speed, shields;
    int accuracy;
    int capacity;

    Ship(int pNum, string n, int cap, int baseCost)
        : playerNumber(pNum), shipName(n), hp(100), armor(10), cost(baseCost),
        speed(1), accuracy(50), shields(0), maxHp(100), maxShields(0), capacity(cap) {
        x = 0; y = 0;
    }
    ~Ship() {
        cout << shipName << "уничтожен!" << endl;
    }
    // Перегрузка оператора вывода
    friend ostream& operator<<(ostream& os, const Ship& ship) {
        os << "=== " << ship.shipName << " ===" << endl;
        os << "Игрок: " << ship.playerNumber << endl;
        os << "Позиция: " << static_cast<Point>(ship) << endl;
        os << "Здоровье: " << ship.hp << "/" << ship.maxHp << endl;
        os << "Броня: " << ship.armor << endl;
        os << "Скорость: " << ship.speed << endl;
        os << "Точность: " << ship.accuracy << "%" << endl;
        if (ship.maxShields > 0) {
            os << "Щиты: " << ship.shields << "/" << ship.maxShields << endl;
        }
        os << "Вместимость: " << ship.capacity << endl;
        os << "Стоимость: " << ship.cost << endl;

        os << "Оружие (" << ship.weapons.size() << "):" << endl;
        for (const auto& weapon : ship.weapons) {
            os << "  - " << weapon.name << " (Урон: " << weapon.damage << ", Дальность: " << weapon.range;
            if (weapon.isMissile) os << ", Ракета";
            os << ")" << endl;
        }

        os << "Модули (" << ship.modules.size() << "):" << endl;
        for (const auto& module : ship.modules) {
            string typeName;
            switch (module.type) {
            case 1: typeName = "Броня"; break;
            case 2: typeName = "Двигатель"; break;
            case 3: typeName = "Щит"; break;
            case 4: typeName = "Компьютер"; break;
            case 5: typeName = "Корпус"; break;
            }
            os << "  - " << module.name << " (" << typeName << ": " << module.value << ")" << endl;
        }

        return os;
    }

    char getSymbol() const override { return (playerNumber == 1) ? 'A' : 'B'; }
    string getName() const override { return shipName; }
    Point getPosition() const override { return *this; }
    int getPlayerNumber() const { return playerNumber; }
    int getWeaponCount() const { return weapons.size(); }
    bool addWeapon(const Weapon& w) {
        if (weapons.size() >= capacity) return false;
        weapons.push_back(w);
        cost += w.cost;
        return true;
    }

    bool addModule(const Module& m) {
        modules.push_back(m);
        cost += m.cost;

        switch (m.type) {
        case 1: armor += m.value; break;
        case 2: speed += m.value; break;
        case 3: maxShields += m.value; shields = maxShields; break;
        case 4: accuracy += m.value; break;
        case 5: maxHp += m.value; hp = maxHp; break;
        }
        return true;
    }

    void move(int dx, int dy) {
        x = max(0, min(19, x + dx * speed));
        y = max(0, min(14, y + dy * speed));
    }

    void attack(Ship& target) {
        if (weapons.empty()) {
            cout << "У корабля нет оружия!" << endl;
            pause();
            return;
        }

        int distance = distanceTo(target);
        Weapon& w = weapons[0];

        if (distance > w.range) {
            cout << "Цель вне радиуса действия!" << endl;
            pause();
            return;
        }

        if ((rand() % 100) > accuracy) {
            cout << shipName << " промахнулся по " << target.shipName << "!" << endl;
            pause();
            return;
        }

        int damage = w.damage;
        if (target.shields > 0) {
            int shieldDamage = min(damage, target.shields);
            target.shields -= shieldDamage;
            damage -= shieldDamage;
            cout << "Щиты поглотили " << shieldDamage << " урона!" << endl;
        }

        if (damage > 0) {
            damage = max(0, damage - target.armor);
            target.hp -= damage;
            cout << shipName << " наносит " << damage << " урона " << target.shipName << "!" << endl;
        }

        pause();
    }

    void regenerateShields() {
        if (maxShields > 0 && isAlive()) {
            shields = min(maxShields, shields + maxShields / 10);
        }
    }

    bool isAlive() const { return hp > 0; }

    void displayStatus() const {
        cout << shipName << " [HP: " << hp << "/" << maxHp;
        if (maxShields > 0) cout << ", Щиты: " << shields << "/" << maxShields;
        cout << ", Броня: " << armor << "]" << endl;
        cout << "  Оружие: ";
        for (const auto& w : weapons) cout << w.name << " ";
        cout << "\n  Позиция: (" << x << ", " << y << ")" << endl;
    }

    // Компактный вывод статуса для просмотра во время боя
    void displayBattleStatus() const {
        cout << shipName << " [HP: " << hp << "/" << maxHp;
        if (maxShields > 0) cout << ", Щиты: " << shields << "/" << maxShields;
        cout << ", Броня: " << armor << "]";
        cout << " Поз: (" << x << ", " << y << ")";
        cout << " Игрок: " << playerNumber << endl;
    }

    bool hasMissile() const {
        for (const auto& w : weapons) {
            if (w.isMissile) return true;
        }
        return false;
    }

    Weapon getMissile() const {
        for (const auto& w : weapons) {
            if (w.isMissile) return w;
        }
        return Weapon("", 0, 0, 0);
    }

    Point getMissileLaunchPosition() const {
        vector<Point> possiblePositions = {
            Point(x + 1, y), Point(x - 1, y), Point(x, y + 1), Point(x, y - 1),
            Point(x + 1, y + 1), Point(x + 1, y - 1), Point(x - 1, y + 1), Point(x - 1, y - 1)
        };

        for (const auto& pos : possiblePositions) {
            if (pos.x >= 0 && pos.x < 20 && pos.y >= 0 && pos.y < 15) {
                return pos;
            }
        }

        return *this;
    }
    
};

class Space {
private:
    vector<Ship*> ships;
    vector<Missile> missiles;
    char grid[15][20];

public:
    Space() { clearGrid(); }

    void clearGrid() {
        for (int i = 0; i < 15; i++)
            for (int j = 0; j < 20; j++)
                grid[i][j] = '.';
    }

    void addShip(Ship* ship) {
        ships.push_back(ship);
        updateGrid();
    }

    void addMissile(const Missile& missile) {
        missiles.push_back(missile);
        updateGrid();
    }

    void updateGrid() {
        clearGrid();

        for (Ship* ship : ships)
            if (ship->isAlive())
                grid[ship->y][ship->x] = ship->getSymbol();

        for (const auto& missile : missiles)
            if (missile.isActive()) {
                Point pos = missile.getPosition();
                if (pos.y >= 0 && pos.y < 15 && pos.x >= 0 && pos.x < 20)
                    grid[pos.y][pos.x] = missile.getSymbol();
            }
    }

    void updateMissiles() {
        for (auto& missile : missiles) {
            if (missile.isActive()) {
                missile.update();

                bool hitEnemy = false;


                for (Ship* ship : ships) {
                    if (ship->isAlive() && missile.checkCollision(*ship)) {
                        if (missile.getOwner() != ship->getPlayerNumber()) {
                            ship->hp -= missile.getDamage();
                            cout << "Ракета попала в " << ship->getName() << " и нанесла " << missile.getDamage() << " урона!" << endl;
                            missile.explode();
                            hitEnemy = true;
                            break;
                        }
                    }
                }
                if (hitEnemy) {
                    continue;
                }
            }
        }

        // Удаление неактивных ракет
        missiles.erase(
            remove_if(missiles.begin(), missiles.end(),
                [](const Missile& m) { return !m.isActive(); }),
            missiles.end()
        );
    }

    void display() {
        system("cls");
        cout << "  ";
        for (int i = 0; i < 20; i++) cout << i % 10;
        cout << endl;

        for (int i = 0; i < 15; i++) {
            cout << i % 10 << " ";
            for (int j = 0; j < 20; j++)
                cout << grid[i][j];
            cout << endl;
        }
    }

    vector<Ship*>& getShips() { return ships; }
};

class Player {
private:
    int number, budget;
    string name;
    vector<Ship> ships;

    static vector<Weapon> weapons;
    static vector<Module> modules;

public:
    Player(int num, string n, int b = 1000) : number(num), name(n), budget(b) {}

    static void initData() {
        weapons = {
            Weapon("Лазерная Пушка", 15, 5, 100),
            Weapon("Нейтронный Бластер", 25, 4, 200),
            Weapon("Ядерная Ракета", 35, 8, 300, true)
        };

        modules = {
            Module(1, "Титановая Броня", 5, 150),
            Module(2, "Ядерный Двигатель", 5, 200),
            Module(3, "Экран I Класса", 50, 250),
            Module(4, "Электронный Компьютер", 20, 300),
            Module(5, "Усиленный Корпус I Класса", 50, 200)
        };
    }

    static void displayWeaponsInfo() {
        system("cls");
        cout << "=== ИНФОРМАЦИЯ ОБ ОРУЖИИ ===" << endl;
        for (int i = 0; i < weapons.size(); i++) {
            cout << i + 1 << ". ";
            weapons[i].displayInfo();
        }
        pause();
    }

    static void displayModulesInfo() {
        system("cls");
        cout << "=== ИНФОРМАЦИЯ О МОДУЛЯХ ===" << endl;
        for (int i = 0; i < modules.size(); i++) {
            cout << i + 1 << ". ";
            modules[i].displayInfo();
        }
        pause();
    }

    static void addCustomWeapon() {
        system("cls");
        cout << "=== ДОБАВЛЕНИЕ НОВОГО ОРУЖИЯ ===" << endl;

        string name;
        int damage, range, cost;
        char isMissile;

        cout << "Введите название оружия: ";
        cin.ignore();
        getline(cin, name);

        damage = getNonNegativeInput("Введите урон: ");
        range = getNonNegativeInput("Введите дальность: ");
        cost = getNonNegativeInput("Введите стоимость: ");

        isMissile = getMenuChoice("Это ракета? (y/n): ", "YN");

        weapons.push_back(Weapon(name, damage, range, cost, (isMissile == 'Y')));
        cout << "Новое оружие добавлено!" << endl;
        pause();
    }

    static void addCustomModule() {
        system("cls");
        cout << "=== ДОБАВЛЕНИЕ НОВОГО МОДУЛЯ ===" << endl;

        int type;
        string name;
        int value, cost;

        cout << "Выберите тип модуля:" << endl;
        cout << "1. Броня" << endl;
        cout << "2. Двигатель" << endl;
        cout << "3. Щит" << endl;
        cout << "4. Компьютер" << endl;
        cout << "5. Корпус" << endl;

        type = getChoiceInRange("Ваш выбор: ", 1, 5);

        cout << "Введите название модуля: ";
        cin.ignore();
        getline(cin, name);

        value = getNonNegativeInput("Введите значение: ");
        cost = getNonNegativeInput("Введите стоимость: ");

        modules.push_back(Module(type, name, value, cost));
        cout << "Новый модуль добавлен!" << endl;
        pause();
    }

    void setBudget(int newBudget) {
        budget = max(0, newBudget);
        cout << "Бюджет установлен: " << budget << endl;
        pause();
    }

    void createShips() {
        vector<string> sizes = { "Фрегат", "Эсминец", "Крейсер" };
        vector<int> capacities = { 1, 2, 3 };
        vector<int> costs = { 200, 400, 600 };

        while (budget > 0) {
            system("cls");
            cout << "Создание корабля для " << name << " (бюджет: " << budget << ")\n";

            for (int i = 0; i < sizes.size(); i++)
                cout << i + 1 << ". " << sizes[i] << " (" << costs[i] << ")\n";

            int choice = getChoiceInRange("Выберите размер (0-выход): ", 0, sizes.size());

            if (choice == 0) break;

            if (budget < costs[choice - 1]) {
                cout << "Недостаточно средств!\n";
                pause();
                continue;
            }

            cout << "Имя корабля: ";
            string shipName;
            cin >> shipName;

            Ship newShip(number, shipName, capacities[choice - 1], costs[choice - 1]);
            budget -= costs[choice - 1];


            if (budget > 0 && newShip.getWeaponCount() < newShip.capacity) {
                system("cls");
                cout << "=== ВЫБОР ОРУЖИЯ ===" << endl;
                for (int i = 0; i < weapons.size(); i++) {
                    cout << i + 1 << ". ";
                    weapons[i].displayInfo();
                }

                choice = getChoiceInRange("Выберите оружие (0-пропустить): ", 0, weapons.size());
                if (choice > 0 && budget >= weapons[choice - 1].cost) {
                    newShip.addWeapon(weapons[choice - 1]);
                    budget -= weapons[choice - 1].cost;
                    cout << "Оружие добавлено!" << endl;
                }
            }


            if (budget > 0) {
                bool addingModules = true;
                while (addingModules && budget > 0) {
                    system("cls");
                    cout << "=== ВЫБОР МОДУЛЕЙ ===" << endl;
                    cout << "Бюджет: " << budget << endl;
                    for (int i = 0; i < modules.size(); i++) {
                        cout << i + 1 << ". ";
                        modules[i].displayInfo();
                    }

                    int choice = getChoiceInRange("Выберите модуль (0-закончить): ", 0, modules.size());

                    if (choice == 0) {
                        addingModules = false;
                        continue;
                    }

                    if (budget >= modules[choice - 1].cost) {
                        Module selectedModule = modules[choice - 1];

                        char upgradeChoice = getMenuChoice("Хотите улучшить этот модуль? (y/n): ", "YN");

                        if (upgradeChoice == 'Y' && budget >= 50) {
                            int totalUpgradeCost = selectedModule.cost + 50;
                            int upgrades = 1;
                            int maxUpgrades = 3;

                            Module tempModule = selectedModule;
                            ++tempModule;
                            cout << "Модуль улучшен! Уровень: " << upgrades << endl;
                            cout << "Текущее значение: " << tempModule.value << endl;
                            cout << "Общая стоимость улучшений: " << totalUpgradeCost << endl;
                            while (upgrades < maxUpgrades && budget >= totalUpgradeCost + 50) {
                                char continueUpgrade = getMenuChoice("Улучшить еще раз? (y/n): ", "YN");
                                if (continueUpgrade == 'N') break;

                                int upgradeCost = 50;
                                ++tempModule;
                                totalUpgradeCost += upgradeCost;
                                upgrades++;

                                cout << "Модуль улучшен! Уровень: " << upgrades << endl;
                                cout << "Текущее значение: " << tempModule.value << endl;
                                cout << "Общая стоимость улучшений: " << totalUpgradeCost << endl;
                            }

                            if (upgrades > 0) {
                                cout << "Итоговое улучшение: +" << upgrades * 5 << " к характеристике" << endl;
                                cout << "журнал изменений:" << "\n";
                                for (int i = 0; i < upgrades; i++) {
                                    ++selectedModule;
                                }

                                if (budget >= selectedModule.cost) {
                                    newShip.addModule(selectedModule);
                                    budget -= (selectedModule.cost);
                                    cout << "Улучшенный модуль добавлен!" << endl;
                                }
                                else {
                                    cout << "Недостаточно средств для покупки улучшенного модуля!" << endl
                                        << "(модуль со всеми улучшениями стоит:" << (selectedModule.cost) << ")" << endl;
                                }
                            }
                            else {
                                newShip.addModule(selectedModule);
                                budget -= selectedModule.cost;
                                cout << "Модуль добавлен!" << endl;
                            }
                        }
                        else {
                            newShip.addModule(selectedModule);
                            budget -= selectedModule.cost;
                            cout << "Модуль добавлен!" << endl;
                        }
                    }
                    else {
                        cout << "Недостаточно средств!" << endl;
                    }

                    pause();
                }
            }

            ships.push_back(newShip);
            cout << "Корабль создан! Остаток бюджета: " << budget << endl;
            pause();
        }
    }

    vector<Ship>& getShips() { return ships; }
    bool hasAliveShips() {
        for (Ship& ship : ships)
            if (ship.isAlive()) return true;
        return false;
    }
    string getName() const { return name; }
    int getBudget() const { return budget; }

    // Показать статус кораблей в бою
    void displayBattleStatus() const {
        cout << "--- Корабли игрока " << name << " ---" << endl;
        for (const auto& ship : ships) {
            if (ship.isAlive()) {
                ship.displayBattleStatus();
            }
            else {
                cout << ship.getName() << " [УНИЧТОЖЕН]" << endl;
            }
        }
    }

    // Показать детальную информацию о кораблях с использованием перегрузки вывода
    void displayShipsDetailedInfo() const {
        system("cls");
        cout << "=== ДЕТАЛЬНАЯ ИНФОРМАЦИЯ О КОРАБЛЯХ ИГРОКА " << name << " ===" << endl;
        if (ships.empty()) {
            cout << "У игрока нет кораблей." << endl;
        }
        else {
            for (const auto& ship : ships) {
                cout << ship << endl;
                cout << "----------------------------------------" << endl;
            }
        }
        pause();
    }
};

vector<Weapon> Player::weapons;
vector<Module> Player::modules;

class Game {
private:
    Player player1, player2;
    Space space;

public:
    Game() : player1(1, "Игрок 1"), player2(2, "Игрок 2") {}

    void battle() {
        for (Ship& ship : player1.getShips()) {
            ship.x = rand() % 10;
            ship.y = rand() % 10;
            space.addShip(&ship);
        }
        for (Ship& ship : player2.getShips()) {
            ship.x = 15 + rand() % 5;
            ship.y = rand() % 10;
            space.addShip(&ship);
        }

        int turn = 1;
        while (player1.hasAliveShips() && player2.hasAliveShips()) {
            Player& current = (turn % 2) ? player1 : player2;
            Player& enemy = (turn % 2) ? player2 : player1;

            space.updateGrid();
            space.display();
            
            cout << "Ход " << turn << ": " << current.getName() << endl;

            
            for (Ship& ship : current.getShips()) {
                if (!ship.isAlive()) continue;
                
                // Движение корабля с проверкой ввода
                char input;
                bool validMove = false;
                while (!validMove) {
                    input = getMenuChoice("Движение " + ship.getName() + " (WASD): ", "WASD!");
                    switch (toupper(input)) {
                    case 'W': ship.move(0, -1); validMove = true; break;
                    case 'S': ship.move(0, 1); validMove = true; break;
                    case 'A': ship.move(-1, 0); validMove = true; break;
                    case 'D': ship.move(1, 0); validMove = true; break;
                    case '!': cout << "Выход в главное меню..." << endl; pause(); return;
                    default:
                        cout << "Неверная клавиша! Используйте W, A, S или D." << endl;
                    }
                }

                space.updateGrid();
                space.display();
                // Добавляем возможность просмотра статуса кораблей
                cout << "Просмотреть статус кораблей? (V - да, любая другая клавиша - нет): " << endl;
                string inputt; 
                getline(cin, inputt); 
                char viewStatus = toupper(inputt[0]);

                if (viewStatus == 'V') {
                    cout << "=== СТАТУС КОРАБЛЕЙ ===" << endl;
                    player1.displayBattleStatus();
                    player2.displayBattleStatus();
                    pause();
                    space.updateGrid();
                    space.display();
                }
                if (viewStatus == '!') {
                    cout << "Выход в главное меню..." << endl;
                    pause();
                    return;
                }
                char attackChoice = getMenuChoice("Атаковать? (Y/N): ", "YN!");
                if (attackChoice == 'Y') {
                    for (Ship& target : enemy.getShips()) {
                        if (target.isAlive()) {
                            if (ship.hasMissile()) {
                                Weapon missileWeapon = ship.getMissile();
                                Point launchPos = ship.getMissileLaunchPosition();
                                space.addMissile(Missile("Ракета", launchPos, target, missileWeapon.damage, missileWeapon.range, ship.getPlayerNumber()));
                                cout << "Ракета запущена с позиции (" << launchPos.x << ", " << launchPos.y << ")!" << endl;
                                pause();
                            }
                            else {
                                ship.attack(target);
                            }
                            break;
                        }
                    }
                }
                if (attackChoice == '!') {
                    cout << "Выход в главное меню..." << endl;
                    pause();
                    return; // Выход из битвы
                }

                ship.regenerateShields();
            }

            space.updateMissiles();
            space.updateGrid();
            space.display();

            turn++;
            cout << "Конец хода. ";
            cout << "P.S. Хотите прервать бой? Нажмите ! при выборе следующего действия." << endl;
            pause();
        }

        space.updateGrid();
        space.display();
        cout << "Победил " << (player1.hasAliveShips() ? player1.getName() : player2.getName()) << "!" << endl;
        pause();
    }

    void setPlayerBudget() {
        system("cls");
        cout << "=== УСТАНОВКА БЮДЖЕТА ===" << endl;
        cout << "1. Установить бюджет для Игрока 1 (текущий: " << player1.getBudget() << ")" << endl;
        cout << "2. Установить бюджет для Игрока 2 (текущий: " << player2.getBudget() << ")" << endl;

        int choice = getChoiceInRange("Выбор: ", 1, 2);

        int newBudget = getNonNegativeInput("Введите новый бюджет: ");

        if (choice == 1) {
            player1.setBudget(newBudget);
        }
        else {
            player2.setBudget(newBudget);
        }
    }

    void displayPlayerShips() {
        system("cls");
        cout << "=== ПРОСМОТР КОРАБЛЕЙ ===" << endl;
        cout << "1. Просмотреть корабли Игрока 1" << endl;
        cout << "2. Просмотреть корабли Игрока 2" << endl;
        cout << "0. Назад" << endl;

        int choice = getChoiceInRange("Выбор: ", 0, 2);

        if (choice == 1) {
            player1.displayShipsDetailedInfo();
        }
        else if (choice == 2) {
            player2.displayShipsDetailedInfo();
        }
    }

    void demonstratePointOperators() {
        system("cls");
        cout << "=== ДЕМОНСТРАЦИЯ ОПЕРАТОРОВ ДЛЯ POINT ===" << endl;

        char choice;

        do {
            system("cls");
            cout << "=== ДЕМОНСТРАЦИЯ ОПЕРАТОРОВ ДЛЯ POINT ===" << endl;
            cout << "1. Ввести точки и выполнить операции" << endl;
            cout << "2. Показать демонстрацию с предустановленными значениями" << endl;
            cout << "X. Назад в главное меню" << endl;

            choice = getMenuChoice("Выбор: ", "12X");

            switch (choice) {
            case '1': {
                system("cls");
                cout << "=== ВВОД ТОЧЕК ===" << endl;

                Point p1, p2;
                cout << "Введите первую точку:" << endl;
                cin >> p1;
                cout << "Введите вторую точку:" << endl;
                cin >> p2;

                cout << "\nРезультаты операций:" << endl;
                cout << "p1: " << p1 << endl;
                cout << "p2: " << p2 << endl;

                Point p3 = p1 + p2;
                cout << "p1 + p2 = " << p3 << endl;

                Point p4 = p1 - p2;
                cout << "p1 - p2 = " << p4 << endl;

                // Демонстрация расстояния
                cout << "Расстояние между p1 и p2: " << p1.distanceTo(p2) << endl;
                pause();
                break;
            }

            case '2': {
                system("cls");
                cout << "=== ДЕМОНСТРАЦИЯ С ПРЕДУСТАНОВЛЕННЫМИ ЗНАЧЕНИЯМИ ===" << endl;

                Point p1(10, 20);
                Point p2(5, 15);
                Point p3(15, 25);

                cout << "p1: " << p1 << endl;
                cout << "p2: " << p2 << endl;
                cout << "p3: " << p3 << endl;

                // Демонстрация операторов
                Point p4 = p1 + p2;
                cout << "p1 + p2 = " << p4 << endl;

                Point p5 = p1 - p2;
                cout << "p1 - p2 = " << p5 << endl;

                // Цепочка операций
                Point p6 = p2 - p3 + p1;
                cout << "p2 - p3 + p1 = " << p6 << endl;

                // Демонстрация конструктора копирования
                Point p7 = p1;
                cout << "Копия p1: " << p7 << endl;

                // Демонстрация расстояния
                cout << "Расстояние между p1 и p2: " << p1.distanceTo(p2) << endl;
                cout << "Расстояние между p1 и p3: " << p1.distanceTo(p3) << endl;
                pause();
                break;
            }
            }
        } while (choice != 'X');
    }

    void demonstrateModuleOperators() {
        system("cls");
        cout << "=== ДЕМОНСТРАЦИЯ ОПЕРАТОРОВ ДЛЯ MODULE ===" << endl;

        char choice;

        do {
            system("cls");
            cout << "=== ДЕМОНСТРАЦИЯ ОПЕРАТОРОВ ДЛЯ MODULE ===" << endl;
            cout << "1. Создать модуль и работать с операторами" << endl;
            cout << "2. Показать демонстрацию с предустановленными значениями" << endl;
            cout << "X. Назад в главное меню" << endl;

            choice = getMenuChoice("Выбор: ", "12X");

            switch (choice) {
            case '1': {
                system("cls");
                cout << "=== СОЗДАНИЕ МОДУЛЯ ===" << endl;

                int type, value, cost;
                string name;

                cout << "Выберите тип модуля:" << endl;
                cout << "1. Броня" << endl;
                cout << "2. Двигатель" << endl;
                cout << "3. Щит" << endl;
                cout << "4. Компьютер" << endl;
                cout << "5. Корпус" << endl;
                type = getChoiceInRange("Ваш выбор: ", 1, 5);

                cout << "Введите название модуля: ";
                cin.ignore();
                getline(cin, name);

                value = getNonNegativeInput("Введите начальное значение: ");
                cost = getNonNegativeInput("Введите начальную стоимость: ");

                Module module(type, name, value, cost);

                // Работа с операторами
                char opChoice;
                do {
                    system("cls");
                    cout << "=== РАБОТА С МОДУЛЕМ ===" << endl;
                    cout << "Текущее состояние модуля:" << endl;
                    module.displayInfo();
                    cout << "\nВыберите операцию:" << endl;
                    cout << "1. Префиксный инкремент (++module)" << endl;
                    cout << "2. Постфиксный инкремент (module++)" << endl;
                    cout << "3. Префиксный декремент (--module)" << endl;
                    cout << "4. Постфиксный декремент (module--)" << endl;
                    cout << "X. Завершить работу с модулем" << endl;

                    opChoice = getMenuChoice("Выбор: ", "1234X");

                    switch (opChoice) {
                    case '1': {
                        cout << "\nВыполняется ++module:" << endl;
                        ++module;
                        cout << "Результат:" << endl;
                        module.displayInfo();
                        pause();
                        break;
                    }
                    case '2': {
                        cout << "\nВыполняется module++:" << endl;
                        Module temp = module++;
                        cout << "Возвращенное значение:" << endl;
                        temp.displayInfo();
                        cout << "Текущее состояние модуля:" << endl;
                        module.displayInfo();
                        pause();
                        break;
                    }
                    case '3': {
                        cout << "\nВыполняется --module:" << endl;
                        --module;
                        cout << "Результат:" << endl;
                        module.displayInfo();
                        pause();
                        break;
                    }
                    case '4': {
                        cout << "\nВыполняется module--:" << endl;
                        Module temp = module--;
                        cout << "Возвращенное значение:" << endl;
                        temp.displayInfo();
                        cout << "Текущее состояние модуля:" << endl;
                        module.displayInfo();
                        pause();
                        break;
                    }
                    }
                } while (opChoice != 'X');

                break;
            }

            case '2': {
                system("cls");
                cout << "=== ДЕМОНСТРАЦИЯ С ПРЕДУСТАНОВЛЕННЫМИ ЗНАЧЕНИЯМИ ===" << endl;

                // Создаем несколько разных модулей для демонстрации
                Module armor(1, "Нейтронивая Броня", 10, 200);
                Module engine(2, "Термоядерный Двигатель", 8, 300);
                Module shield(3, "Экран III класса", 50, 400);

                cout << "Исходные модули:" << endl;
                armor.displayInfo();
                engine.displayInfo();
                shield.displayInfo();

                cout << "\n=== ДЕМОНСТРАЦИЯ ИНКРЕМЕНТА ===" << endl;

                cout << "Префиксный инкремент для брони:" << endl;
                ++armor;
                armor.displayInfo();

                cout << "\nПостфиксный инкремент для двигателя:" << endl;
                Module tempEngine = engine++;
                cout << "Возвращенное значение:" << endl;
                tempEngine.displayInfo();
                cout << "Текущее состояние двигателя:" << endl;
                engine.displayInfo();

                cout << "\n=== ДЕМОНСТРАЦИЯ ДЕКРЕМЕНТА ===" << endl;

                cout << "Префиксный декремент для щита:" << endl;
                --shield;
                shield.displayInfo();

                cout << "\nПостфиксный декремент для брони:" << endl;
                Module tempArmor = armor--;
                cout << "Возвращенное значение:" << endl;
                tempArmor.displayInfo();
                cout << "Текущее состояние брони:" << endl;
                armor.displayInfo();

                cout << "\n=== ЦЕПОЧКА ОПЕРАЦИЙ ===" << endl;
                Module advanced(4, "Продвинутый компьютер", 25, 500);
                cout << "Исходный модуль:" << endl;
                advanced.displayInfo();

                cout << "Цепочка операций: ++advanced; advanced++;" << endl;
                ++advanced;
                advanced++;
                advanced.displayInfo();

                pause();
                break;
            }
            }
        } while (choice != 'X');
    }

    void mainMenu() {
        Player::initData();
        char choice;

        do {
            system("cls");
            cout << "=== MASTER OF ORION 2 - СИМУЛЯТОР БОЯ ===" << endl;
            cout << "1. Создать корабли для Игрока 1\n";
            cout << "2. Создать корабли для Игрока 2\n";
            cout << "3. Начать бой\n";
            cout << "4. Просмотр информации об оружии\n";
            cout << "5. Просмотр информации о модулях\n";
            cout << "6. Добавить новое оружие\n";
            cout << "7. Добавить новый модуль\n";
            cout << "8. Установить бюджет игроков\n";
            cout << "9. Просмотр кораблей\n";
            cout << "D. Демонстрация операторов Point\n";
            cout << "M. Демонстрация операторов Module\n";
            cout << "X. Выход\n";

            choice = getMenuChoice("Выбор: ", "123456789DMX");

            switch (choice) {
            case '1':
                player1.createShips();
                break;
            case '2':
                player2.createShips();
                break;
            case '3':
                if (!player1.getShips().empty() && !player2.getShips().empty()) {
                    battle();
                }
                else {
                    cout << "Оба игрока должны иметь корабли!\n";
                    pause();
                }
                break;
            case '4':
                Player::displayWeaponsInfo();
                break;
            case '5':
                Player::displayModulesInfo();
                break;
            case '6':
                Player::addCustomWeapon();
                break;
            case '7':
                Player::addCustomModule();
                break;
            case '8':
                setPlayerBudget();
                break;
            case '9':
                displayPlayerShips();
                break;
            case 'D':
                demonstratePointOperators();
                break;
            case 'M':
                demonstrateModuleOperators();
                break;
            }
        } while (choice != 'X');
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    Game game;
    game.mainMenu();
    return 0;
}
