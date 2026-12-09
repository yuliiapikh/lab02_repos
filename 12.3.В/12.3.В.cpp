// Лабораторна робота № 12.3 (рівень B, варіант 22)
#define _CRT_SECURE_NO_WARNINGS
#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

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
    char surname[32];               // прізвище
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
{                                           // (до 15 символів UTF-8 і не довше 31 байта)
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))
            return "";
        int charLen = Utf8Length(s);
        if (charLen >= 1 && charLen <= 15 && s.length() < sizeof(Student::surname))
            return s;
        cout << "Помилка: прізвище має містити від 1 до 15 символів" << endl;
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

// ---------- форматування та виведення компактної таблиці ----------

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

void PrintHeader(const string& title = "СПИСОК СТУДЕНТІВ ГРУПИ") // заголовок і шапка
{
    static const char* h[9] = {
        "№", "Прізвище", "Курс", "Спеціальність",
        "Фізика", "Матем.", "Прогр.", "Чис.м.", "Педаг."
    };

    int fullWidth = TotalTableWidth();
    cout << endl;
    PrintDoubleLine();
    cout << "|" << PadCenter(title, fullWidth - 2) << "|" << endl;
    PrintSingleLine();
    cout << "|";
    for (int c = 0; c < 9; c++)
        cout << PadCenter(h[c], ColumnWidth(c)) << "|";
    cout << endl;
    PrintSingleLine();
}

void PrintRow(int no, const Student& s)     // виводить один рядок таблиці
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
    PrintHeader("СПИСОК СТУДЕНТІВ ГРУПИ");
    Student s;
    int no = 0;
    while (fin.read((char*)&s, sizeof(Student)))
        PrintRow(++no, s);
    PrintDoubleLine();
    fin.close();
    return true;
}

// ---------- прямий доступ до записів файлів ----------

void fReadStudent(fstream& f, int i, Student& s)        // читає i-й запис файлу
{
    f.seekg(i * (long)sizeof(Student));
    f.read((char*)&s, sizeof(Student));
}

void fWriteStudent(fstream& f, int i, const Student& s) // записує i-й запис файлу
{
    f.seekp(i * (long)sizeof(Student));
    f.write((char*)&s, sizeof(Student));
}

int fReadIndex(fstream& f, int i)                       // читає i-й елемент індексного файлу
{
    int x = 0;
    f.seekg(i * (long)sizeof(int));
    f.read((char*)&x, sizeof(int));
    return x;
}

void fWriteIndex(fstream& f, int i, int x)              // записує i-й елемент індексного файлу
{
    f.seekp(i * (long)sizeof(int));
    f.write((char*)&x, sizeof(int));
}

int CountRecords(fstream& f, int recordSize)            // повертає кількість записів файлу
{
    f.seekg(0, ios::end);
    return (int)(f.tellg() / recordSize);
}

// ---------- порівняння записів ----------

int CompareCourseSpecialty(const Student& a, const Student& b)  // порівнює за курсом,
{                                                               // потім за назвою спеціальності
    if (a.course != b.course)
        return a.course < b.course ? -1 : 1;
    return strcmp(SpecialtyName(a.specialty), SpecialtyName(b.specialty));
}

int ComparePhysical(const Student& a, const Student& b) // порядок фізичного впорядкування:
{                                                       // прізвища - за спаданням
    int c = CompareCourseSpecialty(a, b);
    if (c != 0)
        return c;
    return -strcmp(a.surname, b.surname);
}

int CompareIndexed(const Student& a, const Student& b)  // порядок індексного впорядкування:
{                                                       // прізвища - за зростанням
    int c = CompareCourseSpecialty(a, b);
    if (c != 0)
        return c;
    return strcmp(a.surname, b.surname);
}

int CompareWithKey(int course, Specialty specialty, const string& surname,
    const Student& s)                    // порівнює шуканий ключ із записом
{
    if (course != s.course)
        return course < s.course ? -1 : 1;
    int c = strcmp(SpecialtyName(specialty), SpecialtyName(s.specialty));
    if (c != 0)
        return c;
    return strcmp(surname.c_str(), s.surname);
}

// ---------- фізичне впорядкування ----------

bool PhysicalSort(const string& fname)      // фізичне впорядкування файлу: обмінне
{                                           // сортування з прямим доступом до файлу
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f.is_open())
        return false;
    int n = CountRecords(f, sizeof(Student));
    for (int i0 = 1; i0 < n; i0++)
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            Student a, b;
            fReadStudent(f, i1, a);
            fReadStudent(f, i1 + 1, b);
            if (ComparePhysical(a, b) > 0)  // записи стоять у неправильному порядку -
            {                               // міняємо їх місцями
                fWriteStudent(f, i1, b);
                fWriteStudent(f, i1 + 1, a);
            }
        }
    f.close();
    return true;
}

// ---------- індексне впорядкування ----------

bool InitIndexFile(const string& fname, const string& iname)    // створює індексний файл
{                                                               // з номерами 0, 1, 2, ...
    fstream f(fname, ios::binary | ios::in);
    ofstream g(iname, ios::binary);
    if (!f.is_open() || !g.is_open())
        return false;
    int n = CountRecords(f, sizeof(Student));
    for (int i = 0; i < n; i++)
        g.write((char*)&i, sizeof(int));
    f.close();
    g.close();
    return true;
}

bool SortIndexFile(const string& fname, const string& iname)   // впорядковує індексний файл:
{                                                              // записи основного файлу
    fstream f(fname, ios::binary | ios::in);                   // не переміщуються
    fstream g(iname, ios::binary | ios::in | ios::out);
    if (!f.is_open() || !g.is_open())
        return false;
    int n = CountRecords(g, sizeof(int));
    for (int i0 = 1; i0 < n; i0++)
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            int ia = fReadIndex(g, i1);
            int ib = fReadIndex(g, i1 + 1);
            Student a, b;
            fReadStudent(f, ia, a);
            fReadStudent(f, ib, b);
            if (CompareIndexed(a, b) > 0)
            {
                fWriteIndex(g, i1, ib);
                fWriteIndex(g, i1 + 1, ia);
            }
        }
    f.close();
    g.close();
    return true;
}

bool BuildIndexFile(const string& fname, const string& iname)  // побудова індексного файлу
{
    return InitIndexFile(fname, iname) && SortIndexFile(fname, iname);
}

bool PrintTableIndexed(const string& fname, const string& iname)   // виведення файлу
{                                                                  // в індексному порядку
    fstream f(fname, ios::binary | ios::in);
    fstream g(iname, ios::binary | ios::in);
    if (!f.is_open() || !g.is_open())
        return false;
    int n = CountRecords(g, sizeof(int));
    PrintHeader("СПИСОК СТУДЕНТІВ ГРУПИ (індексне впорядкування)");
    for (int i = 0; i < n; i++)
    {
        Student s;
        fReadStudent(f, fReadIndex(g, i), s);
        PrintRow(i + 1, s);
    }
    PrintDoubleLine();
    f.close();
    g.close();
    return true;
}

// ---------- бінарний пошук ----------

int BinarySearchStudent(const string& fname, const string& iname, const string& surname,
    int course, Specialty specialty)                       // бінарний пошук в індексно
{                                                          // впорядкованому файлі: повертає 1 -
    fstream f(fname, ios::binary | ios::in);               // знайдено, 0 - не знайдено,
    fstream g(iname, ios::binary | ios::in);               // -1 - помилка файлу
    if (!f.is_open() || !g.is_open())
        return -1;
    int lo = 0, hi = CountRecords(g, sizeof(int)) - 1;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        Student s;
        fReadStudent(f, fReadIndex(g, mid), s);
        int c = CompareWithKey(course, specialty, surname, s);
        if (c == 0)
        {
            f.close();
            g.close();
            return 1;
        }
        if (c < 0)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    f.close();
    g.close();
    return 0;
}
#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    string fname;                           // ім'я основного файлу
    cout << "Введіть ім'я файлу: ";
    getline(cin, fname);
    string iname = fname + ".idx";          // ім'я індексного файлу
    bool indexReady = false;                // чи актуальний індексний файл

    int choice;
    do
    {
        cout << endl << "МЕНЮ" << endl
            << " 1 - сформувати файл" << endl
            << " 2 - вивести таблицю на екран" << endl
            << " 3 - фізично впорядкувати файл" << endl
            << " 4 - побудувати індексний файл" << endl
            << " 5 - вивести таблицю в індексному порядку" << endl
            << " 6 - бінарний пошук студента" << endl
            << " 0 - вихід" << endl;
        choice = ReadIntInRange("Ваш вибір: ", 0, 6);
        switch (choice)
        {
        case 1:
            if (!CreateBIN(fname))
                cout << "Помилка: не вдалося створити файл" << endl;
            indexReady = false;
            break;
        case 2:
            if (!PrintTable(fname))
                cout << "Помилка: не вдалося відкрити файл" << endl;
            break;
        case 3:
            if (!PhysicalSort(fname))
                cout << "Помилка: не вдалося відкрити файл" << endl;
            else
                cout << "Файл фізично впорядковано. Перебудуйте індексний файл (пункт 4)." << endl;
            indexReady = false;
            break;
        case 4:
            if (!BuildIndexFile(fname, iname))
                cout << "Помилка: не вдалося побудувати індексний файл" << endl;
            else
            {
                cout << "Індексний файл успішно побудовано." << endl;
                indexReady = true;
            }
            break;
        case 5:
            if (!indexReady)
                cout << "Спочатку побудуйте індексний файл (пункт 4)." << endl;
            else if (!PrintTableIndexed(fname, iname))
                cout << "Помилка: не вдалося відкрити файл" << endl;
            break;
        case 6:
            if (!indexReady)
                cout << "Спочатку побудуйте індексний файл (пункт 4)." << endl;
            else
            {
                string surname = ReadSurname("Прізвище: ");
                int course = ReadIntInRange("Курс (1-6): ", 1, 6);
                Specialty specialty = ReadSpecialty();
                int r = BinarySearchStudent(fname, iname, surname, course, specialty);
                if (r < 0)
                    cout << "Помилка: не вдалося відкрити файл" << endl;
                else if (r == 1)
                    cout << "Такий студент навчається на вказаному курсі та спеціальності." << endl;
                else
                    cout << "Такого студента не знайдено." << endl;
            }
            break;
        }
    } while (choice != 0);

    return 0;
}
#endif