#include <windows.h>
#include <iostream>
#include <vector>
#include <clocale>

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

    // 1. Создание объектов наследников базового класса Person
    Investigator inv1("Соколов", "Алексей", "Петрович", "INV-101", "Майор полиции", "Отдел по борьбе с хищениями", 12);
    Investigator inv2("Морозова", "Елена", "Викторовна", "INV-102", "Подполковник полиции", "Отдел по особо тяжким делам", 15);

    Convict conv1("Волков", "Дмитрий", "Сергеевич", "CNV-201", "14.03.1988", "4510 123456", "3 года лишения свободы");
    Convict conv2("Кузнецов", "Игорь", "Олегович", "CNV-202", "22.11.1992", "4512 654321", "5 лет лишения свободы");

    // 2. Демонстрация полиморфизма: коллекция указателей на базовый класс Person
    std::vector<Person*> people = { &inv1, &inv2, &conv1, &conv2 };

    std::cout << "=== Обход коллекции объектов базового типа Person ===\n";
    for (const Person* person : people)
    {
        if (person)
        {
            std::cout << person->ToString() << "\n";
        }
    }
    std::cout << "\n";

    // 3. Наполнение архива уголовного розыска
    CriminalArchive archive("Архив УГРО № 1", "ул. Петровка, 38");
    archive.AddInvestigator(&inv1);
    archive.AddInvestigator(&inv2);
    archive.AddConvict(&conv1);
    archive.AddConvict(&conv2);

    CrimeArticle artTheft("ст. 158 УК РФ", "Кража", "Имущественное преступление");
    CrimeArticle artFraud("ст. 159 УК РФ", "Мошенничество", "Экономическое преступление");
    CrimeArticle artRobbery("ст. 162 УК РФ", "Разбой", "Тяжкое преступление против собственности");

    archive.RegisterCase(2022, &inv1, &conv1, artTheft, "Кража автомобиля со стоянки в ночное время.");
    archive.RegisterCase(2023, &inv1, &conv2, artFraud, "Мошенничество с банковскими переводами.");
    archive.RegisterCase(2024, &inv2, &conv1, artRobbery, "Вооруженное нападение на ювелирный салон.");

    // 4. Выполнение всех 4 заданий варианта
    std::cout << archive.GetCasesByConvictInfo("Волков Дмитрий Сергеевич") << "\n";
    std::cout << archive.GetCasesByInvestigatorInfo("Соколов") << "\n";
    std::cout << archive.GetCasesByContentInfo("автомобиля") << "\n";
    std::cout << archive.GetCasesByArticleInfo("ст. 158 УК РФ") << "\n";
    std::cout << archive.GetCasesByArticleInfo("Экономическое преступление") << "\n";

    // Освобождение памяти дел, созданных через RegisterCase
    for (CriminalCase* c : archive.GetCases())
    {
        delete c;
    }

    return 0;
}
