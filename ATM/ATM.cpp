/*Задание 4. Симуляция работы банкомата
Что нужно сделать
Реализуйте упрощённую симуляцию работы банкомата. 

Учтите следующее:

В банкомате могут храниться только бумажные купюры номиналом 100, 200, 500, 1 000, 2 000 и 5 000 рублей.
Максимально в банкомате может храниться только 1 000 купюр. Все они записываются в отдельный файл. 
У банкомата, как у устройства, две основных операции — снятие денег пользователем и наполнение деньгами инкассаторами банка.
Состояние банкомата должно храниться в отдельном бинарном файле, автономно. Хранение в бинарном виде улучшает производительность программы и уменьшает размер данных.
Банкомат работает следующим образом:

При старте программа проверяет наличие файла .bin. Если он есть (данные по банкомату были сохранены), данные загружаются и на экран выводится информация о текущем состоянии банкомата: 
сколько сейчас купюр каждого номинала и общая сумма. Если файла нет — банкомат «пустой».
При вводе «+» заполняются недостающие купюры и выводится информация о текущем состоянии банкомата: сколько сейчас купюр каждого номинала и общая сумма. Количество купюр рассчитывается так,
чтобы банкомат был заполнен полностью. Все купюры при этом выбираются случайным образом.
При вводе «−» симулируется снятие пользователем денег. Пользователь указывает сумму с точностью до 100 рублей. Считайте, что каждый клиент обладает неограниченным балансом в системе
и теоретически может снять любую сумму. Выдача происходит начиная с купюр большего номинала. Если запрошенная сумма не может быть снята из-за отсутствия подходящих купюр в машине, 
показывается сообщение, что эта операция невозможна. После выдачи денег на экран выдаётся информация о текущем состоянии банкомата: сколько сейчас купюр каждого номинала и общая сумма.
При выходе из программы сохраняем состояние банкомата в файл. 
Рекомендации
Вы можете хранить массив купюр целиком, помечая отсутствующие позиции нулями.
Выход из программы рекомендуется сделать по отдельной команде, а команды «+» и «−» получать в цикле.
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

const string BIN_FILE = "atm.bin";
const int MAX_BILLS = 1000;
const int DENOMS_COUNT = 6;
const int DENOMS[DENOMS_COUNT] = { 100, 200, 500, 1000, 2000, 5000 };

void load_state(vector<int>& bills) {
    bills.assign(MAX_BILLS, 0);
    ifstream in(BIN_FILE, ios::binary);
    if (!in) {
       
        return;
    }

    for (int i = 0; i < MAX_BILLS && in; ++i) {
        int val = 0;
        in.read(reinterpret_cast<char*>(&val), sizeof(val));
        if (in.gcount() == sizeof(val)) bills[i] = val;
        else bills[i] = 0;
    }
    in.close();
}

void save_state(const vector<int>& bills) {
    ofstream out(BIN_FILE, ios::binary | ios::trunc);
    for (int i = 0; i < MAX_BILLS; ++i) {
        int val = bills[i];
        out.write(reinterpret_cast<const char*>(&val), sizeof(val));
    }
    out.close();
}

void display_status(const vector<int>& bills) {

    int counts[DENOMS_COUNT] = { 0 };
    long long total = 0;
    int occupied = 0;
    for (int i = 0; i < MAX_BILLS; ++i) {
        int b = bills[i];
        if (b == 0) continue;
        occupied++;
        total += b;
        for (int j = 0; j < DENOMS_COUNT; ++j) {
            if (b == DENOMS[j]) {
                counts[j]++;
                break;
            }
        }
    }
    cout << "=== ATM status ===\n";
    for (int j = 0; j < DENOMS_COUNT; ++j) {
        cout << "Denom " << DENOMS[j] << ": " << counts[j] << " pcs\n";
    }
    cout << "Occupied slots: " << occupied << " / " << MAX_BILLS << "\n";
    cout << "Total cash: " << total << " RUB\n";
    cout << "==================\n";
}

void fill_random(vector<int>& bills) {

    int free_slots = 0;
    for (int i = 0; i < MAX_BILLS; ++i) if (bills[i] == 0) free_slots++;
    if (free_slots == 0) {
        cout << "ATM is already full (" << MAX_BILLS << " bills).\n";
        return;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, DENOMS_COUNT - 1);


    vector<int> free_idx;
    for (int i = 0; i < MAX_BILLS; ++i) if (bills[i] == 0) free_idx.push_back(i);

    shuffle(free_idx.begin(), free_idx.end(), gen);

    for (size_t k = 0; k < free_idx.size(); ++k) {
        int slot = free_idx[k];
        int denom_index = dist(gen);
        bills[slot] = DENOMS[denom_index];
    }

    cout << "Filled " << free_idx.size() << " missing bills randomly.\n";
}

bool try_withdraw(vector<int>& bills, int amount) {
    if (amount <= 0 || amount % 100 != 0) {
        cout << "Amount must be positive and a multiple of 100.\n";
        return false;
    }

 
    int available[DENOMS_COUNT] = { 0 };
    for (int i = 0; i < MAX_BILLS; ++i) {
        int b = bills[i];
        if (b == 0) continue;
        for (int j = 0; j < DENOMS_COUNT; ++j)
            if (b == DENOMS[j]) { available[j]++; break; }
    }


    int need[DENOMS_COUNT] = { 0 };
    int remain = amount;
    for (int j = DENOMS_COUNT - 1; j >= 0; --j) {
        if (remain <= 0) break;
        int take = remain / DENOMS[j];
        if (take > 0) {
            if (take <= available[j]) {
                need[j] = take;
            }
            else {
                need[j] = available[j];
            }
            remain -= need[j] * DENOMS[j];
        }
    }

    if (remain != 0) {
       
        cout << "Cannot dispense the requested amount with available bills (greedy order).\n";
        return false;
    }


    for (int j = 0; j < DENOMS_COUNT; ++j) {
        int to_remove = need[j];
        if (to_remove == 0) continue;
        for (int i = 0; i < MAX_BILLS && to_remove > 0; ++i) {
            if (bills[i] == DENOMS[j]) {
                bills[i] = 0;
                --to_remove;
            }
        }
    }

    cout << "Dispensed " << amount << " RUB.\n";
    return true;
}

int main() {
    vector<int> bills;
    load_state(bills);

    cout << "ATM simulator started.\n";

    display_status(bills);

    while (true) {
        cout << "Enter command (+ fill, - withdraw, q quit): ";
        string cmd;
        if (!(cin >> cmd)) break;

        if (cmd == "+") {
            fill_random(bills);
            display_status(bills);
        }
        else if (cmd == "-") {
            cout << "Enter amount to withdraw (multiple of 100): ";
            int amount = 0;
            if (!(cin >> amount)) {

                cin.clear();
                string junk;
                cin >> junk; 
                cout << "Bad input.\n";
                continue;
            }
            bool ok = try_withdraw(bills, amount);
            if (ok) display_status(bills);
            else {

                display_status(bills);
            }
        }
        else if (cmd == "q" || cmd == "Q") {

            save_state(bills);
            cout << "ATM state saved. Exiting.\n";
            break;
        }
        else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
