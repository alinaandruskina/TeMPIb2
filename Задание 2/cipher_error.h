/** @file cipher_error.h
 *  @brief Заголовочный файл класса пользовательского исключения для модулей шифрования.
 *  @details Содержит объявление класса cipher_error, наследуемого от std::invalid_argument.
 *           Используется для обработки ошибок валидации входных данных 
 *           (некорректный ключ, пустой текст, недопустимые символы) 
 *           в модулях modAlphaCipher и modBetaCipher.
 *  @author Андрюшкина А.А.
 *  @version 1.0
 *  @date 28.11.2026
 *  @copyright ИБСТ ПГУ
 */
#pragma once
#include <stdexcept>
#include <string>

/** @class cipher_error
 *  @brief Класс исключения для ошибок криптографических операций.
 *  @details Наследуется от std::invalid_argument. Предназначен для однозначной 
 *           идентификации ошибок, возникших внутри модулей шифрования, 
 *           в отличие от стандартных исключений библиотеки C++.
 */
class cipher_error : public std::invalid_argument {
public:
    /** @brief Конструктор исключения из строки std::string.
     *  @param what_arg Сообщение об ошибке.
     */
    explicit cipher_error(const std::string& what_arg) 
        : std::invalid_argument(what_arg) {}

    /** @brief Конструктор исключения из C-строки.
     *  @param what_arg Сообщение об ошибке в виде массива символов.
     */
    explicit cipher_error(const char* what_arg) 
        : std::invalid_argument(what_arg) {}
};
