#include "Investigator.h"
#include <utility>

Investigator::Investigator()
    : Person(), rank(""), department(""), serviceYears(0)
{
}

Investigator::Investigator(const std::string& surname, const std::string& name,
                           const std::string& patronymic, const std::string& id,
                           const std::string& rank, const std::string& department,
                           const int serviceYears)
    : Person(surname, name, patronymic, id),
      rank(rank),
      department(department),
      serviceYears(serviceYears)
{
}

Investigator::Investigator(const Investigator& other)
    : Person(other),
      rank(other.rank),
      department(other.department),
      serviceYears(other.serviceYears)
{
}

Investigator& Investigator::operator=(const Investigator& other)
{
    if (this != &other)
    {
        Person::operator=(other);
        rank = other.rank;
        department = other.department;
        serviceYears = other.serviceYears;
    }
    return *this;
}

Investigator::Investigator(Investigator&& other) noexcept
    : Person(std::move(other)),
      rank(std::move(other.rank)),
      department(std::move(other.department)),
      serviceYears(other.serviceYears)
{
    other.serviceYears = 0;
}

Investigator& Investigator::operator=(Investigator&& other) noexcept
{
    if (this != &other)
    {
        Person::operator=(std::move(other));
        rank = std::move(other.rank);
        department = std::move(other.department);
        serviceYears = other.serviceYears;
        other.serviceYears = 0;
    }
    return *this;
}

const std::string& Investigator::GetRank() const
{
    return rank;
}

void Investigator::SetRank(const std::string& newRank)
{
    rank = newRank;
}

const std::string& Investigator::GetDepartment() const
{
    return department;
}

void Investigator::SetDepartment(const std::string& dept)
{
    department = dept;
}

int Investigator::GetServiceYears() const
{
    return serviceYears;
}

void Investigator::SetServiceYears(const int years)
{
    serviceYears = years;
}

std::string Investigator::ToString() const
{
    std::string res = "[Следователь] ФИО: " + GetFullName();
    if (!id.empty())
    {
        res += " (ID: " + id + ")";
    }
    res += " | Звание: " + rank;
    res += " | Отдел: " + department;
    res += " | Выслуга: " + std::to_string(serviceYears) + " лет";
    return res;
}

std::string Investigator::GetSummary() const
{
    std::string res = "Следователь: " + GetFullName();
    res += " | Звание: " + rank;
    res += " | Отдел: " + department;
    return res;
}

bool Investigator::operator==(const Investigator& other) const
{
    return Person::operator==(other) &&
           rank == other.rank &&
           department == other.department &&
           serviceYears == other.serviceYears;
}

bool Investigator::operator!=(const Investigator& other) const
{
    return !(*this == other);
}
