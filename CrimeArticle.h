#pragma once

#include <string>

/**
 * @brief Класс для представления статьи и характера преступления
 */
class CrimeArticle
{
private:
    /**
     * @brief Номер статьи уголовного кодекса
     */
    std::string articleNumber;

    /**
     * @brief Название статьи преступления
     */
    std::string title;

    /**
     * @brief Характер (категория) преступления
     */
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

    /**
     * @brief Конструктор копирования
     * @param other Копируемый объект
     */
    CrimeArticle(const CrimeArticle& other);

    /**
     * @brief Оператор присваивания копированием
     * @param other Присваиваемый объект
     * @return Ссылка на текущий объект
     */
    CrimeArticle& operator=(const CrimeArticle& other);

    /**
     * @brief Конструктор перемещения
     * @param other Перемещаемый объект
     */
    CrimeArticle(CrimeArticle&& other) noexcept;

    /**
     * @brief Оператор присваивания перемещением
     * @param other Перемещаемый объект
     * @return Ссылка на текущий объект
     */
    CrimeArticle& operator=(CrimeArticle&& other) noexcept;

    /**
     * @brief Получить номер статьи преступления
     * @return Константная ссылка на номер статьи
     */
    const std::string& GetArticleNumber() const;

    /**
     * @brief Установить номер статьи преступления
     * @param number Новый номер статьи
     */
    void SetArticleNumber(const std::string& number);

    /**
     * @brief Получить название статьи преступления
     * @return Константная ссылка на название статьи
     */
    const std::string& GetTitle() const;

    /**
     * @brief Установить название статьи преступления
     * @param newTitle Новое название статьи
     */
    void SetTitle(const std::string& newTitle);

    /**
     * @brief Получить характер (категорию) преступления
     * @return Константная ссылка на характер преступления
     */
    const std::string& GetCrimeCategory() const;

    /**
     * @brief Установить характер (категорию) преступления
     * @param category Новый характер преступления
     */
    void SetCrimeCategory(const std::string& category);

    /**
     * @brief Строковое представление статьи преступления
     * @return Строка с описанием статьи и характера преступления
     */
    std::string ToString() const;

    /**
     * @brief Оператор проверки равенства статей преступления
     * @param other Статья для сравнения
     * @return true, если статьи равны, иначе false
     */
    bool operator==(const CrimeArticle& other) const;

    /**
     * @brief Оператор проверки неравенства статей преступления
     * @param other Статья для сравнения
     * @return true, если статьи не равны, иначе false
     */
    bool operator!=(const CrimeArticle& other) const;
};
