#pragma once

#include "Person.h"

/**
 * @brief Класс для представления следователя уголовного розыска
 */
class Investigator : public Person
{
private:
    std::string rank;
    std::string department;
    int serviceYears;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    Investigator();

    /**
     * @brief Конструктор с параметрами
     * @param surname Фамилия
     * @param name Имя
     * @param patronymic Отчество
     * @param id Номер удостоверения / табельный номер
     * @param rank Звание
     * @param department Отдел
     * @param serviceYears Выслуга лет
     */
    Investigator(const std::string& surname, const std::string& name,
                 const std::string& patronymic, const std::string& id,
                 const std::string& rank, const std::string& department,
                 const int serviceYears);

    virtual ~Investigator() override = default;

    Investigator(const Investigator& other);
    Investigator& operator=(const Investigator& other);
    Investigator(Investigator&& other) noexcept;
    Investigator& operator=(Investigator&& other) noexcept;

    const std::string& GetRank() const;
    void SetRank(const std::string& newRank);

    const std::string& GetDepartment() const;
    void SetDepartment(const std::string& dept);

    int GetServiceYears() const;
    void SetServiceYears(const int years);

    std::string ToString() const override;
    std::string GetSummary() const override;

    bool operator==(const Investigator& other) const;
    bool operator!=(const Investigator& other) const;
};
