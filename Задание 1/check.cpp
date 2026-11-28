/** @file check.cpp
 *  @brief Главный модуль тестирования шифра Гронсфельда.
 *  @details Программа выполняет проверку корректности работы модуля 
 *           modAlphaCipher на заданной паре "ключ-текст". 
 *           Осуществляет зашифрование и последующее расшифрование, 
 *           сравнивая результат с ожидаемым значением.
 *           Демонстрирует базовое использование API класса modAlphaCipher.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 *  @copyright ИБСТ ПГУ
 */
#include <iostream>
#include <locale>
#include "modAlphaCipher.h"

/** @brief Точка входа в программу тестирования.
 *  @details Устанавливает локаль ru_RU.UTF-8 для корректной работы с кириллицей.
 *           Создает экземпляр шифратора с ключом "ПРИВЕТ", зашифровывает текст "РУКА",
 *           затем расшифровывает полученный шифротекст. Выводит результаты в консоль
 *           и проверяет соответствие шифротекста и восстановленного текста эталонным значениям.
 *  @return 0 при успешном завершении, иначе код ошибки.
 *  @note Ожидаемый шифротекст для ключа "ПРИВЕТ" и текста "РУКА": ЯГТВ.
 */
int main() {
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wcout.imbue(std::locale());
    std::wcin.imbue(std::locale());

    try {
        modAlphaCipher cipher(L"ПРИВЕТ");
        std::wstring text = L"РУКА";
        std::wstring enc  = cipher.encrypt(text);
        std::wstring dec  = cipher.decrypt(enc);

        std::wcout << L"Ключ:            ПРИВЕТ\n";
        std::wcout << L"Открытый текст:  " << text << L"\n";
        std::wcout << L"Шифротекст:      " << enc  << L"\n";
        std::wcout << L"Расшифровано:    " << dec  << L"\n";

        if (enc == L"ЯГТВ" && dec == text)
            std::wcout << L"OK\n";
        else
            std::wcout << L"ERR\n";
    } catch (const std::exception& e) {
        std::wcout << L"Исключение: " << e.what() << L"\n";
    }
    return 0;
}
