#pragma once

#include <string>

/**
 * @brief Абстрактный базовый класс для представления человека
 */
class Person
{
protected:
    /**
     * @brief Статический счетчик для автоматической генерации идентификаторов
     */
    static size_t nextId;

    /**
     * @brief Фамилия человека
     */
    std::string surname;

    /**
     * @brief Имя человека
     */
    std::string name;

    /**
     * @brief Отчество человека
     */
    std::string patronymic;

    /**
     * @brief Уникальный идентификатор (ключ)
     */
    std::string id;

    /**
     * @brief Конструктор по умолчанию с автоматической генерацией идентификатора
     */
    Person();

    /**
     * @brief Конструктор с параметрами
     * @param surname Фамилия
     * @param name Имя
     * @param patronymic Отчество
     * @param id Идентификатор (не может быть пустым)
     */
    Person(const std::string& surname, const std::string& name,
        const std::string& patronymic, const std::string& id);

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    Person(const Person& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    Person& operator=(const Person& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    Person(Person&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    Person& operator=(Person&& other) noexcept;

public:
    /**
     * @brief Виртуальный деструктор по умолчанию
     */
    virtual ~Person() = default;

    /**
     * @brief Получить фамилию
     * @return Константная ссылка на фамилию
     */
    const std::string& GetSurname() const;

    /**
     * @brief Установить фамилию
     * @param s Новая фамилия
     */
    void SetSurname(const std::string& s);

    /**
     * @brief Получить имя
     * @return Константная ссылка на имя
     */
    const std::string& GetName() const;

    /**
     * @brief Установить имя
     * @param n Новое имя
     */
    void SetName(const std::string& n);

    /**
     * @brief Получить отчество
     * @return Константная ссылка на отчество
     */
    const std::string& GetPatronymic() const;

    /**
     * @brief Установить отчество
     * @param p Новое отчество
     */
    void SetPatronymic(const std::string& p);

    /**
     * @brief Получить идентификатор
     * @return Константная ссылка на идентификатор
     */
    const std::string& GetId() const;

    /**
     * @brief Установить идентификатор
     * @param newId Новый идентификатор (не может быть пустым)
     */
    void SetId(const std::string& newId);

    /**
     * @brief Получить полное ФИО
     * @return Строка формата "Фамилия Имя Отчество"
     */
    std::string GetFullName() const;

    /**
     * @brief Получить текущее значение счетчика идентификаторов
     * @return Значение счетчика nextId
     */
    static size_t GetNextId();

    /**
     * @brief Сбросить счетчик автоматической генерации идентификаторов
     * @param start Начальное значение счетчика (по умолчанию 0)
     */
    static void ResetNextId(const size_t start = 0);

    /**
     * @brief Получить полную информацию о человеке
     * @return Строка с подробной информацией
     */
    virtual std::string ToString() const = 0;

    /**
     * @brief Получить краткую сводную информацию о человеке
     * @return Строка со сводкой
     */
    virtual std::string GetSummary() const = 0;

    /**
     * @brief Оператор проверки равенства
     * @param other Сравниваемый объект
     * @return true, если все поля объектов совпадают, иначе false
     */
    bool operator==(const Person& other) const;

    /**
     * @brief Оператор проверки неравенства
     * @param other Сравниваемый объект
     * @return true, если объекты различаются, иначе false
     */
    bool operator!=(const Person& other) const;
};
