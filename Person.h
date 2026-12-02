#pragma once

#include <string>

/**
 * @brief Абстрактный базовый класс для представления человека
 */
class Person
{
protected:
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string id;

    Person();
    Person(const std::string& surname, const std::string& name,
        const std::string& patronymic, const std::string& id);
    Person(const Person& other);
    Person& operator=(const Person& other);
    Person(Person&& other) noexcept;
    Person& operator=(Person&& other) noexcept;

private:
    static size_t nextId;

public:
    virtual ~Person() = default;

    const std::string& GetSurname() const;
    void SetSurname(const std::string& s);

    const std::string& GetName() const;
    void SetName(const std::string& n);

    const std::string& GetPatronymic() const;
    void SetPatronymic(const std::string& p);

    const std::string& GetId() const;
    void SetId(const std::string& newId);

    std::string GetFullName() const;

    static size_t GetNextId();
    static void ResetNextId(const size_t start = 0);

    virtual std::string ToString() const = 0;
    virtual std::string GetSummary() const = 0;

    bool operator==(const Person& other) const;
    bool operator!=(const Person& other) const;
};
