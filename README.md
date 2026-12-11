# Smart Water ATM Dispense Controller

## 1. Project Overview
The Smart Water ATM Dispense Controller is a C++ console-based project. It simulates a water ATM where a user can dispense water by using a prepaid card.

The program displays the quantity of water dispensed, the amount deducted from the card, the remaining card balance, and the water level left in the selected machine.

## 2. Features
- Creates machine objects using both default and parameterized constructors.
- Uses a dynamically allocated array to store transaction records for each machine.
- Releases dynamically allocated memory in the destructor.
- Uses a static data member to count the total litres dispensed by all machines.
- Allows water dispensing through a prepaid card.
- Checks the available tank water and prepaid card balance before completing a transaction.
- Uses exception handling for empty/insufficient water, insufficient card balance, invalid quantities, and invalid menu input.
- Displays machine status, transaction history, card details, and total litres dispensed.

## 3. OOP Concepts Used
1. **Classes and Objects:** `Machine`, `Card`, and `WaterATM` are the main classes.
2. **Constructors:** `Machine` has a default constructor and a parameterized constructor.
3. **Destructor:** The `Machine` destructor uses `delete[]` to release the dynamic transaction-record array.
4. **Dynamic Memory Allocation:** Each machine creates its own `TankRecord` array using `new[]`.
5. **Static Data Member:** `totalLitresDispensed` stores the total litres dispensed by all machine objects.
6. **Exception Handling:** `try`, `throw`, and `catch` handle invalid requests and failed transactions.
7. **Encapsulation:** Data members are kept private and accessed through class methods.

## 4. Default Project Settings
| Item | Value |
|---|---:|
| Default machine ID | ATM-DEFAULT |
| Default machine tank capacity | 100 litres |
| Second machine ID | ATM-202 |
| Second machine initial water | 150 litres |
| Second machine tank capacity | 200 litres |
| Water price | Rs. 2 per litre |
| Prepaid card number | CARD-1001 |
| Initial card balance | Rs. 100 |

These values are sample values and can be changed in `main()`.

## 5. How to Compile and Run

### Using Dev-C++
1. Open Dev-C++.
2. Select **File → New → Source File**.
3. Copy the complete code from `SmartWaterATM.cpp` and paste it into the editor.
4. Select **File → Save As** and save the file as `SmartWaterATM.cpp`.
5. Click **Execute → Compile & Run** (or press `F11`, depending on your Dev-C++ version).
6. Use the menu shown in the console window to test the project.

### Using a terminal with g++
Run these commands in the folder containing the source file:

```bash
g++ -std=c++11 SmartWaterATM.cpp -o SmartWaterATM
./SmartWaterATM
```

On Windows, run:

```bash
g++ -std=c++11 SmartWaterATM.cpp -o SmartWaterATM.exe
SmartWaterATM.exe
```

## 6. Menu Options
- **1:** Dispense water from the default machine.
- **2:** Dispense water from ATM-202.
- **3:** Display the status of both machines.
- **4:** Display transaction history.
- **5:** Display prepaid card details.
- **6:** Display the total litres dispensed by all machines.
- **0:** Exit the program.

## 7. Suggested Testing
1. Select option `1` and enter `10`. The program should dispense 10 litres and deduct Rs. 20 from the card.
2. Select option `3` to check the updated tank levels.
3. Select option `6` to check the total litres dispensed.
4. Enter a quantity greater than the water available in a tank to test the water exception.
5. Try dispensing more water than the card balance can pay for to test the balance exception.
6. Enter `0` to exit. The destructor messages confirm that the machines are destroyed and their dynamic record arrays are released.

## 8. GitHub Submission
1. Sign in to GitHub and create a new repository named `Smart-Water-ATM-Dispense-Controller`.
2. Keep the repository Public if your teacher has not specified another visibility setting.
3. Upload `SmartWaterATM.cpp` and `README.md` to the repository.
4. Commit the files.
5. Whenever you make improvements, upload the updated code and commit the changes with a meaningful message, such as `Add transaction history` or `Handle empty tank exception`.
6. Copy your repository URL and submit it as instructed by your teacher.

## 9. Files
- `SmartWaterATM.cpp` — complete C++ source code.
- `README.md` — project description, OOP concepts, run instructions, and GitHub submission steps.
