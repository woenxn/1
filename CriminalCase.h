#pragma once

#include <string>
#include <set>
#include <map>
#include "Investigator.h"
#include "Convict.h"
#include "CrimeArticle.h"

/**
 * @brief Класс для представления уголовного дела в архиве
 */
class CriminalCase
{
private:
    /**
     * @brief Уникальный номер дела
     */
    int id;

    /**
     * @brief Год открытия / архивации дела
     */
    int year;

    /**
     * @brief Следователь, ведущий дело
     */
    Investigator investigator;

    /**
     * @brief Осужденный по делу
     */
    Convict convict;

    /**
     * @brief Статья и характер преступления
     */
    CrimeArticle article;

    /**
     * @brief Краткое содержание дела
     */
    std::string description;

    /**
     * @brief Статический реестр занятых номеров дел
     */
    static std::set<int> existingIds;

    /**
     * @brief Статический счетчик копий для каждого номера дела
     */
    static std::map<int, int> idRefCount;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    CriminalCase();

    /**
     * @brief Конструктор с параметрами и проверкой уникальности номера дела
     * @param id Уникальный номер дела (должен быть больше нуля)
     * @param year Год открытия / архивации дела
     * @param investigator Следователь, ведущий дело
     * @param convict Осужденный по делу
     * @param article Статья и характер преступления
     * @param description Краткое содержание дела
     */
    CriminalCase(const int id,
        const int year,
        const Investigator& investigator,
        const Convict& convict,
        const CrimeArticle& article,
        const std::string& description);

    /**
     * @brief Деструктор с освобождением номера дела из реестра при удалении последней копии
     */
    ~CriminalCase();

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    CriminalCase(const CriminalCase& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    CriminalCase& operator=(const CriminalCase& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    CriminalCase(CriminalCase&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    CriminalCase& operator=(CriminalCase&& other) noexcept;

    /**
     * @brief Получить номер дела
     * @return Номер дела
     */
    int GetId() const;

    /**
     * @brief Установить новый уникальный номер дела
     * @param newId Новый номер дела (должен быть больше нуля)
     */
    void SetId(const int newId);

    /**
     * @brief Получить год дела
     * @return Год открытия / архивации дела
     */
    int GetYear() const;

    /**
     * @brief Установить год дела
     * @param newYear Новый год дела
     */
    void SetYear(const int newYear);

    /**
     * @brief Получить следователя по делу
     * @return Константная ссылка на объект следователя
     */
    const Investigator& GetInvestigator() const;

    /**
     * @brief Назначить следователя на дело
     * @param inv Объект следователя
     */
    void SetInvestigator(const Investigator& inv);

    /**
     * @brief Получить осужденного по делу
     * @return Константная ссылка на объект осужденного
     */
    const Convict& GetConvict() const;

    /**
     * @brief Установить осужденного по делу
     * @param conv Объект осужденного
     */
    void SetConvict(const Convict& conv);

    /**
     * @brief Получить статью преступления по делу
     * @return Константная ссылка на объект статьи преступления
     */
    const CrimeArticle& GetArticle() const;

    /**
     * @brief Установить статью преступления по делу
     * @param newArticle Новый объект статьи преступления
     */
    void SetArticle(const CrimeArticle& newArticle);

    /**
     * @brief Получить содержание дела
     * @return Константная ссылка на строку с содержанием дела
     */
    const std::string& GetDescription() const;

    /**
     * @brief Установить содержание дела
     * @param desc Новое содержание дела
     */
    void SetDescription(const std::string& desc);

    /**
     * @brief Проверить, занят ли указанный номер дела
     * @param searchId Номер дела для проверки
     * @return true, если дело с таким номером уже существует, иначе false
     */
    static bool IsIdExists(const int searchId);

    /**
     * @brief Очистить статический реестр занятых номеров дел
     */
    static void ResetRegistry();

    /**
     * @brief Получить полную информацию о деле
     * @return Строка с подробным описанием дела
     */
    std::string ToString() const;

    /**
     * @brief Получить краткую сводную информацию о деле
     * @return Краткая строка с описанием дела
     */
    std::string GetSummary() const;

    /**
     * @brief Оператор проверки равенства дел
     * @param other Дело для сравнения
     * @return true, если дела равны, иначе false
     */
    bool operator==(const CriminalCase& other) const;

    /**
     * @brief Оператор проверки неравенства дел
     * @param other Дело для сравнения
     * @return true, если дела не равны, иначе false
     */
    bool operator!=(const CriminalCase& other) const;
};
