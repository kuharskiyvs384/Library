#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <limits>
#define NOMINMAX
#include <windows.h>

// ============================================================
//  СТРУКТУРА ДАННЫХ (Требование задачи №1)
// ============================================================
struct Book {
    std::string title;      // Название книги
    std::string author;     // Автор
    std::string genre;      // Жанр
    int count;              // Количество экземпляров
};

// ============================================================
//  ГЛОБАЛЬНЫЕ ДАННЫЕ
// ============================================================
std::vector<Book> library;
const std::string DATA_FILE = "library_data.csv";

// ============================================================
//  ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
// ============================================================
void clearBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int inputInt(const std::string& prompt, int minVal = 0) {
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= minVal) {
            clearBuffer();
            return v;
        }
        std::cout << "  [!] Ошибка ввода. Введите целое число >= " << minVal << "\n";
        clearBuffer();
    }
}

std::string inputString(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "  [!] Поле не может быть пустым.\n";
    }
}

void pause() {
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.get();
}

// ============================================================
//  СПРАВКА И МЕНЮ
// ============================================================
void printHelp() {
    std::cout << "\n=============================================================\n";
    std::cout << "      СИСТЕМА УЧЁТА БИБЛИОТЕЧНОГО КАТАЛОГА\n";
    std::cout << "=============================================================\n\n";
    std::cout << " СПРАВКА ПО ПРОГРАММЕ\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << " Программа ведёт каталог книг в библиотеке.\n";
    std::cout << " Для каждой книги хранятся: название, автор, жанр,\n";
    std::cout << " количество экземпляров.\n\n";
    std::cout << " Формула расчёта общего количества:\n";
    std::cout << "     Total = SUM(count_i)  для i = 1..N\n\n";
    std::cout << " Пример:\n";
    std::cout << "     3 книги по 5, 3, 4 экз. => всего 12 экземпляров.\n";
    std::cout << "-------------------------------------------------------------\n";
}

void printMenu() {
    std::cout << "\nМЕНЮ:\n";
    std::cout << " 1. Добавить одну книгу\n";
    std::cout << " 2. Пакетный ввод нескольких книг\n";
    std::cout << " 3. Показать каталог\n";
    std::cout << " 4. Удалить книгу\n";
    std::cout << " 5. Рассчитать статистику\n";
    std::cout << " 6. Сохранить отчёт в файл\n";
    std::cout << " 7. Справка\n";
    std::cout << " 0. Выход\n";
}

// ============================================================
//  ОПЕРАЦИИ С КАТАЛОГОМ
// ============================================================
void addBook() {
    std::cout << "\n--- ДОБАВЛЕНИЕ КНИГИ ---\n";
    Book b;
    b.title = inputString("Введите название: ");
    b.author = inputString("Введите автора:   ");
    b.genre = inputString("Введите жанр:     ");
    b.count = inputInt("Количество экземпляров: ", 1);
    library.push_back(b);
    std::cout << "  [OK] Книга '" << b.title << "' успешно добавлена.\n";
}

// --- ПАКЕТНЫЙ ВВОД С ЦИКЛОМ FOR (Требование задачи №2) ---
void batchAddBooks() {
    std::cout << "\n--- ПАКЕТНЫЙ ВВОД КНИГ ---\n";
    int n = inputInt("Сколько книг добавить? ", 1);

    // ЦИКЛ ВВОДА ДАННЫХ (требование задачи №2)
    for (int i = 0; i < n; ++i) {
        std::cout << "\n>>> Книга №" << (i + 1) << " из " << n << " <<<\n";
        Book b;
        b.title = inputString("Название: ");
        b.author = inputString("Автор:    ");
        b.genre = inputString("Жанр:     ");
        b.count = inputInt("Количество экземпляров: ", 1);
        library.push_back(b);
    }
    std::cout << "\n  [OK] Успешно добавлено книг: " << n << "\n";
}

void showCatalog() {
    std::cout << "\n=============================================================\n";
    std::cout << "                       КАТАЛОГ КНИГ\n";
    std::cout << "=============================================================\n";
    if (library.empty()) {
        std::cout << "  Каталог пуст.\n";
        return;
    }
    std::cout << std::left
        << std::setw(4) << "№"
        << std::setw(28) << "Название"
        << std::setw(20) << "Автор"
        << std::setw(15) << "Жанр"
        << std::setw(6) << "Экз."
        << "\n";
    std::cout << std::string(73, '-') << "\n";
    for (size_t i = 0; i < library.size(); ++i) {
        std::cout << std::left
            << std::setw(4) << (i + 1)
            << std::setw(28) << library[i].title
            << std::setw(20) << library[i].author
            << std::setw(15) << library[i].genre
            << std::setw(6) << library[i].count
            << "\n";
    }
}

void deleteBook() {
    if (library.empty()) {
        std::cout << "\n  Каталог пуст — удалять нечего.\n";
        return;
    }
    showCatalog();
    int idx = inputInt("\nВведите номер книги для удаления (0 — отмена): ", 0);
    if (idx == 0) return;
    if (idx < 1 || idx >(int)library.size()) {
        std::cout << "  [!] Неверный номер.\n";
        return;
    }
    std::cout << "  [OK] Удалена книга: " << library[idx - 1].title << "\n";
    library.erase(library.begin() + (idx - 1));
}

// --- РАСЧЁТ ОБЩЕГО КОЛИЧЕСТВА (Требования задачи №3 и №4) ---
void calculateStats() {
    std::cout << "\n=============================================================\n";
    std::cout << "                  РЕЗУЛЬТАТЫ РАСЧЁТА\n";
    std::cout << "=============================================================\n";
    if (library.empty()) {
        std::cout << "  Каталог пуст.\n";
        return;
    }

    // ЦИКЛ РАСЧЁТА ОБЩЕЙ СУММЫ (требование задачи №3)
    int total = 0;
    int maxIdx = 0;
    for (size_t i = 0; i < library.size(); ++i) {
        total += library[i].count;
        if (library[i].count > library[maxIdx].count) maxIdx = (int)i;
    }
    double avg = (double)total / library.size();

    // Сортированная копия (по убыванию количества экземпляров)
    std::vector<Book> sorted = library;
    std::sort(sorted.begin(), sorted.end(),
        [](const Book& a, const Book& b) { return a.count > b.count; });

    std::cout << std::left
        << std::setw(28) << "Название"
        << std::setw(20) << "Автор"
        << std::setw(6) << "Экз."
        << "\n";
    std::cout << std::string(54, '-') << "\n";
    for (const auto& b : sorted) {
        std::cout << std::left
            << std::setw(28) << b.title
            << std::setw(20) << b.author
            << std::setw(6) << b.count
            << "\n";
    }
    std::cout << std::string(54, '-') << "\n";

    // ВЫВОД ИТОГОВОЙ ИНФОРМАЦИИ (требование задачи №4)
    std::cout << " [+] Наименований книг:        " << library.size() << "\n";
    std::cout << " [+] ОБЩЕЕ КОЛИЧЕСТВО ЭКЗ.:    " << total << "\n";
    std::cout << " [+] Среднее экз. на книгу:    "
        << std::fixed << std::setprecision(2) << avg << "\n";
    std::cout << " [*] Самая многочисленная:     " << library[maxIdx].title
        << " (" << library[maxIdx].count << " экз.)\n";
}

void saveReport() {
    if (library.empty()) {
        std::cout << "\n  Каталог пуст — отчёт не создан.\n";
        return;
    }
    std::ofstream out("library_report.txt");
    if (!out) {
        std::cout << "  [!] Не удалось создать файл отчёта.\n";
        return;
    }
    int total = 0;
    out << "ОТЧЁТ ПО БИБЛИОТЕЧНОМУ КАТАЛОГУ\n";
    out << "================================\n\n";
    for (size_t i = 0; i < library.size(); ++i) {
        out << i + 1 << ". " << library[i].title
            << " | " << library[i].author
            << " | " << library[i].genre
            << " | " << library[i].count << " экз.\n";
        total += library[i].count;
    }
    out << "\nВсего наименований: " << library.size() << "\n";
    out << "Общее количество экземпляров: " << total << "\n";
    out.close();
    std::cout << "  [OK] Отчёт сохранён в файл 'library_report.txt'\n";
}

// ============================================================
//  СОХРАНЕНИЕ/ЗАГРУЗКА (персистентность между запусками)
// ============================================================
void saveData() {
    std::ofstream out(DATA_FILE);
    for (const auto& b : library)
        out << b.title << ";" << b.author << ";" << b.genre << ";" << b.count << "\n";
}

void loadData() {
    std::ifstream in(DATA_FILE);
    if (!in) return;
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        Book b;
        std::string cnt;
        std::getline(ss, b.title, ';');
        std::getline(ss, b.author, ';');
        std::getline(ss, b.genre, ';');
        std::getline(ss, cnt, ';');
        if (!cnt.empty()) {
            b.count = std::stoi(cnt);
            library.push_back(b);
        }
    }
    if (!library.empty())
        std::cout << "  [i] Загружено записей из файла: " << library.size() << "\n";
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    // Настройка консоли Windows для корректного отображения кириллицы
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    loadData();
    printHelp();

    // Главный цикл программы
    while (true) {
        printMenu();
        int choice = inputInt("Выберите пункт меню: ", 0);
        switch (choice) {
        case 1: addBook();        break;
        case 2: batchAddBooks();  break;
        case 3: showCatalog();    break;
        case 4: deleteBook();     break;
        case 5: calculateStats(); break;
        case 6: saveReport();     break;
        case 7: printHelp();      break;
        case 0:
            saveData();
            std::cout << "\n  Данные сохранены. До свидания!\n";
            return 0;
        default:
            std::cout << "  [!] Неверный пункт меню.\n";
        }
        pause();
    }
}