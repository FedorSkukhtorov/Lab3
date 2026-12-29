#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iomanip>
#include <cctype>

using namespace std;

// ============================================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
// ============================================================

int readInt(const char* prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Ошибка: число должно быть в диапазоне ["
                 << minVal << "; " << maxVal << "].\n";
        } else {
            cout << "Ошибка: введите целое число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

char readChar(const char* prompt) {
    cout << prompt;
    char c;
    cin >> c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return c;
}

string readString(const char* prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ============================================================
// ЗАДАЧА 1. Подсчёт цифр и разрядов числа (счастливые билеты)
// ============================================================

bool isLucky(int number) {
    if (number < 0 || number > 999999) return false;
    int first3 = 0, last3 = 0;
    int n = number;
    for (int i = 0; i < 3; i++) {
        last3 += n % 10;
        n /= 10;
    }
    for (int i = 0; i < 3; i++) {
        first3 += n % 10;
        n /= 10;
    }
    return first3 == last3;
}

int countLuckyInRange(int from, int to) {
    int count = 0;
    for (int i = from; i <= to; i++)
        if (isLucky(i)) count++;
    return count;
}

void printFirstNLucky(int n) {
    int found = 0;
    for (int i = 0; i <= 999999 && found < n; i++) {
        if (isLucky(i)) {
            cout << setw(6) << setfill('0') << i << setfill(' ') << "\n";
            found++;
        }
    }
}

void task1() {
    cout << "\n--- Счастливые билеты ---\n";
    int choice = readInt("1. Проверить число\n2. Количество в диапазоне\n3. Первые n счастливых\n0. Назад\nВыбор: ", 0, 3);
    if (choice == 0) return;

    if (choice == 1) {
        int num = readInt("Введите номер билета (0-999999): ", 0, 999999);
        cout << (isLucky(num) ? "Счастливый!" : "Не счастливый.") << "\n";
    } else if (choice == 2) {
        int from = readInt("От: ", 0, 999999);
        int to = readInt("До: ", from, 999999);
        cout << "Счастливых билетов: " << countLuckyInRange(from, to) << "\n";
    } else if (choice == 3) {
        int n = readInt("Сколько вывести? (1-20): ", 1, 20);
        printFirstNLucky(n);
    }
}

// ============================================================
// ЗАДАЧА 2. Ёлочка из символов (вложенные циклы)
// ============================================================

void drawFirTree(int height, char needle, char trunk) {
    for (int i = 1; i <= height; i++) {
        for (int j = 0; j < height - i; j++) cout << ' ';
        for (int j = 0; j < 2 * i - 1; j++) cout << needle;
        cout << "\n";
    }
    for (int t = 0; t < 2; t++) {
        for (int j = 0; j < height - 1; j++) cout << ' ';
        cout << trunk << "\n";
    }
}

void drawDiamond(int size, char symbol) {
    for (int i = 1; i <= size; i++) {
        for (int j = 0; j < size - i; j++) cout << ' ';
        for (int j = 0; j < 2 * i - 1; j++) cout << symbol;
        cout << "\n";
    }
    for (int i = size - 1; i >= 1; i--) {
        for (int j = 0; j < size - i; j++) cout << ' ';
        for (int j = 0; j < 2 * i - 1; j++) cout << symbol;
        cout << "\n";
    }
}

void task2() {
    cout << "\n--- Ёлочка и ромб ---\n";
    int choice = readInt("1. Ёлочка\n2. Ромб\n0. Назад\nВыбор: ", 0, 2);
    if (choice == 0) return;

    if (choice == 1) {
        int h = readInt("Высота ёлки (1-20): ", 1, 20);
        char needle = readChar("Символ иголок: ");
        char trunk = readChar("Символ ствола: ");
        drawFirTree(h, needle, trunk);
    } else if (choice == 2) {
        int size = readInt("Размер ромба (1-20): ", 1, 20);
        char sym = readChar("Символ: ");
        drawDiamond(size, sym);
    }
}

// ============================================================
// ЗАДАЧА 3. Массив: чётные и нечётные
// ============================================================

void fillRandom(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = 1 + rand() % 100;
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
}

void splitEvenOdd(const int src[], int n, int even[], int& evenCount, int odd[], int& oddCount) {
    evenCount = 0;
    oddCount = 0;
    for (int i = 0; i < n; i++) {
        if (src[i] % 2 == 0) even[evenCount++] = src[i];
        else odd[oddCount++] = src[i];
    }
}

int maxEven(const int arr[], int n) {
    int maxVal = -1;
    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 0 && arr[i] > maxVal) maxVal = arr[i];
    return maxVal;
}

int minOdd(const int arr[], int n) {
    int minVal = -1;
    for (int i = 0; i < n; i++)
        if (arr[i] % 2 != 0 && (minVal == -1 || arr[i] < minVal)) minVal = arr[i];
    return minVal;
}

void task3() {
    int n = readInt("Размер массива (1-50): ", 1, 50);
    int arr[50], even[50], odd[50];
    fillRandom(arr, n);

    cout << "Исходный массив: ";
    printArray(arr, n);

    int evenCount, oddCount;
    splitEvenOdd(arr, n, even, evenCount, odd, oddCount);

    cout << "Чётные: ";
    printArray(even, evenCount);
    cout << "Нечётные: ";
    printArray(odd, oddCount);

    cout << "Максимальное чётное: " << maxEven(arr, n) << "\n";
    cout << "Минимальное нечётное: " << minOdd(arr, n) << "\n";
}

// ============================================================
// ЗАДАЧА 4. Сдвиг массива
// ============================================================

void swapValues(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}

void rotateLeft(int arr[], int size, int k) {
    k = k % size;
    if (k < 0) k += size;
    for (int step = 0; step < k; step++) {
        int first = arr[0];
        for (int i = 0; i < size - 1; i++) arr[i] = arr[i + 1];
        arr[size - 1] = first;
    }
}

void rotateRight(int arr[], int size, int k) {
    k = k % size;
    if (k < 0) k += size;
    for (int step = 0; step < k; step++) {
        int last = arr[size - 1];
        for (int i = size - 1; i > 0; i--) arr[i] = arr[i - 1];
        arr[0] = last;
    }
}

void task4() {
    int size = readInt("Размер массива (1-50): ", 1, 50);
    int arr[50];
    cout << "Введите элементы массива:\n";
    for (int i = 0; i < size; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> arr[i];
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Исходный массив: ";
    printArray(arr, size);

    int kLeft = readInt("Сдвиг влево на k: ", 0, 100);
    rotateLeft(arr, size, kLeft);
    cout << "После сдвига влево на " << kLeft << ": ";
    printArray(arr, size);

    int kRight = readInt("Сдвиг вправо на k: ", 0, 100);
    rotateRight(arr, size, kRight);
    cout << "После сдвига вправо на " << kRight << ": ";
    printArray(arr, size);
}

// ============================================================
// ЗАДАЧА 5. Строка: подсчёт и замена (std::string)
// ============================================================

int countChar(const string& s, char c) {
    int count = 0;
    for (char ch : s) if (ch == c) count++;
    return count;
}

int countWords(const string& s) {
    int count = 0;
    bool inWord = false;
    for (char ch : s) {
        if (ch != ' ' && ch != '\t') {
            if (!inWord) { count++; inWord = true; }
        } else inWord = false;
    }
    return count;
}

string removeChar(const string& s, char c) {
    string result;
    for (char ch : s) if (ch != c) result += ch;
    return result;
}

string replaceChar(const string& s, char from, char to) {
    string result = s;
    for (char& ch : result) if (ch == from) ch = to;
    return result;
}

string capitalizeWords(const string& s) {
    string result = s;
    bool newWord = true;
    for (char& ch : result) {
        if (ch == ' ' || ch == '\t') {
            newWord = true;
        } else {
            if (newWord && isalpha(static_cast<unsigned char>(ch)))
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            newWord = false;
        }
    }
    return result;
}

string longestWord(const string& s) {
    string longest, current;
    for (char ch : s) {
        if (ch != ' ' && ch != '\t') {
            current += ch;
        } else {
            if (current.size() > longest.size()) longest = current;
            current.clear();
        }
    }
    if (current.size() > longest.size()) longest = current;
    return longest;
}

void task5() {
    string s = readString("Введите строку: ");
    char c = readChar("Введите символ для подсчёта: ");

    cout << "Количество '" << c << "': " << countChar(s, c) << "\n";
    cout << "Количество слов: " << countWords(s) << "\n";

    char from = readChar("Заменить символ: ");
    char to = readChar("На символ: ");
    cout << "После замены: " << replaceChar(s, from, to) << "\n";

    char rem = readChar("Удалить символ: ");
    cout << "После удаления: " << removeChar(s, rem) << "\n";

    cout << "С заглавных букв: " << capitalizeWords(s) << "\n";
    cout << "Самое длинное слово: \"" << longestWord(s) << "\"\n";
}

// ============================================================
// ЗАДАЧА 6. Строки C-style: указатели и арифметика
// ============================================================

int myStrlen(const char* str) {
    int len = 0;
    while (*str++) len++;
    return len;
}

bool myStreq(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) return false;
        a++;
        b++;
    }
    return *a == *b;
}

void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++));
}

void myStrcat(char* dest, const char* src) {
    while (*dest) dest++;
    while ((*dest++ = *src++));
}

int countVowelsCStr(const char* str) {
    int count = 0;
    while (*str) {
        char c = static_cast<char>(tolower(static_cast<unsigned char>(*str)));
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') count++;
        str++;
    }
    return count;
}

void toUpperCStr(char* str) {
    while (*str) {
        *str = static_cast<char>(toupper(static_cast<unsigned char>(*str)));
        str++;
    }
}

void task6() {
    char s1[256], s2[256], dest[512];
    cout << "Введите первую строку: ";
    cin.getline(s1, 256);
    cout << "Введите вторую строку: ";
    cin.getline(s2, 256);

    cout << "Длина \"" << s1 << "\": " << myStrlen(s1) << "\n";
    cout << "Равны ли \"" << s1 << "\" и \"" << s2 << "\": "
         << (myStreq(s1, s2) ? "да" : "нет") << "\n";

    myStrcpy(dest, s1);
    cout << "Копия: " << dest << "\n";

    myStrcat(dest, s2);
    cout << "Конкатенация: " << dest << "\n";

    cout << "Гласных в \"" << s1 << "\": " << countVowelsCStr(s1) << "\n";

    char upper[256];
    myStrcpy(upper, s1);
    toUpperCStr(upper);
    cout << "В верхнем регистре: " << upper << "\n";
}

// ============================================================
// ЗАДАЧА 7. Матрица: поиск и замена
// ============================================================

void fillMatrixRandom(int m[10][10], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m[i][j] = 1 + rand() % 20;
}

void printMatrix(int m[10][10], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << m[i][j];
        cout << "\n";
    }
}

void findValue(int m[10][10], int rows, int cols, int value, int& count, int& row, int& col) {
    count = 0;
    row = -1;
    col = -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (m[i][j] == value) {
                count++;
                if (row == -1) { row = i; col = j; }
            }
}

void replaceValue(int m[10][10], int rows, int cols, int from, int to) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (m[i][j] == from) m[i][j] = to;
}

void task7() {
    int rows = readInt("Строк (1-10): ", 1, 10);
    int cols = readInt("Столбцов (1-10): ", 1, 10);
    int m[10][10];
    fillMatrixRandom(m, rows, cols);

    cout << "\nИсходная матрица:\n";
    printMatrix(m, rows, cols);

    int value = readInt("Искать значение: ", 1, 20);
    int count, row, col;
    findValue(m, rows, cols, value, count, row, col);
    cout << "Вхождений " << value << ": " << count;
    if (row != -1) cout << ", первое в (" << row << ", " << col << ")";
    cout << "\n";

    int from = readInt("Заменить: ", 1, 20);
    int to = readInt("На: ", 1, 20);
    replaceValue(m, rows, cols, from, to);

    cout << "После замены:\n";
    printMatrix(m, rows, cols);
}

// ============================================================
// ЗАДАЧА 8. Матрица: диагонали
// ============================================================

int sumMainDiagonal(int m[10][10], int rows, int cols) {
    int sum = 0;
    int n = min(rows, cols);
    for (int i = 0; i < n; i++) sum += m[i][i];
    return sum;
}

int sumSecondaryDiagonal(int m[10][10], int rows, int cols) {
    int sum = 0;
    int n = min(rows, cols);
    for (int i = 0; i < n; i++) sum += m[i][cols - 1 - i];
    return sum;
}

int sumAboveMain(int m[10][10], int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (j > i) sum += m[i][j];
    return sum;
}

int sumBelowMain(int m[10][10], int rows, int cols) {
    int sum = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (j < i) sum += m[i][j];
    return sum;
}

void printDiagonals(int m[10][10], int rows, int cols) {
    int n = min(rows, cols);
    cout << "Главная диагональ: ";
    for (int i = 0; i < n; i++) cout << m[i][i] << " ";
    cout << "\nПобочная диагональ: ";
    for (int i = 0; i < n; i++) cout << m[i][cols - 1 - i] << " ";
    cout << "\n";
}

void task8() {
    int rows = readInt("Строк (1-10): ", 1, 10);
    int cols = readInt("Столбцов (1-10): ", 1, 10);
    int m[10][10];
    fillMatrixRandom(m, rows, cols);

    cout << "\nМатрица:\n";
    printMatrix(m, rows, cols);

    cout << "Сумма главной диагонали: " << sumMainDiagonal(m, rows, cols) << "\n";
    cout << "Сумма побочной диагонали: " << sumSecondaryDiagonal(m, rows, cols) << "\n";
    cout << "Сумма выше главной: " << sumAboveMain(m, rows, cols) << "\n";
    cout << "Сумма ниже главной: " << sumBelowMain(m, rows, cols) << "\n";
    printDiagonals(m, rows, cols);
}

// ============================================================
// ГЛАВНОЕ МЕНЮ
// ============================================================

void printMainMenu() {
    cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n";
    cout << "1. Подсчёт цифр и разрядов числа (счастливые билеты)\n";
    cout << "2. Ёлочка из символов\n";
    cout << "3. Массив: чётные и нечётные\n";
    cout << "4. Сдвиг массива\n";
    cout << "5. Строка: подсчёт и замена\n";
    cout << "6. Строки C-style: указатели и арифметика\n";
    cout << "7. Матрица: поиск и замена\n";
    cout << "8. Матрица: диагонали\n";
    cout << "0. Выход\n";
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(static_cast<unsigned>(time(nullptr)));

    while (true) {
        printMainMenu();
        int choice = readInt("Выберите задачу: ", 0, 8);
        if (choice == 0) {
            cout << "Выход из программы.\n";
            break;
        }

        bool runAgain = true;
        while (runAgain) {
            switch (choice) {
                case 1: task1(); break;
                case 2: task2(); break;
                case 3: task3(); break;
                case 4: task4(); break;
                case 5: task5(); break;
                case 6: task6(); break;
                case 7: task7(); break;
                case 8: task8(); break;
            }

            cout << "\nЗадача завершена.\n";
            cout << "1. Выполнить задачу еще раз\n";
            cout << "2. Вернуться в главное меню\n";
            int action = readInt("Выберите действие: ", 1, 2);
            runAgain = (action == 1);
        }
    }
    return 0;
}