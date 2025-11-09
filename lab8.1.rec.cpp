#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

bool HasPair(const char* str, int i = 0)
{
    // якщо кінець рядка або залишився лише 1 символ  пари бути не може
    if (str[i + 1] == 0)
        return false;

    // якщо знайдено пару повертаємо true
    if ((str[i] == 'S' && str[i + 1] == 'Q') || (str[i] == 'Q' && str[i + 1] == 'S'))
        return true;

    return HasPair(str, i + 1);
}

char* ReplacePairs(char* dest, const char* str, char* t, int i = 0)
{
    if (str[i] == 0)
    {
        *t = '\0';
        return dest;
    }

    // якщо знайдено пару SQ або QS додаємо "***" і переходимо далі через 2 символи
    if (str[i + 1] != 0 && ((str[i] == 'S' && str[i + 1] == 'Q') || (str[i] == 'Q' && str[i + 1] == 'S')))
    {
        strcat(t, "***");         
        return ReplacePairs(dest, str, t + 3, i + 2);
    }
    else
    {
        // якщо не пара просто копіюємо символ і йдемо далі
        *t++ = str[i];
        *t = '\0';
        return ReplacePairs(dest, str, t, i + 1);
    }
}

int main()
{
    char str[101];

    cout << "Enter string: ";
    cin.getline(str, 100);

    if (HasPair(str))
        cout << "There IS a pair 'SQ' or 'QS' in the string.\n";
    else
        cout << "There is NO pair 'SQ' or 'QS' in the string.\n";

    char* dest = new char[strlen(str) * 3 + 1];
    dest[0] = '\0';

    ReplacePairs(dest, str, dest);

    cout << "Modified string: " << dest << endl;

    delete[] dest;
    return 0;
}
