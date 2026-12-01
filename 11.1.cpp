#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void printfilecontext(const char *fname0) //  виводить на екран вміст файлу fname0
{
    ifstream file(fname0);
    string line;
    if (file.is_open())
    {
        while (getline(file, line))
        {
            cout << line << endl;
        }
        cout << endl;
    }
}

// Функція повертає 1, якщо 3-тю кому знайдено, і 0 — якщо ні.
// Координати записуються у змінні targetLine та targetPos.
int processTXT(const char *fname0, int &targetLine, int &targetPos)
{
    ifstream file(fname0);
    if (!file.is_open())
        return 0; // Якщо файл не відкрився

    string line;
    int count = 0;       // Лічильник ком
    int currentLine = 0; // Лічильник рядків

    while (getline(file, line))
    {
        currentLine++; // Новий рядок (нумерація з 1)

        for (unsigned int i = 0; i < line.length(); i++)
        {
            if (line[i] == ',')
            {
                count++;
                if (count == 3)
                {
                    targetLine = currentLine; // Записуємо номер рядка
                    targetPos = i + 1;        // Записуємо позицію в рядку (з 1). Якщо треба з 0 — приберіть "+ 1"
                    return 1;                 // Виходимо з функції (break після return не потрібен)
                }
            }
        }
    }

    return 0; // Якщо у файлі менше 3-х ком
}

int main()
{
    const char *filename = "t.txt";
    printfilecontext(filename);

    int lineNum = 0, posNum = 0;

    if (processTXT(filename, lineNum, posNum) == 1)
    {
        cout << "Третя кома знайдена! Рядок: " << lineNum << ", позиція: " << posNum << endl;
    }
    else
    {
        cout << "У файлі менше трьох ком,або він не відкрився" << endl;
    }

    return 0;
}
