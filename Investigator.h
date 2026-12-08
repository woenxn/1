#pragma once

#include "Person.h"

/**
 * @brief Класс для представления следователя уголовного розыска
 */
class Investigator : public Person
{
private:
    /**
     * @brief Специальное звание следователя
     */
    std::string rank;

    /**
     * @brief Отдел (подразделение), в котором служит следователь
     */
    std::string department;

    /**
     * @brief Выслуга лет
     */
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

    /**
     * @brief Виртуальный деструктор по умолчанию
     */
    virtual ~Investigator() override = default;

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    Investigator(const Investigator& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Investigator& operator=(const Investigator& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Investigator(Investigator&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Investigator& operator=(Investigator&& other) noexcept;

    /**
     * @brief Получить звание следователя
     * @return Константная ссылка на строку со званием
     */
    const std::string& GetRank() const;

    /**
     * @brief Установить звание следователя
     * @param newRank Новое звание
     */
    void SetRank(const std::string& newRank);

    /**
     * @brief Получить название отдела
     * @return Константная ссылка на название отдела
     */
    const std::string& GetDepartment() const;

    /**
     * @brief Установить название отдела
     * @param dept Новое название отдела
     */
    void SetDepartment(const std::string& dept);

    /**
     * @brief Получить выслугу лет следователя
     * @return Количество лет выслуги
     */
    int GetServiceYears() const;

    /**
     * @brief Установить выслугу лет следователя
     * @param years Новое количество лет выслуги
     */
    void SetServiceYears(const int years);

    /**
     * @brief Получить полную информацию о следователе
     * @return Строка с подробной информацией
     */
    std::string ToString() const override;

    /**
     * @brief Получить краткую сводную информацию о следователе
     * @return Строка со сводкой для отчетов
     */
    std::string GetSummary() const override;

    /**
     * @brief Оператор проверки равенства следователей
     * @param other Следователь для сравнения
     * @return true, если объекты равны, иначе false
     */
    bool operator==(const Investigator& other) const;

    /**
     * @brief Оператор проверки неравенства следователей
     * @param other Следователь для сравнения
     * @return true, если объекты не равны, иначе false
     */
    bool operator!=(const Investigator& other) const;
};
