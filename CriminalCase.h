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
    Investigator investigator;
    Convict convict;
    CrimeArticle article;
    std::string description;

    static std::set<int> existingIds;
    static std::map<int, int> idRefCount;

public:
    CriminalCase();

    CriminalCase(const int id,
        const int year,
        const Investigator& investigator,
        const Convict& convict,
        const CrimeArticle& article,
        const std::string& description);

    ~CriminalCase();

    CriminalCase(const CriminalCase& other);
    CriminalCase& operator=(const CriminalCase& other);
    CriminalCase(CriminalCase&& other) noexcept;
    CriminalCase& operator=(CriminalCase&& other) noexcept;

    int GetId() const;
    void SetId(const int newId);

    int GetYear() const;
    void SetYear(const int newYear);

    const Investigator& GetInvestigator() const;
    void SetInvestigator(const Investigator& inv);

    const Convict& GetConvict() const;
    void SetConvict(const Convict& conv);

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
