#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <limits>
using namespace std;
struct Record {
    int litres;
    double amount;
    double tankLeft;
};
class Machine {
private:
    string id;
    double capacity, water, rate;
    Record* records;
    int count, maxRecords;
    static int totalLitres;
public:
    Machine() : id("ATM-DEFAULT"), capacity(100), water(100),
                rate(2), count(0), maxRecords(50) {
        records = new Record[maxRecords];
        cout << "Default machine created: " << id << endl;
    }
    Machine(string name, double cap, double initial, double price)
        : id(name), capacity(cap), water(initial), rate(price),
          count(0), maxRecords(50) {
        if (cap <= 0 || initial < 0 || initial > cap || price <= 0)
            throw invalid_argument("Invalid machine settings.");
        records = new Record[maxRecords];
        cout << "Parameterized machine created: " << id << endl;
    }
    ~Machine() {
        delete[] records;
        cout << "Destructor: " << id << " memory released." << endl;
    }
    Machine(const Machine&) = delete;
    Machine& operator=(const Machine&) = delete;
    void dispense(int litres, double& balance) {
        if (litres <= 0)
            throw invalid_argument("Litres must be greater than zero.");
        if (water <= 0 || litres > water)
            throw runtime_error("Tank is empty or has insufficient water.");
        if (count == maxRecords)
            throw runtime_error("Transaction record storage is full.");
        double cost = litres * rate;
        if (balance < cost)
            throw runtime_error("Insufficient prepaid card balance.");
        balance -= cost;
        water -= litres;
        totalLitres += litres;
        records[count++] = {litres, cost, water};
        cout << fixed << setprecision(2);
        cout << "\nTransaction successful!\nMachine: " << id
             << "\nLitres dispensed: " << litres << "\nAmount paid: Rs. " << cost
             << "\nCard balance left: Rs. " << balance
             << "\nTank level left: " << water << " litres\n";
    }
    void status() const {
        cout << "\n" << id << " | Tank: " << water << "/" << capacity
             << " litres | Rate: Rs. " << rate << "/litre\n";
    }
    void history() const {
        cout << "\nTransaction history - " << id << endl;
        if (count == 0) {
            cout << "No transactions yet.\n";
            return;
        }
        cout << "Litres\tAmount(Rs.)\tTank left\n";
        for (int i = 0; i < count; i++)
            cout << records[i].litres << "\t" << records[i].amount
                 << "\t\t" << records[i].tankLeft << endl;
    }
    static int getTotalLitres() {
        return totalLitres;
    }
};
int Machine::totalLitres = 0;
class Card {
private:
    string number;
    double balance;
public:
    Card(string n, double b) : number(n), balance(b) {
        if (b < 0) throw invalid_argument("Negative card balance.");
    }
    double& getBalance() { return balance; }
    void show() const {
        cout << "\nCard: " << number << "\nBalance: Rs. "
             << fixed << setprecision(2) << balance << endl;
    }
};
class WaterATM {
private:
    Machine& machine;
    Card& card;
public:
    WaterATM(Machine& m, Card& c) : machine(m), card(c) {}
    void use(int litres) {
        machine.dispense(litres, card.getBalance());
    }
};
int main() {
    try {
        Machine machine1;
        Machine machine2("ATM-202", 200, 150, 2);
        Card userCard("CARD-1001", 100);
        WaterATM atm1(machine1, userCard);
        WaterATM atm2(machine2, userCard);
        int choice, litres;
        do {
            cout << "\n===== SMART WATER ATM =====\n"
                 << "1. Dispense from default machine\n"
                 << "2. Dispense from ATM-202\n"
                 << "3. Show machine status\n"
                 << "4. Show transaction history\n"
                 << "5. Show card details\n"
                 << "6. Total litres dispensed\n"
                 << "0. Exit\nEnter choice: ";
            if (!(cin >> choice)) {
                cout << "Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            try {
                switch (choice) {
                    case 1:
                    case 2:
                        cout << "Enter litres required: ";
                        if (!(cin >> litres))
                            throw invalid_argument("Invalid quantity.");
                        if (choice == 1) atm1.use(litres);
                        else atm2.use(litres);
                        break;
                    case 3: machine1.status(); machine2.status(); break;
                    case 4: machine1.history(); machine2.history(); break;
                    case 5: userCard.show(); break;
                    case 6: cout << "Total litres dispensed: "
                                 << Machine::getTotalLitres() << endl; break;
                    case 0:
                        cout << "Thank you for using Smart Water ATM.\n";
                        break;
                    default:
                        cout << "Invalid menu choice.\n";
                }
            } catch (const exception& e) {
                cout << "Transaction failed: " << e.what() << endl;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
        } while (choice != 0);
    } catch (const exception& e) {
        cerr << "Program error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
