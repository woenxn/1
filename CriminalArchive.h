#pragma once

#include <string>
#include <vector>
#include "Investigator.h"
#include "Convict.h"
#include "CriminalCase.h"

/**
 * @brief Класс для управления архивом уголовного розыска
 */
class CriminalArchive
{
private:
    std::string name;
    std::string address;
    std::vector<Investigator> investigators;
    std::vector<Convict> convicts;
    std::vector<CriminalCase> cases;
    int nextCaseId;

public:
    CriminalArchive();
    CriminalArchive(const std::string& name, const std::string& address);
    ~CriminalArchive() = default;

    CriminalArchive(const CriminalArchive& other);
    CriminalArchive& operator=(const CriminalArchive& other);
    CriminalArchive(CriminalArchive&& other) noexcept;
    CriminalArchive& operator=(CriminalArchive&& other) noexcept;

    const std::string& GetName() const;
    void SetName(const std::string& newName);

    const std::string& GetAddress() const;
    void SetAddress(const std::string& newAddress);

    void AddInvestigator(const Investigator& investigator);
    void AddConvict(const Convict& convict);

    const CriminalCase& RegisterCase(const int year,
        const Investigator& investigator,
        const Convict& convict,
        const CrimeArticle& article,
        const std::string& description);

    const Investigator& FindInvestigatorById(const std::string& investigatorId) const;
    const Investigator& FindInvestigatorBySurname(const std::string& surname) const;
    const Convict& FindConvictByPassport(const std::string& passportNumber) const;
    const CriminalCase& FindCaseById(const int caseId) const;

    std::vector<CriminalCase> FindCasesByConvictFullName(const std::string& fullName) const;
    std::vector<CriminalCase> FindCasesByInvestigator(const std::string& investigatorQuery) const;
    std::vector<CriminalCase> FindCasesByContent(const std::string& keyword) const;
    std::vector<CriminalCase> FindCasesByArticle(const std::string& articleOrCategory) const;

    std::string GetCasesByConvictInfo(const std::string& fullName) const;
    std::string GetCasesByInvestigatorInfo(const std::string& investigatorQuery) const;
    std::string GetCasesByContentInfo(const std::string& keyword) const;
    std::string GetCasesByArticleInfo(const std::string& articleOrCategory) const;

    const std::vector<Investigator>& GetInvestigators() const;
    const std::vector<Convict>& GetConvicts() const;
    const std::vector<CriminalCase>& GetCases() const;

    size_t GetInvestigatorCount() const;
    size_t GetConvictCount() const;
    size_t GetCaseCount() const;
};
