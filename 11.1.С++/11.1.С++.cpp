#include <iostream>
#include <fstream>
#include <string>

using namespace std;


int CountSymbols(const string& ftxt)
{
    ifstream fin(ftxt);            // відкрили файл для зчитування
    if (!fin.is_open())
        return -1;                  // файл не вдалося відкрити

    int k = 0;                    
    string s;                       
    while (getline(fin, s))        
    {                               
        for (size_t i = 0; i < s.length(); i++)
            if (s[i] == '+' || s[i] == '-' || s[i] == '=')
                k++;
    }

    return k;                       
}

int main()
{
    string ftxt;                   
    cout << "enter file name: ";
    cin >> ftxt;

    int k = CountSymbols(ftxt);
    if (k < 0)
        cout << "Error: cannot open file '" << ftxt << "'" << endl;
    else
        cout << "k(+, -, =) = " << k << endl;

    return 0;
}