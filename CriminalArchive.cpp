#include "CriminalArchive.h"
#include <utility>

CriminalArchive::CriminalArchive()
    : name(""), address(""), nextCaseId(1)
{
}

CriminalArchive::CriminalArchive(const std::string& name, const std::string& address)
    : name(name), address(address), nextCaseId(1)
{
}

CriminalArchive::CriminalArchive(const CriminalArchive& other)
    : name(other.name),
      address(other.address),
      investigators(other.investigators),
      convicts(other.convicts),
      cases(other.cases),
      nextCaseId(other.nextCaseId)
{
}

CriminalArchive& CriminalArchive::operator=(const CriminalArchive& other)
{
    if (this != &other)
    {
        name = other.name;
        address = other.address;
        investigators = other.investigators;
        convicts = other.convicts;
        cases = other.cases;
        nextCaseId = other.nextCaseId;
    }
    return *this;
}

CriminalArchive::CriminalArchive(CriminalArchive&& other) noexcept
    : name(std::move(other.name)),
      address(std::move(other.address)),
      investigators(std::move(other.investigators)),
      convicts(std::move(other.convicts)),
      cases(std::move(other.cases)),
      nextCaseId(other.nextCaseId)
{
    other.nextCaseId = 1;
}

CriminalArchive& CriminalArchive::operator=(CriminalArchive&& other) noexcept
{
    if (this != &other)
    {
        name = std::move(other.name);
        address = std::move(other.address);
        investigators = std::move(other.investigators);
        convicts = std::move(other.convicts);
        cases = std::move(other.cases);
        nextCaseId = other.nextCaseId;
        other.nextCaseId = 1;
    }
    return *this;
}

const std::string& CriminalArchive::GetName() const
{
    return name;
}

void CriminalArchive::SetName(const std::string& newName)
{
    name = newName;
}

const std::string& CriminalArchive::GetAddress() const
{
    return address;
}

void CriminalArchive::SetAddress(const std::string& newAddress)
{
    address = newAddress;
}

void CriminalArchive::AddInvestigator(Investigator* investigator)
{
    if (investigator)
    {
        investigators.push_back(investigator);
    }
}

void CriminalArchive::AddConvict(Convict* convict)
{
    if (convict)
    {
        convicts.push_back(convict);
    }
}

CriminalCase* CriminalArchive::RegisterCase(const int year,
                                            Investigator* investigator,
                                            Convict* convict,
                                            const CrimeArticle& article,
                                            const std::string& description)
{
    while (CriminalCase::IsIdExists(nextCaseId))
    {
        nextCaseId++;
    }
    const int caseId = nextCaseId++;
    CriminalCase* criminalCase = new CriminalCase(caseId, year, investigator, convict, article, description);
    cases.push_back(criminalCase);
    return criminalCase;
}

Investigator* CriminalArchive::FindInvestigatorById(const std::string& investigatorId) const
{
    for (const auto& inv : investigators)
    {
        if (inv && inv->GetId() == investigatorId)
        {
            return inv;
        }
    }
    return nullptr;
}

Investigator* CriminalArchive::FindInvestigatorBySurname(const std::string& surname) const
{
    for (const auto& inv : investigators)
    {
        if (inv && inv->GetSurname() == surname)
        {
            return inv;
        }
    }
    return nullptr;
}

Convict* CriminalArchive::FindConvictByPassport(const std::string& passportNumber) const
{
    for (const auto& conv : convicts)
    {
        if (conv && conv->GetPassportNumber() == passportNumber)
        {
            return conv;
        }
    }
    return nullptr;
}

CriminalCase* CriminalArchive::FindCaseById(const int caseId) const
{
    for (const auto& c : cases)
    {
        if (c && c->GetId() == caseId)
        {
            return c;
        }
    }
    return nullptr;
}

std::vector<CriminalCase*> CriminalArchive::FindCasesByConvictFullName(const std::string& fullName) const
{
    std::vector<CriminalCase*> result;
    if (fullName.empty())
    {
        return result;
    }
    for (const auto& c : cases)
    {
        if (c && c->GetConvict() && c->GetConvict()->GetFullName().find(fullName) != std::string::npos)
        {
            result.push_back(c);
        }
    }
    return result;
}

std::vector<CriminalCase*> CriminalArchive::FindCasesByInvestigator(const std::string& investigatorQuery) const
{
    std::vector<CriminalCase*> result;
    if (investigatorQuery.empty())
    {
        return result;
    }
    for (const auto& c : cases)
    {
        if (c && c->GetInvestigator() &&
            (c->GetInvestigator()->GetFullName().find(investigatorQuery) != std::string::npos ||
             c->GetInvestigator()->GetId() == investigatorQuery))
        {
            result.push_back(c);
        }
    }
    return result;
}

std::vector<CriminalCase*> CriminalArchive::FindCasesByContent(const std::string& keyword) const
{
    std::vector<CriminalCase*> result;
    if (keyword.empty())
    {
        return result;
    }
    for (const auto& c : cases)
    {
        if (c && c->GetDescription().find(keyword) != std::string::npos)
        {
            result.push_back(c);
        }
    }
    return result;
}

std::vector<CriminalCase*> CriminalArchive::FindCasesByArticle(const std::string& articleOrCategory) const
{
    std::vector<CriminalCase*> result;
    if (articleOrCategory.empty())
    {
        return result;
    }
    for (const auto& c : cases)
    {
        if (c)
        {
            const auto& art = c->GetArticle();
            if (art.GetArticleNumber().find(articleOrCategory) != std::string::npos ||
                art.GetTitle().find(articleOrCategory) != std::string::npos ||
                art.GetCrimeCategory().find(articleOrCategory) != std::string::npos)
            {
                result.push_back(c);
            }
        }
    }
    return result;
}

std::string CriminalArchive::GetCasesByConvictInfo(const std::string& fullName) const
{
    std::string summary = "=== Дела по ФИО осужденного: " + fullName + " ===\n";
    const auto found = FindCasesByConvictFullName(fullName);
    if (found.empty())
    {
        summary += "Дела для указанного осужденного не найдены.\n";
        return summary;
    }
    summary += "Найдено дел: " + std::to_string(found.size()) + "\n";
    summary += "--------------------------------------------------\n";
    for (const auto& c : found)
    {
        summary += c->ToString() + "\n\n";
    }
    return summary;
}

std::string CriminalArchive::GetCasesByInvestigatorInfo(const std::string& investigatorQuery) const
{
    std::string summary = "=== Дела следователя: " + investigatorQuery + " ===\n";
    const auto found = FindCasesByInvestigator(investigatorQuery);
    if (found.empty())
    {
        summary += "Дела, которые вел данный следователь, не найдены.\n";
        return summary;
    }
    summary += "Найдено дел: " + std::to_string(found.size()) + "\n";
    summary += "--------------------------------------------------\n";
    for (const auto& c : found)
    {
        summary += c->ToString() + "\n\n";
    }
    return summary;
}

std::string CriminalArchive::GetCasesByContentInfo(const std::string& keyword) const
{
    std::string summary = "=== Поиск дел по содержанию (\"" + keyword + "\") ===\n";
    const auto found = FindCasesByContent(keyword);
    if (found.empty())
    {
        summary += "Дела с указанным содержанием не найдены.\n";
        return summary;
    }
    summary += "Найдено дел: " + std::to_string(found.size()) + "\n";
    summary += "--------------------------------------------------\n";
    for (const auto& c : found)
    {
        summary += c->ToString() + "\n\n";
    }
    return summary;
}

std::string CriminalArchive::GetCasesByArticleInfo(const std::string& articleOrCategory) const
{
    std::string summary = "=== Дела по статье / характеру преступления (\"" + articleOrCategory + "\") ===\n";
    const auto found = FindCasesByArticle(articleOrCategory);
    if (found.empty())
    {
        summary += "Дела по данной статье или характеру преступления не найдены.\n";
        return summary;
    }
    summary += "Найдено дел: " + std::to_string(found.size()) + "\n";
    summary += "--------------------------------------------------\n";
    for (const auto& c : found)
    {
        summary += c->ToString() + "\n\n";
    }
    return summary;
}

const std::vector<Investigator*>& CriminalArchive::GetInvestigators() const
{
    return investigators;
}

const std::vector<Convict*>& CriminalArchive::GetConvicts() const
{
    return convicts;
}

const std::vector<CriminalCase*>& CriminalArchive::GetCases() const
{
    return cases;
}

size_t CriminalArchive::GetInvestigatorCount() const
{
    return investigators.size();
}

size_t CriminalArchive::GetConvictCount() const
{
    return convicts.size();
}

size_t CriminalArchive::GetCaseCount() const
{
    return cases.size();
}
