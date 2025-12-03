#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>
#include <locale.h>

using namespace std;

struct Price
{
    char nazva[100];   
    char magazin[100]; 
    double vartist;    
};

// Прототипи функцій
void Create(Price* p, const int N);
void Print(Price* p, const int N);
void Sort(Price* p, const int N);
void PrintByShop(Price* p, const int N);
void SaveToFile(Price* p, const int N, const char* filename);
void LoadFromFile(Price*& p, int& N, const char* filename);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Ukrainian");

    char filename[100];
    int N = 0;
    Price* p = nullptr;
    int menuItem;

    do {
        cout << endl << "==================================" << endl;
        cout << "Головне меню (Варіант 19 - Price):" << endl;
        cout << " [1] - Введення даних про товари" << endl;
        cout << " [2] - Вивід даних на екран" << endl;
        cout << " [3] - Сортування за назвою товару" << endl;
        cout << " [4] - Пошук товарів за назвою магазину" << endl;
        cout << " [5] - Запис даних у файл" << endl;
        cout << " [6] - Зчитування даних із файлу" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "==================================" << endl;

        cout << "Введіть номер пункту: ";
        cin >> menuItem;
        cin.ignore(); 

        switch (menuItem)
        {
        case 1:
            if (p != nullptr) delete[] p;

            do {
                cout << "Введіть кількість товарів N (>0): ";
                cin >> N;
            } while (N <= 0);

            cin.ignore(); 

            p = new Price[N];
            Create(p, N);
            break;

        case 2:
            if (p != nullptr && N > 0)
                Print(p, N);
            else
                cout << "Помилка: Дані відсутні! Спочатку створіть або завантажте масив." << endl;
            break;

        case 3:
            if (p != nullptr && N > 0) {
                Sort(p, N);
                cout << "Масив впорядковано за алфавітом (назва товару)!" << endl;
            }
            else
                cout << "Помилка: Дані відсутні!" << endl;
            break;

        case 4:
            if (p != nullptr && N > 0)
                PrintByShop(p, N);
            else
                cout << "Помилка: Дані відсутні!" << endl;
            break;

        case 5:
            if (p != nullptr && N > 0) {
                cout << "Введіть ім'я файлу для запису (напр. data.bin): ";
                cin.getline(filename, 99);
                SaveToFile(p, N, filename);
            }
            else
                cout << "Немає даних для запису." << endl;
            break;

        case 6:
            cout << "Введіть ім'я файлу для зчитування: ";
            cin.getline(filename, 99);
            LoadFromFile(p, N, filename);
            break;

        case 0:
            cout << "Робота завершена." << endl;
            break;

        default:
            cout << "Невірний пункт меню! Спробуйте ще раз." << endl;
        }
    } while (menuItem != 0);

    if (p != nullptr) delete[] p;
    return 0;
}

void Create(Price* p, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << endl << "Товар № " << i + 1 << ":" << endl;

        cout << " Назва товару: ";
        cin.getline(p[i].nazva, 100);

        cout << " Назва магазину: ";
        cin.getline(p[i].magazin, 100);

        cout << " Вартість (грн): ";
        cin >> p[i].vartist;
        cin.ignore(); 
    }
}

void Print(Price* p, const int N)
{
    cout << "====================================================================" << endl;
    cout << "| № |       Назва товару       |     Назва магазину     | Вартість |" << endl;
    cout << "--------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(24) << left << p[i].nazva
            << "| " << setw(22) << left << p[i].magazin
            << "| " << setw(8) << right << fixed << setprecision(2) << p[i].vartist << " |" << endl;
    }
    cout << "====================================================================" << endl;
}

void Sort(Price* p, const int N)
{
    Price tmp;
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - 1 - i; j++)
        {
            if (strcmp(p[j].nazva, p[j + 1].nazva) > 0)
            {
                tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

void PrintByShop(Price* p, const int N)
{
    char shopName[100];
    cout << endl << "Введіть назву магазину для пошуку: ";
    cin.getline(shopName, 100);

    bool found = false;
    cout << endl << "Результати пошуку в магазині \"" << shopName << "\":" << endl;
    cout << "----------------------------------------------------" << endl;

    for (int i = 0; i < N; i++)
    {
        if (strcmp(p[i].magazin, shopName) == 0)
        {
            found = true;
            cout << "Товар: " << setw(20) << left << p[i].nazva
                << " | Ціна: " << p[i].vartist << " грн" << endl;
        }
    }
    cout << "----------------------------------------------------" << endl;

    if (!found)
        cout << "Товарів у цьому магазині не знайдено." << endl;
}

void SaveToFile(Price* p, const int N, const char* filename)
{
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Помилка відкриття файлу для запису!" << endl;
        return;
    }
    fout.write((char*)&N, sizeof(N));
    for (int i = 0; i < N; i++)
        fout.write((char*)&p[i], sizeof(Price));

    fout.close();
    cout << "Дані успішно збережено у файл " << filename << endl;
}

void LoadFromFile(Price*& p, int& N, const char* filename)
{
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Помилка відкриття файлу або файл не існує!" << endl;
        return;
    }

    if (p != nullptr) delete[] p; 

    fin.read((char*)&N, sizeof(N));

    p = new Price[N];
    for (int i = 0; i < N; i++)
        fin.read((char*)&p[i], sizeof(Price));

    fin.close();
    cout << "Дані успішно зчитано з файлу." << endl;
}