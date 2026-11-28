/** @file modAlphaCipher.h
 *  @brief Заголовочный файл модуля шифрования методом Гронсфельда.
 *  @details Реализует класс для зашифрования и расшифрования текста 
 *           русскоязычных сообщений методом Гронсфельда с обработкой исключений.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 *  @copyright ИБСТ ПГУ
 */
#pragma once
#include <string>
#include <vector>
#include <map>
#include "cipher_error.h"

/** @class modAlphaCipher
 *  @brief Шифрование и дешифрование методом Гронсфельда.
 *  @details Класс реализует алгоритм гаммирования по модулю размера алфавита.
 *           Поддерживает русский алфавит (А-Я). Автоматически приводит входные данные 
 *           к верхнему регистру и фильтрует недопустимые символы.
 *  @warning Требуется корректная настройка локали (ru_RU.UTF-8) для работы с кириллицей.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит по порядку
    std::map<wchar_t, int> alphaNum; ///< Ассоциативный массив "символ-номер"
    std::vector<int> key; ///< Ключ в числовом виде

    /** @brief Преобразование строки в числовой вектор.
     *  @param s Входная строка.
     *  @return Вектор индексов символов.
     */
    std::vector<int> convert(const std::wstring& s);

    /** @brief Преобразование числового вектора в строку.
     *  @param v Входной вектор индексов.
     *  @return Строка символов.
     */
    std::wstring convert(const std::vector<int>& v);

    /** @brief Валидация и нормализация ключа.
     *  @param s Исходная строка ключа.
     *  @return Нормализованный ключ (верхний регистр).
     *  @throw cipher_error Если ключ пустой, содержит недопустимые символы или является вырожденным.
     */
    std::wstring getValidKey(const std::wstring& s);

    /** @brief Валидация открытого текста.
     *  @param s Исходный текст.
     *  @return Очищенный текст (только заглавные буквы).
     *  @throw cipher_error Если после очистки текст пуст.
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /** @brief Валидация шифротекста.
     *  @param s Шифротекст.
     *  @return Проверенный шифротекст.
     *  @throw cipher_error Если шифротекст некорректен.
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modAlphaCipher() = delete; ///< Конструктор по умолчанию запрещен.

    /** @brief Конструктор класса шифратора.
     *  @param skey Строка ключа шифрования.
     *  @throw cipher_error При некорректном ключе.
     */
    modAlphaCipher(const std::wstring& skey);

    /** @brief Зашифрование текста.
     *  @param open_text Открытый текст. Регистр и спецсимволы игнорируются.
     *  @return Зашифрованная строка.
     *  @throw cipher_error Если открытый текст не содержит допустимых символов.
     */
    std::wstring encrypt(const std::wstring& open_text);

    /** @brief Расшифрование текста.
     *  @param cipher_text Зашифрованный текст (только заглавные буквы).
     *  @return Расшифрованная строка.
     *  @throw cipher_error Если шифротекст некорректен.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
