#include <iostream>
#include <vector>
#include <memory>
#include <windows.h>

#include "Person.h"
#include "CrimeArticle.h"
#include "Investigator.h"
#include "Convict.h"
#include "CriminalCase.h"
#include "CriminalArchive.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Создание объектов наследников абстрактного базового класса Person
    Investigator inv1("Соколов", "Алексей", "Петрович", "INV-101", "Майор полиции", "Отдел по борьбе с хищениями", 12);
    Investigator inv2("Морозова", "Елена", "Викторовна", "INV-102", "Подполковник полиции", "Отдел по особо тяжким делам", 15);

    Convict conv1("Волков", "Дмитрий", "Сергеевич", "CNV-201", "14.03.1988", "4510 123456", "3 года лишения свободы");
    Convict conv2("Кузнецов", "Игорь", "Олегович", "CNV-202", "22.11.1992", "4512 654321", "5 лет лишения свободы");

    // Демонстрация полиморфизма через коллекцию умных указателей на базовый тип Person
    std::vector<std::unique_ptr<Person>> people;
    people.push_back(std::make_unique<Investigator>(inv1));
    people.push_back(std::make_unique<Investigator>(inv2));
    people.push_back(std::make_unique<Convict>(conv1));
    people.push_back(std::make_unique<Convict>(conv2));

    std::cout << "=== Обход коллекции объектов базового типа Person ===\n";
    for (const auto& person : people)
    {
        std::cout << person->ToString() << "\n";
    }
    std::cout << "\n";

    // Наполнение архива уголовного розыска
    CriminalArchive archive("Архив УГРО № 1", "ул. Петровка, 38");
    archive.AddInvestigator(inv1);
    archive.AddInvestigator(inv2);
    archive.AddConvict(conv1);
    archive.AddConvict(conv2);

    CrimeArticle artTheft("ст. 158 УК РФ", "Кража", "Имущественное преступление");
    CrimeArticle artFraud("ст. 159 УК РФ", "Мошенничество", "Экономическое преступление");
    CrimeArticle artRobbery("ст. 162 УК РФ", "Разбой", "Тяжкое преступление против собственности");

    archive.RegisterCase(2022, inv1, conv1, artTheft, "Кража автомобиля со стоянки в ночное время.");
    archive.RegisterCase(2023, inv1, conv2, artFraud, "Мошенничество с банковскими переводами.");
    archive.RegisterCase(2024, inv2, conv1, artRobbery, "Вооруженное нападение на ювелирный салон.");

    std::cout << archive.GetCasesByConvictInfo("Волков Дмитрий Сергеевич") << "\n";
    std::cout << archive.GetCasesByInvestigatorInfo("Соколов") << "\n";
    std::cout << archive.GetCasesByContentInfo("автомобиля") << "\n";
    std::cout << archive.GetCasesByArticleInfo("ст. 158 УК РФ") << "\n";
    std::cout << archive.GetCasesByArticleInfo("Экономическое преступление") << "\n";

    return 0;
}
