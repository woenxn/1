#include "CriminalCase.h"
#include <utility>
#include <stdexcept>

std::set<int> CriminalCase::existingIds;
std::map<int, int> CriminalCase::idRefCount;

CriminalCase::CriminalCase()
    : id(0), year(0), investigator(nullptr), convict(nullptr), article(), description("")
{
}

CriminalCase::CriminalCase(const int id,
                           const int year,
                           Investigator* investigator,
                           Convict* convict,
                           const CrimeArticle& article,
                           const std::string& description)
    : id(id),
      year(year),
      investigator(investigator),
      convict(convict),
      article(article),
      description(description)
{
    if (this->id <= 0)
    {
        throw std::invalid_argument("Номер дела (ID) должен быть больше нуля");
    }
    if (existingIds.find(this->id) != existingIds.end())
    {
        throw std::invalid_argument("Дело с номером " + std::to_string(this->id) + " уже существует");
    }
    existingIds.insert(this->id);
    idRefCount[this->id] = 1;
}

CriminalCase::~CriminalCase()
{
    if (id > 0)
    {
        auto it = idRefCount.find(id);
        if (it != idRefCount.end())
        {
            if (--it->second <= 0)
            {
                idRefCount.erase(it);
                existingIds.erase(id);
            }
        }
    }
}

CriminalCase::CriminalCase(const CriminalCase& other)
    : id(other.id),
      year(other.year),
      investigator(other.investigator),
      convict(other.convict),
      article(other.article),
      description(other.description)
{
    if (id > 0)
    {
        idRefCount[id]++;
    }
}

CriminalCase& CriminalCase::operator=(const CriminalCase& other)
{
    if (this != &other)
    {
        if (id > 0)
        {
            auto it = idRefCount.find(id);
            if (it != idRefCount.end() && --it->second <= 0)
            {
                idRefCount.erase(it);
                existingIds.erase(id);
            }
        }

        id = other.id;
        year = other.year;
        investigator = other.investigator;
        convict = other.convict;
        article = other.article;
        description = other.description;

        if (id > 0)
        {
            idRefCount[id]++;
        }
    }
    return *this;
}

CriminalCase::CriminalCase(CriminalCase&& other) noexcept
    : id(other.id),
      year(other.year),
      investigator(other.investigator),
      convict(other.convict),
      article(std::move(other.article)),
      description(std::move(other.description))
{
    other.id = 0;
    other.year = 0;
    other.investigator = nullptr;
    other.convict = nullptr;
}

CriminalCase& CriminalCase::operator=(CriminalCase&& other) noexcept
{
    if (this != &other)
    {
        if (id > 0)
        {
            auto it = idRefCount.find(id);
            if (it != idRefCount.end() && --it->second <= 0)
            {
                idRefCount.erase(it);
                existingIds.erase(id);
            }
        }

        id = other.id;
        year = other.year;
        investigator = other.investigator;
        convict = other.convict;
        article = std::move(other.article);
        description = std::move(other.description);

        other.id = 0;
        other.year = 0;
        other.investigator = nullptr;
        other.convict = nullptr;
    }
    return *this;
}

int CriminalCase::GetId() const
{
    return id;
}

void CriminalCase::SetId(const int newId)
{
    if (newId <= 0)
    {
        throw std::invalid_argument("Номер дела (ID) должен быть больше нуля");
    }
    if (newId != id && existingIds.find(newId) != existingIds.end())
    {
        throw std::invalid_argument("Дело с номером " + std::to_string(newId) + " уже существует");
    }
    if (id > 0)
    {
        auto it = idRefCount.find(id);
        if (it != idRefCount.end() && --it->second <= 0)
        {
            idRefCount.erase(it);
            existingIds.erase(id);
        }
    }
    id = newId;
    existingIds.insert(id);
    idRefCount[id] = 1;
}

int CriminalCase::GetYear() const
{
    return year;
}

void CriminalCase::SetYear(const int newYear)
{
    year = newYear;
}

Investigator* CriminalCase::GetInvestigator() const
{
    return investigator;
}

void CriminalCase::SetInvestigator(Investigator* inv)
{
    investigator = inv;
}

Convict* CriminalCase::GetConvict() const
{
    return convict;
}

void CriminalCase::SetConvict(Convict* conv)
{
    convict = conv;
}

const CrimeArticle& CriminalCase::GetArticle() const
{
    return article;
}

void CriminalCase::SetArticle(const CrimeArticle& newArticle)
{
    article = newArticle;
}

const std::string& CriminalCase::GetDescription() const
{
    return description;
}

void CriminalCase::SetDescription(const std::string& desc)
{
    description = desc;
}

bool CriminalCase::IsIdExists(const int searchId)
{
    return existingIds.find(searchId) != existingIds.end();
}

void CriminalCase::ResetRegistry()
{
    existingIds.clear();
    idRefCount.clear();
}

std::string CriminalCase::ToString() const
{
    std::string res = "Уголовное дело № " + std::to_string(id) + " (Год: " + std::to_string(year) + "):\n";
    if (convict)
    {
        res += "  Осужденный: " + convict->GetFullName() + " (Паспорт: " + convict->GetPassportNumber() + ", Наказание: " + convict->GetSentence() + ")\n";
    }
    else
    {
        res += "  Осужденный: не указан\n";
    }
    if (investigator)
    {
        res += "  Следователь: " + investigator->GetFullName() + " (" + investigator->GetRank() + ", " + investigator->GetDepartment() + ")\n";
    }
    else
    {
        res += "  Следователь: не указан\n";
    }
    res += "  " + article.ToString() + "\n";
    res += "  Содержание: " + description;
    return res;
}

std::string CriminalCase::GetSummary() const
{
    std::string res = "Дело № " + std::to_string(id) + " (" + std::to_string(year) + " г.)";
    if (convict)
    {
        res += " | Осужденный: " + convict->GetFullName();
    }
    if (investigator)
    {
        res += " | Следователь: " + investigator->GetFullName();
    }
    res += " | " + article.ToString();
    return res;
}

bool CriminalCase::operator==(const CriminalCase& other) const
{
    return id == other.id &&
           year == other.year &&
           investigator == other.investigator &&
           convict == other.convict &&
           article == other.article &&
           description == other.description;
}

bool CriminalCase::operator!=(const CriminalCase& other) const
{
    return !(*this == other);
}
