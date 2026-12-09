#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void CreateBIN(const char* fname) // створення файлу символів з введених рядків
{
    ofstream fout(fname, ios::binary); // відкрили файл для запису
    if (!fout.is_open())
    {
        cout << "Error: cannot open file '" << fname << "'" << endl;
        return;
    }

    char ch;                            // відповідь користувача – чи продовжувати введення
    string s;                           // введений користувачем рядок
    do
    {
        cin.get();                      // очищуємо буфер клавіатури – щоб не було символу
        cin.sync();                     // "кінець рядка", який залишився після вводу числа
        cout << "enter line: "; getline(cin, s); // ввели рядок
        for (unsigned i = 0; i < s.length(); i++) // скануємо введений рядок
            fout.write((char*)&s[i], sizeof(s[i])); // записали символ у файл
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(const char* fname) // виведення файлу на екран
{
    ifstream fin(fname, ios::binary);   // відкрили файл для зчитування
    if (!fin.is_open())
    {
        cout << "Error: cannot open file '" << fname << "'" << endl;
        return;
    }

    char c;                             // прочитаний символ
    while (fin.read((char*)&c, sizeof(c))) // поки можна прочитати символ
    {
        cout << c << endl;              // виводимо його на екран
    }
    cout << endl;
}

void ProcessBIN1(const char* fname, const char* gname) // переписати із файлу f
{                                                       // у файл g символи, які не є цифрами
    ifstream f(fname, ios::binary);     // відкрили файл для зчитування
    if (!f.is_open())
    {
        cout << "Error: cannot open file '" << fname << "'" << endl;
        return;
    }
    ofstream g(gname, ios::binary);     // відкрили файл для запису
    if (!g.is_open())
    {
        cout << "Error: cannot open file '" << gname << "'" << endl;
        return;
    }

    char c;                             // прочитаний символ
    while (f.read((char*)&c, sizeof(c))) // поки можна прочитати символ
    {
        if (c < '0' || c > '9')         // якщо символ не є зображенням цифри
            g.write((char*)&c, sizeof(c)); // записуємо його у файл g
    }
}

int main()
{
    char fname[100];                    // ім'я першого файлу
    cout << "enter file name 1: "; cin >> fname;
    CreateBIN(fname);                   // ввели рядки файлу з клавіатури
    PrintBIN(fname);                    // вивели вміст першого файлу на екран

    char gname[100];                    // ім'я другого файлу
    cout << "enter file name 2: "; cin >> gname;
    ProcessBIN1(fname, gname);          // символи, які не є цифрами
    PrintBIN(gname);                    // вивели вміст результуючого файлу на екран
    return 0;
}
