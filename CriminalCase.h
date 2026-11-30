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
    int id;
    int year;
    Investigator* investigator;
    Convict* convict;
    CrimeArticle article;
    std::string description;

    static std::set<int> existingIds;
    static std::map<int, int> idRefCount;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    CriminalCase();

    /**
     * @brief Конструктор с параметрами
     * @param id Уникальный номер дела (> 0)
     * @param year Год открытия/архивации дела
     * @param investigator Указатель на следователя
     * @param convict Указатель на осужденного
     * @param article Статья и характер преступления
     * @param description Краткое содержание дела
     */
    CriminalCase(const int id,
                 const int year,
                 Investigator* investigator,
                 Convict* convict,
                 const CrimeArticle& article,
                 const std::string& description);

    /**
     * @brief Деструктор (освобождает ID из реестра при удалении последней копии)
     */
    ~CriminalCase();

    CriminalCase(const CriminalCase& other);
    CriminalCase& operator=(const CriminalCase& other);
    CriminalCase(CriminalCase&& other) noexcept;
    CriminalCase& operator=(CriminalCase&& other) noexcept;

    int GetId() const;
    void SetId(const int newId);

    int GetYear() const;
    void SetYear(const int newYear);

    Investigator* GetInvestigator() const;
    void SetInvestigator(Investigator* inv);

    Convict* GetConvict() const;
    void SetConvict(Convict* conv);

    const CrimeArticle& GetArticle() const;
    void SetArticle(const CrimeArticle& newArticle);

    const std::string& GetDescription() const;
    void SetDescription(const std::string& desc);

    static bool IsIdExists(const int searchId);
    static void ResetRegistry();

    std::string ToString() const;
    std::string GetSummary() const;

    bool operator==(const CriminalCase& other) const;
    bool operator!=(const CriminalCase& other) const;
};
