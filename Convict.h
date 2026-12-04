#pragma once

#include "Person.h"

/**
 * @brief Класс для представления осужденного
 */
class Convict : public Person
{
private:
    std::string birthDate;
    std::string passportNumber;
    std::string sentence;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    Convict();

    /**
     * @brief Конструктор с параметрами
     * @param surname Фамилия
     * @param name Имя
     * @param patronymic Отчество
     * @param id Идентификатор карточки учета
     * @param birthDate Дата рождения
     * @param passportNumber Серия и номер паспорта
     * @param sentence Назначенное наказание
     */
    Convict(const std::string& surname, const std::string& name,
            const std::string& patronymic, const std::string& id,
            const std::string& birthDate, const std::string& passportNumber,
            const std::string& sentence);

    virtual ~Convict() override = default;

    Convict(const Convict& other);
    Convict& operator=(const Convict& other);
    Convict(Convict&& other) noexcept;
    Convict& operator=(Convict&& other) noexcept;

    const std::string& GetBirthDate() const;
    void SetBirthDate(const std::string& date);

    const std::string& GetPassportNumber() const;
    void SetPassportNumber(const std::string& passport);

    const std::string& GetSentence() const;
    void SetSentence(const std::string& newSentence);

    std::string ToString() const override;
    std::string GetSummary() const override;

    bool operator==(const Convict& other) const;
    bool operator!=(const Convict& other) const;
};
