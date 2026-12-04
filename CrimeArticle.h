#pragma once

#include <string>

/**
 * @brief Класс для представления статьи и характера преступления
 */
class CrimeArticle
{
private:
    std::string articleNumber;
    std::string title;
    std::string crimeCategory;

public:
    /**
     * @brief Конструктор по умолчанию
     */
    CrimeArticle();

    /**
     * @brief Конструктор с параметрами
     * @param articleNumber Номер статьи (например, "ст. 158 УК РФ")
     * @param title Название статьи (например, "Кража")
     * @param crimeCategory Характер преступления (например, "Имущественное")
     */
    CrimeArticle(const std::string& articleNumber, const std::string& title,
                 const std::string& crimeCategory);

    /**
     * @brief Деструктор по умолчанию
     */
    ~CrimeArticle() = default;

    CrimeArticle(const CrimeArticle& other);
    CrimeArticle& operator=(const CrimeArticle& other);
    CrimeArticle(CrimeArticle&& other) noexcept;
    CrimeArticle& operator=(CrimeArticle&& other) noexcept;

    const std::string& GetArticleNumber() const;
    void SetArticleNumber(const std::string& number);

    const std::string& GetTitle() const;
    void SetTitle(const std::string& newTitle);

    const std::string& GetCrimeCategory() const;
    void SetCrimeCategory(const std::string& category);

    /**
     * @brief Строковое представление статьи преступления
     * @return Строка с описанием статьи и характера преступления
     */
    std::string ToString() const;

    bool operator==(const CrimeArticle& other) const;
    bool operator!=(const CrimeArticle& other) const;
};
