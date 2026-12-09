// Лабораторна робота № 12.2 (рівень B, варіант 22)
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cstring>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

enum Specialty                      // переліки для представлення спеціальності
{
    COMPUTER_SCIENCE,               // Комп'ютерні науки
    INFORMATICS,                    // Інформатика
    MATH_ECONOMICS,                 // Математика та економіка
    PHYSICS_INFORMATICS,            // Фізика та інформатика
    LABOR_TRAINING                  // Трудове навчання
};

union ThirdGrade                    // третя оцінка залежить від спеціальності:
{
    int programming;                // - Комп'ютерні науки: програмування
    int numericalMethods;           // - Інформатика: чисельні методи
    int pedagogy;                   // - інші спеціальності: педагогіка
};

struct Student                      // запис файлу
{
    char surname[40];               // прізвище (до 18 символів UTF-8)
    int course;                     // курс (ціле число)
    Specialty specialty;            // спеціальність
    int physics;                    // оцінка з фізики
    int math;                       // оцінка з математики
    ThirdGrade third;               // третя оцінка (об'єднання)
};

const char* SpecialtyName(Specialty s)      // повертає назву спеціальності
{
    static const char* names[] = {
        "Комп'ютерні науки", "Інформатика", "Математика та економіка",
        "Фізика та інформатика", "Трудове навчання" };
    return names[s];
}

int GetThirdGrade(const Student& s)         // повертає третю оцінку студента
{                                           // з потрібного члена об'єднання
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: return s.third.programming;
    case INFORMATICS:      return s.third.numericalMethods;
    default:               return s.third.pedagogy;
    }
}

double Average(const Student& s)            // повертає середній бал студента
{
    return (s.physics + s.math + GetThirdGrade(s)) / 3.0;
}

int Utf8Length(const string& s)             // повертає кількість символів у рядку UTF-8
{
    int n = 0;
    for (size_t i = 0; i < s.length(); i++)
        if (((unsigned char)s[i] & 0xC0) != 0x80)
            n++;
    return n;
}

int ReadIntInRange(const string& prompt, int lo, int hi)    // ввід цілого з
{                                                           // контролем помилок
    string line;
    int v;
    char extra;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return lo;                      // кінець вводу
        istringstream is(line);
        if ((is >> v) && !(is >> extra) && v >= lo && v <= hi)
            return v;
        cout << "Помилка: введіть ціле число від " << lo << " до " << hi << endl;
    }
}

string ReadSurname(const string& prompt)    // ввід непорожнього прізвища
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))
            return "";
        int charLen = Utf8Length(s);
        if (charLen >= 1 && charLen <= 18 && s.length() < sizeof(Student::surname))
            return s;
        cout << "Помилка: прізвище має містити від 1 до 18 символів" << endl;
    }
}

Specialty ReadSpecialty()                   // ввід спеціальності (вибір з переліку)
{
    cout << "Оберіть спеціальність:" << endl;
    for (int i = COMPUTER_SCIENCE; i <= LABOR_TRAINING; i++)
        cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;
    return (Specialty)(ReadIntInRange("Спеціальність (1-5): ", 1, 5) - 1);
}

Student ReadStudent()                       // ввід даних одного студента
{
    Student s;
    memset(&s, 0, sizeof(Student));
    string surname = ReadSurname("Прізвище: ");
    strcpy(s.surname, surname.c_str());
    s.course = ReadIntInRange("Курс (1-6): ", 1, 6);
    s.specialty = ReadSpecialty();
    s.physics = ReadIntInRange("Оцінка з фізики (2-5): ", 2, 5);
    s.math = ReadIntInRange("Оцінка з математики (2-5): ", 2, 5);
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE:
        s.third.programming = ReadIntInRange("Оцінка з програмування (2-5): ", 2, 5);
        break;
    case INFORMATICS:
        s.third.numericalMethods = ReadIntInRange("Оцінка з чисельних методів (2-5): ", 2, 5);
        break;
    default:
        s.third.pedagogy = ReadIntInRange("Оцінка з педагогіки (2-5): ", 2, 5);
        break;
    }
    return s;
}

bool CreateBIN(const string& fname)         // формування файлу з введених записів
{
    ofstream fout(fname, ios::binary);
    if (!fout.is_open())
        return false;
    int more;
    do
    {
        cout << endl;
        Student s = ReadStudent();
        fout.write((char*)&s, sizeof(Student));
        more = ReadIntInRange("Додати ще одного студента? (1 - так, 0 - ні): ", 0, 1);
    } while (more == 1);
    fout.close();
    return true;
}

string PadLeft(const string& text, int width)   // вирівнювання по лівому краю з відступом
{
    string t = " " + text;
    int len = Utf8Length(t);
    return t + string(len < width ? width - len : 0, ' ');
}

string PadCenter(const string& text, int width) // вирівнювання тексту по центру
{
    int len = Utf8Length(text);
    if (len >= width)
        return text;
    int leftPad = (width - len) / 2;
    int rightPad = width - len - leftPad;
    return string(leftPad, ' ') + text + string(rightPad, ' ');
}

int ColumnWidth(int c)                      // компактна ширина кожного з 9 стовпців
{
    static const int w[9] = { 4, 16, 6, 25, 8, 8, 8, 8, 8 };
    return w[c];
}

int TotalTableWidth()                       // повна ширина таблиці з урахуванням 10 меж '|'
{
    int total = 10;
    for (int c = 0; c < 9; c++)
        total += ColumnWidth(c);
    return total;
}

void PrintDoubleLine()                      // подвійна верхня/нижня межа з '='
{
    cout << string(TotalTableWidth(), '=') << endl;
}

void PrintSingleLine()                      // одинарна роздільна лінія шапки з '-'
{
    cout << string(TotalTableWidth(), '-') << endl;
}

void PrintHeader()                          // заголовок та шапка таблиці
{
    static const char* h[9] = {
        "№", "Прізвище", "Курс", "Спеціальність",
        "Фізика", "Матем.", "Прогр.", "Чис.м.", "Педаг."
    };

    int fullWidth = TotalTableWidth();
    cout << endl;
    PrintDoubleLine();
    cout << "|" << PadCenter("СПИСОК СТУДЕНТІВ ГРУПИ", fullWidth - 2) << "|" << endl;
    PrintSingleLine();
    cout << "|";
    for (int c = 0; c < 9; c++)
        cout << PadCenter(h[c], ColumnWidth(c)) << "|";
    cout << endl;
    PrintSingleLine();
}

void PrintRow(int no, const Student& s)     // виведення одного рядка таблиці
{
    string cell[9];
    cell[0] = to_string(no);
    cell[1] = s.surname;
    cell[2] = to_string(s.course);
    cell[3] = SpecialtyName(s.specialty);
    cell[4] = to_string(s.physics);
    cell[5] = to_string(s.math);
    for (int c = 6; c < 9; c++)
        cell[c] = "";

    switch (s.specialty)                    // заповнена лише одна з трьох клітинок
    {
    case COMPUTER_SCIENCE: cell[6] = to_string(s.third.programming); break;
    case INFORMATICS:      cell[7] = to_string(s.third.numericalMethods); break;
    default:               cell[8] = to_string(s.third.pedagogy); break;
    }

    cout << "|";
    for (int c = 0; c < 9; c++)
    {
        if (c == 1 || c == 3)               // Прізвище та Спеціальність — по лівому краю
            cout << PadLeft(cell[c], ColumnWidth(c)) << "|";
        else                                // Номер, курс та оцінки — строго по центру
            cout << PadCenter(cell[c], ColumnWidth(c)) << "|";
    }
    cout << endl;
}

bool PrintTable(const string& fname)        // виведення файлу у вигляді таблиці
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return false;
    PrintHeader();
    Student s;
    int no = 0;
    while (fin.read((char*)&s, sizeof(Student)))
        PrintRow(++no, s);
    PrintDoubleLine();
    fin.close();
    return true;
}

bool HasNoThrees(const Student& s)          // чи вчиться студент без трійок
{                                           // (усі три оцінки - 4 або 5)
    return s.physics >= 4 && s.math >= 4 && GetThirdGrade(s) >= 4;
}

int CountStudentsWithoutThrees(const string& fname)  // кількість студентів без трійок
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return -1;
    int k = 0;
    Student s;
    while (fin.read((char*)&s, sizeof(Student)))
        if (HasNoThrees(s))
            k++;
    fin.close();
    return k;
}

double PercentLowAverage(const string& fname)        // процент студентів із середнім балом < 4
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return -1;
    int total = 0, low = 0;
    Student s;
    while (fin.read((char*)&s, sizeof(Student)))
    {
        total++;
        if (Average(s) < 4.0)
            low++;
    }
    fin.close();
    if (total == 0)
        return 0.0;
    return 100.0 * low / total;
}
#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    string fname;
    cout << "Введіть ім'я файлу: ";
    getline(cin, fname);

    if (!CreateBIN(fname))
    {
        cout << "Помилка: не вдалося створити файл '" << fname << "'" << endl;
        return 1;
    }

    PrintTable(fname);

    int k = CountStudentsWithoutThrees(fname);
    cout << endl << "Кількість студентів, які вчаться без трійок: " << k << endl;

    double p = PercentLowAverage(fname);
    cout << fixed << setprecision(2)
        << "Процент студентів із середнім балом меншим за 4: " << p << " %" << endl;

    return 0;
}
#endif