/**
 * @file main.cpp
 * @brief Программа для сортировки данных о пациентах больницы
 * @author Генератор документации
 * @version 1.0
 * @date 2026
 * 
 * Программа загружает данные о пациентах из CSV-файлов, выполняет сортировку
 * различными алгоритмами и сохраняет результаты в файлы.
 * Критерий сортировки: Отделение -> Номер палаты -> ФИО
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace chrono;

/**
 * @class Patient
 * @brief Класс, представляющий пациента больницы
 * 
 * Хранит информацию о пациенте: ФИО, отделение, диагноз, номер палаты.
 * Реализует операторы сравнения для сортировки по заданным критериям.
 */
class Patient {
private:
    string fullName;      ///< Полное имя пациента
    string department;    ///< Название отделения
    string diagnosis;     ///< Диагноз
    int roomNumber;       ///< Номер палаты

public:
    /**
     * @brief Конструктор по умолчанию
     * @details Создает пустого пациента со значениями по умолчанию
     */
    Patient() : fullName(""), department(""), diagnosis(""), roomNumber(0) {}
    
    /**
     * @brief Конструктор с параметрами
     * @param name ФИО пациента
     * @param dept Отделение
     * @param diag Диагноз
     * @param room Номер палаты
     */
    Patient(const string& name, const string& dept, const string& diag, int room)
        : fullName(name), department(dept), diagnosis(diag), roomNumber(room) {}

    /**
     * @brief Получить ФИО пациента
     * @return Строка с ФИО
     */
    string getFullName() const { return fullName; }
    
    /**
     * @brief Получить отделение пациента
     * @return Строка с названием отделения
     */
    string getDepartment() const { return department; }
    
    /**
     * @brief Получить диагноз пациента
     * @return Строка с диагнозом
     */
    string getDiagnosis() const { return diagnosis; }
    
    /**
     * @brief Получить номер палаты
     * @return Номер палаты
     */
    int getRoomNumber() const { return roomNumber; }

    /**
     * @brief Оператор "больше" для сравнения пациентов
     * @param other Объект для сравнения
     * @return true, если текущий пациент больше другого
     * 
     * Сравнение выполняется в порядке: отделение -> палата -> ФИО
     */
    bool operator>(const Patient& other) const {
        if (department != other.department)
            return department > other.department;
        if (roomNumber != other.roomNumber)
            return roomNumber > other.roomNumber;
        return fullName > other.fullName;
    }

    /**
     * @brief Оператор "меньше" для сравнения пациентов
     * @param other Объект для сравнения
     * @return true, если текущий пациент меньше другого
     */
    bool operator<(const Patient& other) const {
        if (department != other.department)
            return department < other.department;
        if (roomNumber != other.roomNumber)
            return roomNumber < other.roomNumber;
        return fullName < other.fullName;
    }

    /**
     * @brief Оператор "больше или равно"
     * @param other Объект для сравнения
     * @return true, если текущий пациент больше или равен другому
     */
    bool operator>=(const Patient& other) const {
        return !(*this < other);
    }

    /**
     * @brief Оператор "меньше или равно"
     * @param other Объект для сравнения
     * @return true, если текущий пациент меньше или равен другому
     */
    bool operator<=(const Patient& other) const {
        return !(*this > other);
    }

    /**
     * @brief Оператор вывода в поток
     * @param os Выходной поток
     * @param p Объект пациента
     * @return Ссылка на поток для цепочечных операций
     */
    friend ostream& operator<<(ostream& os, const Patient& p) {
        os << p.fullName << "," << p.department << "," 
           << p.diagnosis << "," << p.roomNumber;
        return os;
    }
};

/**
 * @brief Сортировка пузырьком (Bubble Sort)
 * @param arr Вектор пациентов для сортировки
 * @details Сложность: O(n²) в худшем случае, O(n) в лучшем
 * @warning Не рекомендуется для больших массивов (более 10000 элементов)
 */
void bubbleSort(vector<Patient>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++){
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/**
 * @brief Сортировка вставками (Insertion Sort)
 * @param arr Вектор пациентов для сортировки
 * @details Сложность: O(n²) в худшем случае, O(n) в лучшем
 * @warning Эффективна для небольших массивов (до 25000 элементов)
 */
void insertionSort(vector<Patient>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        Patient key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/**
 * @brief Вспомогательная функция для слияния двух подмассивов
 * @param arr Исходный массив
 * @param left Левая граница первого подмассива
 * @param mid Разделитель между подмассивами
 * @param right Правая граница второго подмассива
 */
void merge(vector<Patient>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<Patient> L(n1), R(n2);
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

/**
 * @brief Рекурсивная реализация сортировки слиянием
 * @param arr Вектор пациентов
 * @param left Левая граница сортируемого подмассива
 * @param right Правая граница сортируемого подмассива
 */
void mergeSortHelper(vector<Patient>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

/**
 * @brief Сортировка слиянием (Merge Sort)
 * @param arr Вектор пациентов для сортировки
 * @details Сложность: O(n log n) во всех случаях
 * @note Требует дополнительной памяти O(n)
 */
void mergeSort(vector<Patient>& arr) {
    if (!arr.empty()) {
        mergeSortHelper(arr, 0, arr.size() - 1);
    }
}

/**
 * @brief Чтение данных пациентов из CSV-файла
 * @param filename Путь к CSV-файлу
 * @return Вектор объектов Patient
 * 
 * Формат CSV: FullName,Department,Diagnosis,RoomNumber
 * Первая строка считается заголовком и пропускается
 */
vector<Patient> readFromCSV(const string& filename) {
    vector<Patient> patients;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return patients;
    }
    
    string line;
    getline(file, line); // пропуск заголовка
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string name, department, diagnosis, roomStr;
        
        getline(ss, name, ',');
        getline(ss, department, ',');
        getline(ss, diagnosis, ',');
        getline(ss, roomStr, ',');
        
        try {
            int room = atoi(roomStr.c_str());
            patients.emplace_back(name, department, diagnosis, room);
        } catch (const exception& e) {
            cerr << "Ошибка парсинга: " << line << endl;
        }
    }
    
    file.close();
    return patients;
}

/**
 * @brief Измерение времени выполнения сортировки
 * @param arr Копия массива для сортировки
 * @param sortFunc Указатель на функцию сортировки
 * @return Время выполнения в миллисекундах
 * @pre arr должен быть несортированным
 */
double measureTime(vector<Patient> arr, void (*sortFunc)(vector<Patient>&)) {
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto end = high_resolution_clock::now();
    return duration<double, milli>(end - start).count();
}

/**
 * @brief Главная функция программы
 * @return 0 при успешном выполнении
 * 
 * Выполняет бенчмаркинг алгоритмов сортировки на наборах данных
 * различного размера (от 100 до 100000 записей).
 * Результаты сохраняются в benchmark_results.csv и в отсортированные файлы.
 */
int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Сортировка пациентов больницы" << endl;
    cout << "Критерий: Отделение -> Номер палаты -> ФИО" << endl;

    /**
     * @var sizes
     * @brief Размеры тестовых массивов
     * 
     * 100, 250, 500, 1000, 2500, 5000, 10000, 25000, 50000, 100000
     */
    vector<int> sizes = {100, 250, 500, 1000, 2500, 5000, 10000, 25000, 50000, 100000};
    
    cout << "\nРазмеры массивов для тестирования: ";
    for (int s : sizes) cout << s << " ";
    cout << "\n" << endl;
    
    // Заголовок таблицы
    cout << left << setw(12) << "Размер"
         << right << setw(18) << "Пузырьком (мс)"
         << setw(18) << "Вставками (мс)"
         << setw(18) << "Слиянием (мс)"
         << setw(18) << "std::sort (мс)" << endl;
    cout << string(80, '-') << endl;
    
    // Сохраняем результаты в CSV
    ofstream resultFile("benchmark_results.csv");
    resultFile << "Размер,Пузырьком,Вставками,Слиянием,std_sort\n";
    
    // Для каждого размера
    for (int size : sizes) {
        string filename = "data/patients_" + to_string(size) + ".csv";
        
        // Читаем данные из CSV файла
        vector<Patient> original = readFromCSV(filename);
        
        if (original.empty()) {
            cerr << "Пропуск размера " << size << ": файл не найден или пуст" << endl;
            continue;
        }
        
        cout << left << setw(12) << size;
        resultFile << size << ",";
        
        // 1. Сортировка пузырьком (только до 10000)
        double bubbleTime = 0;
        if (size <= 10000) {
            vector<Patient> data = original;
            bubbleTime = measureTime(data, bubbleSort);
            cout << right << setw(18) << fixed << setprecision(3) << bubbleTime;
            resultFile << bubbleTime << ",";
        } else {
            cout << right << setw(18) << "N/A";
            resultFile << "N/A,";
        }
        
        // 2. Сортировка вставками (только до 25000)
        double insertionTime = 0;
        if (size <= 25000) {
            vector<Patient> data = original;
            insertionTime = measureTime(data, insertionSort);
            cout << setw(18) << fixed << setprecision(3) << insertionTime;
            resultFile << insertionTime << ",";
        } else {
            cout << setw(18) << "N/A";
            resultFile << "N/A,";
        }
        
        // 3. Сортировка слиянием
        vector<Patient> dataMerge = original;
        double mergeTime = measureTime(dataMerge, mergeSort);
        cout << setw(18) << fixed << setprecision(3) << mergeTime;
        resultFile << mergeTime << ",";
        
        // 4. std::sort
        vector<Patient> dataStd = original;
        auto start = high_resolution_clock::now();
        sort(dataStd.begin(), dataStd.end());
        auto end = high_resolution_clock::now();
        double stdTime = duration<double, milli>(end - start).count();
        cout << setw(18) << fixed << setprecision(3) << stdTime << endl;
        resultFile << stdTime << "\n";
        
        // Сохраняем отсортированный массив в выходной файл
        string outputFile = "data/sorted_" + to_string(size) + ".csv";
        ofstream outFile(outputFile);
        outFile << "FullName,Department,Diagnosis,RoomNumber\n";
        for (const auto& p : dataStd) {
            outFile << p << "\n";
        }
        outFile.close();
    }
    
    resultFile.close();
    
    return 0;
}