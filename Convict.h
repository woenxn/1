#pragma once

#include "Person.h"

/**
 * @brief Класс для представления осужденного
 */
class Convict : public Person
{
private:
    /**
     * @brief Дата рождения осужденного
     */
    std::string birthDate;

    /**
     * @brief Серия и номер паспорта осужденного
     */
    std::string passportNumber;

    /**
     * @brief Назначенное наказание
     */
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

    /**
     * @brief Виртуальный деструктор по умолчанию
     */
    virtual ~Convict() override = default;

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    Convict(const Convict& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Convict& operator=(const Convict& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Convict(Convict&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Convict& operator=(Convict&& other) noexcept;

    /**
     * @brief Получить дату рождения осужденного
     * @return Константная ссылка на строку с датой рождения
     */
    const std::string& GetBirthDate() const;

    /**
     * @brief Установить дату рождения осужденного
     * @param date Новая дата рождения
     */
    void SetBirthDate(const std::string& date);

    /**
     * @brief Получить серию и номер паспорта осужденного
     * @return Константная ссылка на номер паспорта
     */
    const std::string& GetPassportNumber() const;

    /**
     * @brief Установить серию и номер паспорта осужденного
     * @param passport Новая серия и номер паспорта
     */
    void SetPassportNumber(const std::string& passport);

    /**
     * @brief Получить назначенное наказание
     * @return Константная ссылка на описание наказания
     */
    const std::string& GetSentence() const;

    /**
     * @brief Установить назначенное наказание
     * @param newSentence Новое описание наказания
     */
    void SetSentence(const std::string& newSentence);

    /**
     * @brief Получить полную информацию об осужденном
     * @return Строка с подробной информацией
     */
    std::string ToString() const override;

    /**
     * @brief Получить краткую сводную информацию об осужденном
     * @return Строка со сводкой для отчетов
     */
    std::string GetSummary() const override;

    /**
     * @brief Оператор проверки равенства осужденных
     * @param other Осужденный для сравнения
     * @return true, если объекты равны, иначе false
     */
    bool operator==(const Convict& other) const;

    /**
     * @brief Оператор проверки неравенства осужденных
     * @param other Осужденный для сравнения
     * @return true, если объекты не равны, иначе false
     */
    bool operator!=(const Convict& other) const;
};
