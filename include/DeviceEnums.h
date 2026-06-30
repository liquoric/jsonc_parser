#pragma once

#include <cstddef>

/**
 * @enum DeviceCommand
 * @brief Команды протокола PIE HID для X-Keys XK-80/60.
 * @details Значения соответствуют протоколу P.I. Engineering SDK.
 */
enum class DeviceCommand : int {
    IndexBasedLed =
        179,  ///< Управление индикаторными LED (6=зеленый, 7=красный).
    SetFlashFrequency = 180,  ///< Задать частоту мигания для режима Flash.
    IndexBasedBacklight = 181,  ///< Управление подсветкой клавиш по индексу
                                ///< (0-79 синяя, 80-159 красная).
    RowsOnOff = 182  ///< Включить/выключить ряды подсветки (Bank 1/2).
};

/**
 * @enum LedColor
 * @brief Цвета подсветки клавиш.
 * @details Для команды IndexBasedBacklight: Bank 1 (0-79) = синий, Bank 2
 * (80-159) = красный.
 */
enum class LedColor : int {
    Blue = 0,  ///< Синяя подсветка (Bank 1, индексы 0-79).
    Red = 80   ///< Красная подсветка (Bank 2, индексы 80-159).
};

/**
 * @enum LedState
 * @brief Состояния подсветки/индикатора.
 * @details Для команд IndexBasedLed и IndexBasedBacklight: 0=off, 1=on,
 * 2=flash. Частота мигания для Flash задаётся отдельно через SetFlashFrequency.
 */
enum class LedState : int {
    Off = 0,  ///< Выключено.
    On = 1,   ///< Включено постоянно.
    Flash = 2  ///< Режим мигания (частота задаётся отдельно через
               ///< SetFlashFrequency).
};

/**
 * @enum IndicatorLedIndex
 * @brief Индексы индикаторных LED для команды IndexBasedLed.
 * @details По документации PIE HID: 6 = green индикатор, 7 = red индикатор.
 */
enum class IndicatorLedIndex : int {
    Green = 6,  ///< Зеленый индикатор подключения.
    Red = 7     ///< Красный индикатор отключения/ошибки.
};

/**
 * @enum BacklightBank
 * @brief Банки подсветки для команды RowsOnOff.
 * @details Bank 1 = синяя подсветка, Bank 2 = красная подсветка.
 */
enum class BacklightBank : int {
    Bank1 = 0,  ///< Синяя подсветка (Blue backlight).
    Bank2 = 1   ///< Красная подсветка (Red backlight).
};

/**
 * @namespace RowMask
 * @brief Маска рядов подсветки для команды RowsOnOff.
 * @details Биты 0-5 соответствуют рядам 1-6, 0xFF = все ряды включены, 0x00 =
 * все выключены.
 */
namespace RowMask {
static constexpr int All = 0xFF;   ///< Все ряды включены (255).
static constexpr int None = 0x00;  ///< Все ряды выключены (0).
}  // namespace RowMask

/**
 * @enum CallbackResult
 * @brief Результат колбэков PIE HID API.
 */
enum class CallbackResult : unsigned int {
    Handled = 1  ///< Событие обработано.
};

/**
 * @enum DeviceError
 * @brief Коды ошибок устройства, встречающиеся в обработчиках.
 */
enum class DeviceError : unsigned int {
    DeviceRemoved = 307  ///< Устройство удалено (отключено).
};

/**
 * @enum SwitchState
 * @brief Вкл/Выкл для бинарных переключателей протокола.
 */
enum class SwitchState : int {
    Disable = 0,  ///< Выключено.
    Enable = 1    ///< Включено.
};

/**
 * @enum ConnectionMode
 * @brief Выбранный транспорт связи с сервером (OPC UA или TCP).
 */
enum class ConnectionMode : int {
    Opc = 0,  ///< Подключение через OPC UA.
    Tcp = 1   ///< Подключение через TCP.
};

/**
 * @namespace DeviceConstants
 * @brief Константы устройства и конфигурации для X-Keys XK-80/60.
 */
namespace DeviceConstants {
static constexpr unsigned int MAX_DEVICE_CONNECT_ATTEMPTS =
    5;  ///< Максимальное число попыток подключения.
static constexpr size_t DEVICE_BUFFER_SIZE =
    80;  ///< Размер буфера для записи данных в устройство.
static constexpr size_t HID_ENUM_BUFFER_SIZE =
    128;  ///< Размер буфера для перечисления устройств HID.
static constexpr unsigned int DEFAULT_FLASH_FREQUENCY =
    30;  ///< Частота мигания кнопки по умолчанию.
static constexpr int WRITE_DATA_ERROR_CODE =
    404;  ///< Код ошибки при записи данных в устройство.
static constexpr int MAX_BUTTON_INDEX =
    79;  ///< Максимальный физический индекс кнопки (0-based, 8 рядов * 10
         ///< колонок - 1).
static constexpr int MIN_BUTTON_INDEX =
    0;  ///< Минимальный физический индекс кнопки (0-based).
static constexpr int MAX_BACKLIGHT_INDEX =
    159;  ///< Максимальный физический индекс подсветки (0-based, 0-79 синяя,
          ///< 80-159 красная).
static constexpr int MIN_BACKLIGHT_INDEX =
    0;  ///< Минимальный физический индекс подсветки (0-based).
static constexpr int EXPECTED_USAGE_PAGE =
    0x0C;  ///< Ожидаемый Usage Page для клавиатуры X-Keys.
static constexpr int EXPECTED_WRITE_LENGTH =
    36;  ///< Ожидаемый размер буфера записи для клавиатуры X-Keys.
static constexpr int DATA_OFFSET =
    3;  ///< Смещение данных в буфере HID (первые 3 байта — служебные).
static constexpr int MAX_COLS =
    10;  ///< Количество колонок в матрице кнопок (X-Keys XK-80).
static constexpr int MAX_ROWS =
    8;  ///< Количество рядов в матрице кнопок (X-Keys XK-80).
}  // namespace DeviceConstants

/**
 * @namespace ConfigConstants
 * @brief Константы конфигурации приложения.
 */
namespace ConfigConstants {
static constexpr int MAX_BUTTON_COUNT =
    60;  ///< Максимальное количество кнопок в конфигурации.
static constexpr int DEFAULT_UPDATE_CLIENT_TIME =
    5;  ///< Интервал обновления клиента по умолчанию (секунды).
static constexpr int DEFAULT_DEVICE_RETRY_INTERVAL =
    5;  ///< Задержка между попытками подключения к устройству по умолчанию (секунды).
static constexpr int DEFAULT_DEVICE_COOLDOWN_TIME =
    30;  ///< Cooldown после исчерпания попыток подключения к устройству по умолчанию (секунды).
static constexpr int MIN_UPDATE_CLIENT_TIME =
    1;  ///< Минимальный интервал опроса клиента (секунды).
static constexpr int MAX_UPDATE_CLIENT_TIME =
    3600;  ///< Максимальный интервал опроса клиента (секунды).
static constexpr int MIN_DEVICE_RETRY_INTERVAL =
    1;  ///< Минимальная задержка между попытками подключения к устройству (секунды).
static constexpr int MAX_DEVICE_RETRY_INTERVAL =
    60;  ///< Максимальная задержка между попытками подключения к устройству (секунды).
static constexpr int MIN_DEVICE_COOLDOWN_TIME =
    1;  ///< Минимальный cooldown период для устройства (секунды).
static constexpr int MAX_DEVICE_COOLDOWN_TIME =
    600;  ///< Максимальный cooldown период для устройства (секунды).
}  // namespace ConfigConstants

/**
 * @namespace ServiceConstants
 * @brief Константы сервиса и внутренних операций.
 */
namespace ServiceConstants {
static constexpr int DEVICE_WAIT_TIMEOUT_SEC =
    5;  ///< Максимальное ожидание готовности устройства при старте (секунды).
static constexpr int DEVICE_RETRY_INTERVAL_SEC =
    1;  ///< Интервал между попытками проверки устройства (секунды).
static constexpr int BASE_INTERVAL_MS =
    300;  ///< Базовый шаг опроса для отзывчивости цикла (мс).
static constexpr int POLL_INTERVAL_MS =
    BASE_INTERVAL_MS;  ///< Интервал опроса для проверки флагов остановки (мс).
static constexpr int MESSAGE_WAIT_TIMEOUT_MS =
    BASE_INTERVAL_MS;  ///< Таймаут ожидания сообщений в очереди (мс).
static constexpr int OPCUA_RUN_ITERATE_TIMEOUT_MS =
    BASE_INTERVAL_MS;  ///< Таймаут для UA_Client_run_iterate (мс).
static constexpr int TCP_PIPE_FETCH_TIMEOUT_MS =
    BASE_INTERVAL_MS;  ///< Таймаут ожидания значения в pipe TCP-подписки (мс).
}  // namespace ServiceConstants

/**
 * @namespace DeviceValidation
 * @brief Compile-time и runtime функции валидации для устройства.
 */
namespace DeviceValidation {

/**
 * @brief Проверить валидность индекса кнопки.
 * @param index Индекс кнопки для проверки.
 * @return true если индекс валиден, false иначе.
 */
constexpr bool isValidButtonIndex(int index) noexcept {
    return index >= DeviceConstants::MIN_BUTTON_INDEX &&
           index <= DeviceConstants::MAX_BUTTON_INDEX;
}

/**
 * @brief Проверить валидность индекса подсветки.
 * @param index Индекс подсветки для проверки.
 * @return true если индекс валиден, false иначе.
 */
constexpr bool isValidBacklightIndex(int index) noexcept {
    return index >= DeviceConstants::MIN_BACKLIGHT_INDEX &&
           index <= DeviceConstants::MAX_BACKLIGHT_INDEX;
}

/**
 * @brief Вычислить смещение для цвета подсветки.
 * @param color Цвет подсветки (Blue или Red).
 * @return 0 для синего, 80 для красного.
 */
constexpr int calculateColorOffset(LedColor color) noexcept {
    return (color == LedColor::Blue) ? 0 : static_cast<int>(LedColor::Red);
}

/**
 * @brief Получить противоположный цвет.
 * @param color Исходный цвет.
 * @return Противоположный цвет (Blue <-> Red).
 */
constexpr LedColor getOppositeColor(LedColor color) noexcept {
    return (color == LedColor::Blue) ? LedColor::Red : LedColor::Blue;
}

}  // namespace DeviceValidation

/**
 * @namespace CallbackConversion
 * @brief Функции преобразования для HID callback результатов.
 */
namespace CallbackConversion {

/**
 * @brief Преобразовать CallbackResult в HID callback результат.
 * @param result Результат callback.
 * @return Значение для возврата из HID callback.
 */
constexpr unsigned int toHidCallbackResult(CallbackResult result) noexcept {
    return static_cast<unsigned int>(result);
}

}  // namespace CallbackConversion
