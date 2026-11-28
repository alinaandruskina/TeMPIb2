/** @file modAlphaCipher.cpp
 *  @brief Файл реализации модуля шифрования методом Гронсфельда.
 *  @details Содержит реализацию методов класса modAlphaCipher, включая 
 *           валидацию входных данных, преобразование типов и алгоритмы 
 *           зашифрования и расшифрования.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 */
#include "modAlphaCipher.h"
#include <cwctype>
#include <algorithm>

/** @brief Валидация и нормализация ключа шифрования.
 *  @details Проверяет ключ на пустоту, наличие недопустимых символов 
 *           и вырожденность (все символы одинаковы). Приводит все символы 
 *           к верхнему регистру.
 *  @param s Исходная строка ключа.
 *  @return Нормализованная строка ключа (только заглавные буквы).
 *  @throw cipher_error Если ключ пустой, содержит недопустимые символы или является вырожденным.
 */
inline std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty key");

    std::wstring tmp;
    for (wchar_t c : s) {
        wchar_t u = std::towupper(c);
        if (alphaNum.find(u) == alphaNum.end())
            throw cipher_error("Invalid key characters");
        tmp.push_back(u);
    }

    if (tmp.size() > 1) {
        bool allSame = true;
        for (size_t i = 1; i < tmp.size(); ++i) {
            if (tmp[i] != tmp[0]) { allSame = false; break; }
        }
        if (allSame)
            throw cipher_error("WeakKey");
    }
    return tmp;
}

/** @brief Валидация и очистка открытого текста.
 *  @details Удаляет все символы, не входящие в алфавит, и приводит оставшиеся 
 *           к верхнему регистру.
 *  @param s Исходный открытый текст.
 *  @return Очищенная строка открытого текста.
 *  @throw cipher_error Если исходная строка пуста или после очистки не осталось ни одного символа.
 */
inline std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty open text");

    std::wstring tmp;
    for (wchar_t c : s) {
        wchar_t u = std::towupper(c);
        if (alphaNum.find(u) != alphaNum.end())
            tmp.push_back(u);
    }
    if (tmp.empty())
        throw cipher_error("No valid characters in text");
    return tmp;
}

/** @brief Валидация шифротекста.
 *  @details Проверяет, что шифротекст не пуст и содержит только допустимые 
 *           символы алфавита в верхнем регистре. Преобразования не выполняются.
 *  @param s Исходный шифротекст.
 *  @return Проверенный шифротекст.
 *  @throw cipher_error Если шифротекст пуст или содержит недопустимые символы.
 */
inline std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    for (wchar_t c : s) {
        if (alphaNum.find(c) == alphaNum.end())
            throw cipher_error("Invalid cipher text characters");
    }
    return s;
}

/** @brief Конструктор класса modAlphaCipher.
 *  @details Инициализирует ассоциативный массив соответствия символов и их номеров, 
 *           валидирует переданный ключ и преобразует его в числовой вектор.
 *  @param skey Строка ключа шифрования.
 *  @throw cipher_error Если ключ не прошел валидацию.
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (size_t i = 0; i < numAlpha.size(); ++i)
        alphaNum[numAlpha[i]] = static_cast<int>(i);
    key = convert(getValidKey(skey));
}

/** @brief Зашифрование открытого текста методом Гронсфельда.
 *  @details Выполняет гаммирование открытого текста числовым ключом по модулю 
 *           размера алфавита.
 *  @param open_text Открытый текст. Допускаются любые символы, недопустимые будут удалены.
 *  @return Зашифрованная строка.
 *  @throw cipher_error Если после очистки открытый текст оказался пустым.
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (size_t i = 0; i < work.size(); ++i)
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    return convert(work);
}

/** @brief Расшифрование шифротекста методом Гронсфельда.
 *  @details Выполняет обратное гаммирование шифротекста числовым ключом по модулю 
 *           размера алфавита.
 *  @param cipher_text Зашифрованный текст. Должен содержать только заглавные буквы алфавита.
 *  @return Расшифрованная строка.
 *  @throw cipher_error Если шифротекст пуст или содержит недопустимые символы.
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (size_t i = 0; i < work.size(); ++i)
        work[i] = (work[i] + alphaNum.size()
                   - key[i % key.size()]) % alphaNum.size();
    return convert(work);
}

/** @brief Преобразование строки в числовой вектор.
 *  @details Заменяет каждый символ строки на его порядковый номер в алфавите.
 *  @param s Входная строка.
 *  @return Вектор целых чисел, представляющих индексы символов.
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (wchar_t c : s) result.push_back(alphaNum[c]);
    return result;
}

/** @brief Преобразование числового вектора в строку.
 *  @details Заменяет каждый номер в векторе на соответствующий символ алфавита.
 *  @param v Входной вектор индексов.
 *  @return Строка, собранная из символов по их индексам.
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (int i : v) result.push_back(numAlpha[i]);
    return result;
}
