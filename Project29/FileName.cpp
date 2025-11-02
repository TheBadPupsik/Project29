#include <iostream>
using namespace std;
/*
* Написать следующие функции для работы с динамическим массивом:
* ** Базовый уровень:
*      1. Инициализация случ числами
*      2. Вывод на экран
*      3. Добавление новго элемента в конец массива, значение передается как параметр
*  Продвинутый уровень:
*    Все функцуии базового уровня + новые:
*     4. Добавление элемента в начало массива
*     5. Добавление элемента по индексу(индекс и новое значение передаем как параметр)
*     6. Добавление массива в массив
*     8. Удаление последнего элемента
*     9. удаление первого элемента
*     10 удаление подмассива(например 1 2 3 4 5 6 7, удаляем 3 4 5) результат 1 2 6 7
*/

void Init(int size, int* arr) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void Print(int size, int* arr) {
    cout << "Array:" << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i] << "\t";
    }
    cout << endl;
}

int* AddNumbToEnd(int& size, int*& arr, int number) {
    int* newArr = new int[size + 1];
    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
    }
    newArr[size] = number;
    delete[] arr;
    size++;
    return newArr;
}

int* AddNumbToStart(int& size, int*& arr, int number) {
    int* newArr = new int[size + 1];
    newArr[0] = number;
    for (int i = 0; i < size; i++) {
        newArr[i + 1] = arr[i];
    }
    delete[] arr;
    size++;
    return newArr;
}

int* AddNumbByIndex(int& size, int*& arr, int index, int number) {
    if (index < 0 || index > size) {
        throw "Index out of bounds";
    }
    int* newArr = new int[size + 1];
    for (int i = 0; i < index; i++) {
        newArr[i] = arr[i];
    }
    newArr[index] = number;
    for (int i = index; i < size; i++) {
        newArr[i + 1] = arr[i];
    }
    delete[] arr;
    size++;
    return newArr;
}

int* AddArrayToArray(int& size, int*& arr, int addSize, int* addArr) {
    int* newArr = new int[size + addSize];
    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
    }
    for (int i = 0; i < addSize; i++) {
        newArr[size + i] = addArr[i];
    }
    delete[] arr;
    size += addSize;
    return newArr;
}

int* RemoveLastElement(int& size, int*& arr) {
    if (size == 0) {
        throw "Array is empty";
    }
    int* newArr = new int[size - 1];
    for (int i = 0; i < size - 1; i++) {
        newArr[i] = arr[i];
    }
    delete[] arr;
    size--;
    return newArr;
}

int* RemoveFirstElement(int& size, int*& arr) {
    if (size == 0) {
        throw "Array is empty";
    }
    int* newArr = new int[size - 1];
    for (int i = 1; i < size; i++) {
        newArr[i - 1] = arr[i];
    }
    delete[] arr;
    size--;
    return newArr;
}

void menu(int& size, int*& arr) {
    int choice;

    do {
        cout << "Menu Array" << endl;
        cout << "1. Print array" << endl;
        cout << "2. Add number to end array" << endl;
        cout << "3. Add number to start array" << endl;
        cout << "4. Add number by index" << endl;
        cout << "5. Add array to array" << endl;
        cout << "6. Remove last element" << endl;
        cout << "7. Remove first element" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        try {
            switch (choice) {
            case 1:
                Print(size, arr);
                break;
            case 2: {
                int numberEnd;
                cout << "Enter number to add to end: ";
                cin >> numberEnd;
                arr = AddNumbToEnd(size, arr, numberEnd);
                cout << "Element added successfully!" << endl;
                break;
            }
            case 3: {
                int numberStart;
                cout << "Enter number to add to start: ";
                cin >> numberStart;
                arr = AddNumbToStart(size, arr, numberStart);
                cout << "Element added successfully!" << endl;
                break;
            }
            case 4: {
                int index, numberIndex;
                cout << "Enter index and number to add: ";
                cin >> index >> numberIndex;
                arr = AddNumbByIndex(size, arr, index, numberIndex);
                cout << "Element added successfully!" << endl;
                break;
            }
            case 5: {
                int addSize;
                cout << "Enter size of array to add: ";
                cin >> addSize;
                int* addArr = new int[addSize];
                Init(addSize, addArr);
                cout << "Generated array to add: ";
                Print(addSize, addArr);
                arr = AddArrayToArray(size, arr, addSize, addArr);
                delete[] addArr;
                cout << "Array added successfully!" << endl;
                break;
            }
            case 6:
                arr = RemoveLastElement(size, arr);
                cout << "Last element removed successfully!" << endl;
                break;
            case 7:
                arr = RemoveFirstElement(size, arr);
                cout << "First element removed successfully!" << endl;
                break;
            case 8:
                cout << "Exiting..." << endl;
                return;
            default:
                cout << "Invalid choice! Please try again." << endl;
            }
        }
        catch (const char* str) {
            cout << "Error: " << str << endl;
        }
    } while (true);
}

int main() {
    srand(time(0));
    int size;
    cout << "Enter size -> ";
    int* arr = nullptr;

    try {
        cin >> size;
        if (size <= 0) {
            throw "Size must be greater than 0";
        }
        arr = new int[size];
        Init(size, arr);
        Print(size, arr);
        menu(size, arr);
    }
    catch (const char* str) {
        cout << "Error: " << str << endl;
    }

    delete[] arr;
}