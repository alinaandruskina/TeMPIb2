/** @file main.cpp
 *  @brief Главный модуль программы с пользовательским интерфейсом 
 *         для шифра табличной маршрутной перестановки.
 *  @details Реализует диалоговый интерфейс для взаимодействия с пользователем:
 *           ввод ключа (количества столбцов), выбор операции 
 *           (зашифрование/расшифрование) и обработка текста.
 *           Выполняет первичную валидацию входных данных и обработку исключений,
 *           возбуждаемых модулем modBetaCipher.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 *  @copyright ИБСТ ПГУ
 */
#include <iostream>
#include <locale>
#include <limits>
#include <stdexcept>
#include "modBetaCipher.h"
using namespace std;

/** @brief Проверка строки на допустимые символы.
 *  @details Проверяет, что строка не пуста и все символы находятся в диапазоне 
 *           от L'А' до L'Я' (русский алфавит в верхнем регистре).
 *  @param s Проверяемая строка.
 *  @return true, если строка содержит только допустимые символы; false в противном случае.
 */
bool isValid(const wstring& s) {
    if (s.empty()) return false;
    for (wchar_t c : s)
        if (c < L'А' || c > L'Я')
            return false;
    return true;
}

/** @brief Точка входа в программу.
 *  @details Устанавливает локаль ru_RU.UTF-8 для корректной работы с кириллицей.
 *           Запрашивает у пользователя ключ (количество столбцов), создаёт экземпляр 
 *           modBetaCipher и входит в цикл обработки команд:
 *           - 0: выход из программы;
 *           - 1: зашифрование введённого текста;
 *           - 2: расшифрование введённого текста.
 *           Все исключения перехватываются блоком catch и выводятся в wcerr.
 *  @return 0 при успешном завершении, 1 при возникновении ошибки.
 */
int main() {
    locale::global(locale("ru_RU.UTF-8"));
    wcout.imbue(locale());
    wcin.imbue(locale());

    unsigned key;
    wstring text;
    unsigned op;

    try {
        wcout << L"Шифр маршрутной перестановки\n";
        wcout << L"Введите ключ (количество столбцов, >= 2): ";
        wcin >> key;

        if (wcin.fail())
            throw invalid_argument("Ключ должен быть числом");

        modBetaCipher cipher(key);
        wcout << L"Ключ принят\n";

        do {
            wcout << L"\nВыберите операцию "
                  << L"(0 - выход, 1 - шифрование, 2 - дешифрование): ";
            wcin >> op;

            if (wcin.fail()) {
                wcin.clear();
                wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
                wcout << L"Ошибка: недопустимая операция\n";
                continue;
            }

            if (op > 2) {
                wcout << L"Ошибка: недопустимая операция\n";
            } else if (op > 0) {
                wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
                wcout << L"Введите текст "
                      << L"(ЗАГЛАВНЫМИ русскими буквами без пробелов): ";
                getline(wcin, text);

                if (!isValid(text))
                    throw invalid_argument(
                        "Текст содержит недопустимые символы или пуст");

                if (op == 1)
                    wcout << L"Зашифрованный текст: " 
                          << cipher.encrypt(text) << endl;
                else
                    wcout << L"Расшифрованный текст: " 
                          << cipher.decrypt(text) << endl;
            }
        } while (op != 0);
    }
    catch (const exception& e) {
        wcerr << L"Ошибка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
