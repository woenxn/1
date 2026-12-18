#include "CrimeArticle.h"
#include <utility>

CrimeArticle::CrimeArticle()
    : articleNumber(""), title(""), crimeCategory("")
{
}

CrimeArticle::CrimeArticle(const std::string& articleNumber, const std::string& title,
                           const std::string& crimeCategory)
    : articleNumber(articleNumber), title(title), crimeCategory(crimeCategory)
{
}

CrimeArticle::CrimeArticle(const CrimeArticle& other)
    : articleNumber(other.articleNumber),
      title(other.title),
      crimeCategory(other.crimeCategory)
{
}

CrimeArticle& CrimeArticle::operator=(const CrimeArticle& other)
{
    if (this != &other)
    {
        articleNumber = other.articleNumber;
        title = other.title;
        crimeCategory = other.crimeCategory;
    }
    return *this;
}

CrimeArticle::CrimeArticle(CrimeArticle&& other) noexcept
    : articleNumber(std::move(other.articleNumber)),
      title(std::move(other.title)),
      crimeCategory(std::move(other.crimeCategory))
{
}

CrimeArticle& CrimeArticle::operator=(CrimeArticle&& other) noexcept
{
    if (this != &other)
    {
        articleNumber = std::move(other.articleNumber);
        title = std::move(other.title);
        crimeCategory = std::move(other.crimeCategory);
    }
    return *this;
}

const std::string& CrimeArticle::GetArticleNumber() const
{
    return articleNumber;
}

void CrimeArticle::SetArticleNumber(const std::string& number)
{
    articleNumber = number;
}

const std::string& CrimeArticle::GetTitle() const
{
    return title;
}

void CrimeArticle::SetTitle(const std::string& newTitle)
{
    title = newTitle;
}

const std::string& CrimeArticle::GetCrimeCategory() const
{
    return crimeCategory;
}

void CrimeArticle::SetCrimeCategory(const std::string& category)
{
    crimeCategory = category;
}

std::string CrimeArticle::ToString() const
{
    std::string res = "Статья: " + (articleNumber.empty() ? "не указана" : articleNumber);
    if (!title.empty())
    {
        res += " (" + title + ")";
    }
    res += " | Характер: " + (crimeCategory.empty() ? "не указан" : crimeCategory);
    return res;
}

bool CrimeArticle::operator==(const CrimeArticle& other) const
{
    return articleNumber == other.articleNumber &&
           title == other.title &&
           crimeCategory == other.crimeCategory;
}

bool CrimeArticle::operator!=(const CrimeArticle& other) const
{
    return !(*this == other);
}
