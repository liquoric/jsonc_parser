#pragma once

#include <string>

#include <DeviceEnums.h>

/**
 * @enum AuthMode
 * @brief Режим аутентификации OPC UA клиента.
 */
enum class AuthMode : int {
    Anonymous = 0,     ///< Анонимное подключение без аутентификации.
    UserPassword = 1,  ///< Аутентификация по имени пользователя и паролю (из
                       ///< config.xml).
    Certificate = 2  ///< Аутентификация по сертификату X509.
};

/**
 * @struct AppConfig
 * @brief Настройки подключения и таймингов OPC UA клиента.
 * @details Содержит все параметры, необходимые для подключения к OPC UA серверу
 *          и управления устройством. Все значения нормализованы и проверены.
 */
struct AppConfig
{
    ConnectionMode mode =
        ConnectionMode::Opc;  ///< Выбранный транспорт (OPC UA или TCP).
    std::string opcServerAddress;  ///< Полный URL OPC UA сервера (например,
                                   ///< "opc.tcp://localhost:62544").
    AuthMode authenticationMode =
        AuthMode::Anonymous;  ///< Выбранный режим аутентификации.
    std::string userName;   ///< Имя пользователя для режима UserPassword.
    std::string password;   ///< Пароль для режима UserPassword.
    std::string certificatePath;  ///< Путь к client certificate (для режимов
                                  ///< UserPassword/Certificate).
    std::string privateKeyPath;  ///< Путь к private key (для режимов
                                 ///< UserPassword/Certificate).
    std::string trustListPath;  ///< Путь к trust list (опционально, для режимов
                                ///< UserPassword/Certificate).

    std::string tcpServerAddress;  ///< Полный URL TCP сервера (например,
                                   ///< "tcp://localhost:4388").
    AuthMode tcpAuthenticationMode =
        AuthMode::Anonymous;  ///< Выбранный режим аутентификации TCP сервера.
    std::string tcpUserName;  ///< Имя пользователя для режима UserPassword.
    std::string tcpPassword;  ///< Пароль для режима UserPassword.
    
    int updateClientTime =
        0;  ///< Задержка при переподключении к OPC UA серверу в секундах (1-3600).
    int deviceRetryInterval =
        0;  ///< Задержка между попытками подключения к устройству в секундах (1-60).
    int deviceCooldownTime =
        0;  ///< Cooldown после исчерпания попыток подключения к устройству в секундах (1-600).
};
