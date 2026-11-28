/** @file modBetaCipher.cpp
 *  @brief Файл реализации модуля шифрования табличной маршрутной перестановкой.
 *  @details Содержит реализацию методов класса modBetaCipher: конструктора,
 *           методов зашифрования и расшифрования с использованием двумерной таблицы.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 */
#include "modBetaCipher.h"
#include <vector>

/** @brief Конструктор класса modBetaCipher.
 *  @details Инициализирует количество столбцов таблицы. Проверяет валидность ключа.
 *  @param key Количество столбцов таблицы.
 *  @throw cipher_error Если ключ меньше 2.
 */
modBetaCipher::modBetaCipher(unsigned key) {
    if (key < 2)
        throw cipher_error("Key must be >= 2");
    cols = key;
}

/** @brief Зашифрование текста методом маршрутной перестановки.
 *  @details Текст записывается в таблицу построчно слева направо.
 *           Считывание выполняется по столбцам справа налево, сверху вниз.
 *           Неполная последняя строка заполняется символом-заполнителем '_',
 *           который не включается в результат.
 *  @param text Открытый текст.
 *  @return Шифротекст.
 *  @throw cipher_error Если текст пуст.
 */
std::wstring modBetaCipher::encrypt(const std::wstring& text) {
    if (text.empty())
        throw cipher_error("Empty text");

    unsigned n = text.size();
    unsigned rows = (n + cols - 1) / cols;

    std::vector<std::vector<wchar_t>> table(
        rows, std::vector<wchar_t>(cols, L'_'));

    unsigned k = 0;
    for (unsigned r = 0; r < rows; ++r)
        for (unsigned c = 0; c < cols; ++c)
            if (k < n)
                table[r][c] = text[k++];

    std::wstring result;
    for (int c = static_cast<int>(cols) - 1; c >= 0; --c)
        for (unsigned r = 0; r < rows; ++r)
            if (table[r][c] != L'_')
                result.push_back(table[r][c]);

    return result;
}

/** @brief Расшифрование текста методом маршрутной перестановки.
 *  @details Выполняет обратное преобразование: шифротекст записывается 
 *           в таблицу по столбцам справа налево, сверху вниз, 
 *           а считывается построчно слева направо.
 *  @param text Шифротекст.
 *  @return Открытый текст.
 *  @throw cipher_error Если текст пуст.
 */
std::wstring modBetaCipher::decrypt(const std::wstring& text) {
    if (text.empty())
        throw cipher_error("Empty text");

    unsigned n = text.size();
    unsigned rows = (n + cols - 1) / cols;

    std::vector<std::vector<wchar_t>> table(
        rows, std::vector<wchar_t>(cols, L'_'));

    unsigned k = 0;
    for (int c = static_cast<int>(cols) - 1; c >= 0; --c) {
        for (unsigned r = 0; r < rows; ++r) {
            if (r * cols + c < n) {
                table[r][c] = text[k++];
            }
        }
    }

    std::wstring result;
    for (unsigned r = 0; r < rows; ++r)
        for (unsigned c = 0; c < cols; ++c)
            if (table[r][c] != L'_')
                result.push_back(table[r][c]);

    return result;
}
