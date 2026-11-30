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
    std::vector<Investigator*> investigators;
    std::vector<Convict*> convicts;
    std::vector<CriminalCase*> cases;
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

    void AddInvestigator(Investigator* investigator);
    void AddConvict(Convict* convict);

    /**
     * @brief Регистрация нового дела в архиве
     * @param year Год дела
     * @param investigator Следователь
     * @param convict Осужденный
     * @param article Статья и характер преступления
     * @param description Содержание дела
     * @return Указатель на созданное дело
     */
    CriminalCase* RegisterCase(const int year,
                               Investigator* investigator,
                               Convict* convict,
                               const CrimeArticle& article,
                               const std::string& description);

    Investigator* FindInvestigatorById(const std::string& investigatorId) const;
    Investigator* FindInvestigatorBySurname(const std::string& surname) const;
    Convict* FindConvictByPassport(const std::string& passportNumber) const;
    CriminalCase* FindCaseById(const int caseId) const;

    /**
     * @brief Поиск дел по ФИО осужденного (Задание 1)
     */
    std::vector<CriminalCase*> FindCasesByConvictFullName(const std::string& fullName) const;

    /**
     * @brief Поиск дел, которые вел данный следователь (Задание 2)
     */
    std::vector<CriminalCase*> FindCasesByInvestigator(const std::string& investigatorQuery) const;

    /**
     * @brief Поиск дел по ключевому слову в содержании (Задание 3)
     */
    std::vector<CriminalCase*> FindCasesByContent(const std::string& keyword) const;

    /**
     * @brief Поиск дел по статье или характеру преступления (Задание 4)
     */
    std::vector<CriminalCase*> FindCasesByArticle(const std::string& articleOrCategory) const;

    /**
     * @brief Задание 1: выдать список дел по ФИО осужденного
     */
    std::string GetCasesByConvictInfo(const std::string& fullName) const;

    /**
     * @brief Задание 2: выдать список дел, которые вел данный следователь
     */
    std::string GetCasesByInvestigatorInfo(const std::string& investigatorQuery) const;

    /**
     * @brief Задание 3: найти дела по содержанию
     */
    std::string GetCasesByContentInfo(const std::string& keyword) const;

    /**
     * @brief Задание 4: выдать список дел по статье или характеру преступления
     */
    std::string GetCasesByArticleInfo(const std::string& articleOrCategory) const;

    const std::vector<Investigator*>& GetInvestigators() const;
    const std::vector<Convict*>& GetConvicts() const;
    const std::vector<CriminalCase*>& GetCases() const;

    size_t GetInvestigatorCount() const;
    size_t GetConvictCount() const;
    size_t GetCaseCount() const;
};
