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
    /**
     * @brief Название архива
     */
    std::string name;

    /**
     * @brief Адрес архива
     */
    std::string address;

    /**
     * @brief Список следователей в базе архива
     */
    std::vector<Investigator> investigators;

    /**
     * @brief Список осужденных в базе архива
     */
    std::vector<Convict> convicts;

    /**
     * @brief Список уголовных дел, хранящихся в архиве
     */
    std::vector<CriminalCase> cases;

    /**
     * @brief Счетчик для автоматического присвоения номера нового дела
     */
    static int nextCaseId;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    CriminalArchive();

    /**
     * @brief Конструктор с параметрами
     * @param name Название архива
     * @param address Адрес архива
     */
    CriminalArchive(const std::string& name, const std::string& address);

    /**
     * @brief Деструктор по умолчанию
     */
    ~CriminalArchive() = default;

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    CriminalArchive(const CriminalArchive& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    CriminalArchive& operator=(const CriminalArchive& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    CriminalArchive(CriminalArchive&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    CriminalArchive& operator=(CriminalArchive&& other) noexcept;

    /**
     * @brief Получить название архива
     * @return Константная ссылка на название архива
     */
    const std::string& GetName() const;

    /**
     * @brief Установить название архива
     * @param newName Новое название архива
     */
    void SetName(const std::string& newName);

    /**
     * @brief Получить адрес архива
     * @return Константная ссылка на адрес архива
     */
    const std::string& GetAddress() const;

    /**
     * @brief Установить адрес архива
     * @param newAddress Новый адрес архива
     */
    void SetAddress(const std::string& newAddress);

    /**
     * @brief Добавить следователя в базу архива
     * @param investigator Объект следователя
     */
    void AddInvestigator(const Investigator& investigator);

    /**
     * @brief Добавить осужденного в базу архива
     * @param convict Объект осужденного
     */
    void AddConvict(const Convict& convict);

    /**
     * @brief Зарегистрировать новое уголовное дело в архиве
     * @param year Год открытия / архивации дела
     * @param investigator Следователь, ведущий дело
     * @param convict Осужденный по делу
     * @param article Статья и характер преступления
     * @param description Краткое содержание дела
     * @return Константная ссылка на созданное дело
     */
    const CriminalCase& RegisterCase(const int year,
        const Investigator& investigator,
        const Convict& convict,
        const CrimeArticle& article,
        const std::string& description);

    /**
     * @brief Найти следователя по идентификатору
     * @param investigatorId Идентификатор следователя
     * @return Константная ссылка на найденного следователя
     */
    const Investigator& FindInvestigatorById(const std::string& investigatorId) const;

    /**
     * @brief Найти следователя по фамилии
     * @param surname Фамилия следователя
     * @return Константная ссылка на найденного следователя
     */
    const Investigator& FindInvestigatorBySurname(const std::string& surname) const;

    /**
     * @brief Найти осужденного по номеру паспорта
     * @param passportNumber Серия и номер паспорта
     * @return Константная ссылка на найденного осужденного
     */
    const Convict& FindConvictByPassport(const std::string& passportNumber) const;

    /**
     * @brief Найти дело по уникальному номеру
     * @param caseId Номер дела
     * @return Константная ссылка на найденное дело
     */
    const CriminalCase& FindCaseById(const int caseId) const;

    /**
     * @brief Найти дела по ФИО осужденного
     * @param fullName ФИО или фрагмент ФИО осужденного
     * @return Вектор найденных дел
     */
    std::vector<CriminalCase> FindCasesByConvictFullName(const std::string& fullName) const;

    /**
     * @brief Найти дела, которые вел данный следователь
     * @param investigatorQuery ФИО, фамилия или ID следователя
     * @return Вектор найденных дел
     */
    std::vector<CriminalCase> FindCasesByInvestigator(const std::string& investigatorQuery) const;

    /**
     * @brief Найти дела по ключевому слову в содержании
     * @param keyword Ключевое слово или фраза из содержания дела
     * @return Вектор найденных дел
     */
    std::vector<CriminalCase> FindCasesByContent(const std::string& keyword) const;

    /**
     * @brief Найти дела по статье или характеру преступления
     * @param articleOrCategory Номер статьи, название или характер преступления
     * @return Вектор найденных дел
     */
    std::vector<CriminalCase> FindCasesByArticle(const std::string& articleOrCategory) const;

    /**
     * @brief Задание 1: Получить список дел по ФИО осужденного
     * @param fullName ФИО осужденного
     * @return Отформатированная строка со списком дел
     */
    std::string GetCasesByConvictInfo(const std::string& fullName) const;

    /**
     * @brief Задание 2: Получить список дел, которые вел данный следователь
     * @param investigatorQuery ФИО, фамилия или ID следователя
     * @return Отформатированная строка со списком дел
     */
    std::string GetCasesByInvestigatorInfo(const std::string& investigatorQuery) const;

    /**
     * @brief Задание 3: Получить список дел по содержанию
     * @param keyword Ключевое слово для поиска по содержанию
     * @return Отформатированная строка со списком дел
     */
    std::string GetCasesByContentInfo(const std::string& keyword) const;

    /**
     * @brief Задание 4: Получить список дел по статье или характеру преступления
     * @param articleOrCategory Статья или характер преступления
     * @return Отформатированная строка со списком дел
     */
    std::string GetCasesByArticleInfo(const std::string& articleOrCategory) const;

    /**
     * @brief Получить список всех следователей
     * @return Константная ссылка на вектор следователей
     */
    const std::vector<Investigator>& GetInvestigators() const;

    /**
     * @brief Получить список всех осужденных
     * @return Константная ссылка на вектор осужденных
     */
    const std::vector<Convict>& GetConvicts() const;

    /**
     * @brief Получить список всех дел
     * @return Константная ссылка на вектор дел
     */
    const std::vector<CriminalCase>& GetCases() const;

    /**
     * @brief Получить количество следователей в архиве
     * @return Число следователей
     */
    size_t GetInvestigatorCount() const;

    /**
     * @brief Получить количество осужденных в архиве
     * @return Число осужденных
     */
    size_t GetConvictCount() const;

    /**
     * @brief Получить количество уголовных дел в архиве
     * @return Число дел
     */
    size_t GetCaseCount() const;
};
