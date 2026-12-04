#include "Convict.h"
#include <utility>

Convict::Convict()
    : Person(), birthDate(""), passportNumber(""), sentence("")
{
}

Convict::Convict(const std::string& surname, const std::string& name,
                 const std::string& patronymic, const std::string& id,
                 const std::string& birthDate, const std::string& passportNumber,
                 const std::string& sentence)
    : Person(surname, name, patronymic, id),
      birthDate(birthDate),
      passportNumber(passportNumber),
      sentence(sentence)
{
}

Convict::Convict(const Convict& other)
    : Person(other),
      birthDate(other.birthDate),
      passportNumber(other.passportNumber),
      sentence(other.sentence)
{
}

Convict& Convict::operator=(const Convict& other)
{
    if (this != &other)
    {
        Person::operator=(other);
        birthDate = other.birthDate;
        passportNumber = other.passportNumber;
        sentence = other.sentence;
    }
    return *this;
}

Convict::Convict(Convict&& other) noexcept
    : Person(std::move(other)),
      birthDate(std::move(other.birthDate)),
      passportNumber(std::move(other.passportNumber)),
      sentence(std::move(other.sentence))
{
}

Convict& Convict::operator=(Convict&& other) noexcept
{
    if (this != &other)
    {
        Person::operator=(std::move(other));
        birthDate = std::move(other.birthDate);
        passportNumber = std::move(other.passportNumber);
        sentence = std::move(other.sentence);
    }
    return *this;
}

const std::string& Convict::GetBirthDate() const
{
    return birthDate;
}

void Convict::SetBirthDate(const std::string& date)
{
    birthDate = date;
}

const std::string& Convict::GetPassportNumber() const
{
    return passportNumber;
}

void Convict::SetPassportNumber(const std::string& passport)
{
    passportNumber = passport;
}

const std::string& Convict::GetSentence() const
{
    return sentence;
}

void Convict::SetSentence(const std::string& newSentence)
{
    sentence = newSentence;
}

std::string Convict::ToString() const
{
    std::string res = "[Осужденный] ФИО: " + GetFullName();
    if (!id.empty())
    {
        res += " (ID: " + id + ")";
    }
    res += " | Дата рождения: " + birthDate;
    res += " | Паспорт: " + passportNumber;
    res += " | Наказание: " + sentence;
    return res;
}

std::string Convict::GetSummary() const
{
    std::string res = "Осужденный: " + GetFullName();
    res += " | Паспорт: " + passportNumber;
    res += " | Наказание: " + sentence;
    return res;
}

bool Convict::operator==(const Convict& other) const
{
    return Person::operator==(other) &&
           birthDate == other.birthDate &&
           passportNumber == other.passportNumber &&
           sentence == other.sentence;
}

bool Convict::operator!=(const Convict& other) const
{
    return !(*this == other);
}
