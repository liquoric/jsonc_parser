#pragma once

#include <optional>
#include <string>

/**
*@enum ErrorCode
*@brief Унифицированные коды ошибок используемые при парсинге/инициализации.
*/

enum class ErrorCode {
    Success = 0,     ///< Операция выполнена успешно.
    FileNotFound,    ///< Файл не найден.
    ParseError,      ///< Ошибка парсинга.
    MissingSection,  ///< Отсутствует обязательная секция в конфигурации.
    InvalidButtonConfiguration,  ///< Некорректная конфигурация кнопки.
    DuplicateButtonNumber,       ///< Дубликат номера кнопки.
    InvalidAuthMode,             ///< Некорректный режим аутентификации.
    NonPositiveTimeout,          ///< Таймаут должен быть положительным.
    ConversionError,             ///< Ошибка преобразования типа.
    InvalidConfiguration         ///< Некорректная конфигурация.
};

/**
 * @struct Result
 * @brief Шаблонный контейнер для результата без исключений.
 * @details Хранит либо значение (value), либо код/сообщение ошибки.
 *          Используется во всех местах, где важно вернуть причину отказа
 *          пользователю/логам.
 * @tparam T Тип возвращаемого значения.
 */

 template <typename T>
 struct Result {
    std::optional<T> value;  ///< Значение результата (заполнено при успехе).
    ErrorCode error = ErrorCode::Success;  ///< Код ошибки (Success при успехе).
    std::string message;                   ///< Текст сообщения об ошибке.
     /**
     * @brief Проверить, успешна ли операция.
     * @return true если error == Success, false иначе.
     */
    bool isSuccess() const { return error == ErrorCode::Success; }
    /**
     * @brief Создать успешный результат.
     * @param v Значение результата.
     * @return Result<T> с установленным value и error = Success.
     */
    static Result<T> success(T v) {
        Result<T> r;
        r.value = std::move(v);
        r.error = ErrorCode::Success;
        return r;
    }
    /**
     * @brief Создать результат с ошибкой.
     * @param code Код ошибки.
     * @param msg Текст сообщения об ошибке (опционально).
     * @return Result<T> с установленным error и message, value = nullopt.
     */
    static Result<T> failure(ErrorCode code, std::string msg = {}) {
        Result<T> r;
        r.value.reset();
        r.error = code;
        r.message = std::move(msg);
        return r;
    }
 };

/**
 * @struct ResultVoid
 * @brief Специализация для операций, не возвращающих данные.
 * @details Аналогично Result<T>, но без поля value (используется для
 * void-операций).
 */
struct ResultVoid {
    ErrorCode error = ErrorCode::Success;  ///< Код ошибки (Success при успехе).
    std::string message;                   ///< Текст сообщения об ошибке.

    /**
     * @brief Проверить, успешна ли операция.
     * @return true если error == Success, false иначе.
     */
    bool isSuccess() const { return error == ErrorCode::Success; }

    /**
     * @brief Проверить, успешна ли операция (для использования в if).
     * @return true если error == Success, false иначе.
     */
    explicit operator bool() const { return isSuccess(); }

     /**
     * @brief Создать успешный результат.
     * @return ResultVoid с error = Success.
     */
    static ResultVoid success() { return {}; }

    /**
     * @brief Создать результат с ошибкой.
     * @param code Код ошибки.
     * @param msg Текст сообщения об ошибке (опционально).
     * @return ResultVoid с установленным error и message.
     */
    static ResultVoid failure(ErrorCode code, std::string msg = {}) {
        ResultVoid r;
        r.error = code;
        r.message = std::move(msg);
        return r;
    }
};