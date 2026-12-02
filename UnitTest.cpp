#include "CppUnitTest.h"

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <type_traits>

#include "Person.h"
#include "CrimeArticle.h"
#include "Investigator.h"
#include "Convict.h"
#include "CriminalCase.h"
#include "CriminalArchive.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
    void AssertArticlesEqual(const CrimeArticle& expected, const CrimeArticle& actual)
    {
        Assert::AreEqual(0, expected.GetArticleNumber().compare(actual.GetArticleNumber()));
        Assert::AreEqual(0, expected.GetTitle().compare(actual.GetTitle()));
        Assert::AreEqual(0, expected.GetCrimeCategory().compare(actual.GetCrimeCategory()));
    }

    void AssertInvestigatorsEqual(const Investigator& expected, const Investigator& actual)
    {
        Assert::AreEqual(0, expected.GetSurname().compare(actual.GetSurname()));
        Assert::AreEqual(0, expected.GetName().compare(actual.GetName()));
        Assert::AreEqual(0, expected.GetPatronymic().compare(actual.GetPatronymic()));
        Assert::AreEqual(0, expected.GetId().compare(actual.GetId()));
        Assert::AreEqual(0, expected.GetRank().compare(actual.GetRank()));
        Assert::AreEqual(0, expected.GetDepartment().compare(actual.GetDepartment()));
        Assert::AreEqual(expected.GetServiceYears(), actual.GetServiceYears());
    }

    void AssertConvictsEqual(const Convict& expected, const Convict& actual)
    {
        Assert::AreEqual(0, expected.GetSurname().compare(actual.GetSurname()));
        Assert::AreEqual(0, expected.GetName().compare(actual.GetName()));
        Assert::AreEqual(0, expected.GetPatronymic().compare(actual.GetPatronymic()));
        Assert::AreEqual(0, expected.GetId().compare(actual.GetId()));
        Assert::AreEqual(0, expected.GetBirthDate().compare(actual.GetBirthDate()));
        Assert::AreEqual(0, expected.GetPassportNumber().compare(actual.GetPassportNumber()));
        Assert::AreEqual(0, expected.GetSentence().compare(actual.GetSentence()));
    }

    void AssertCasesEqual(const CriminalCase& expected, const CriminalCase& actual)
    {
        Assert::AreEqual(expected.GetId(), actual.GetId());
        Assert::AreEqual(expected.GetYear(), actual.GetYear());
        AssertInvestigatorsEqual(expected.GetInvestigator(), actual.GetInvestigator());
        AssertConvictsEqual(expected.GetConvict(), actual.GetConvict());
        AssertArticlesEqual(expected.GetArticle(), actual.GetArticle());
        Assert::AreEqual(0, expected.GetDescription().compare(actual.GetDescription()));
    }
}

namespace Tests
{
    TEST_CLASS(PersonTests)
    {
    public:
        TEST_METHOD(AbstractBaseClass_Test)
        {
            Assert::IsTrue(std::is_abstract<Person>::value);
        }

        TEST_METHOD(BaseFieldsAndIdValidation_Test)
        {
            Investigator inv("Иванов", "Иван", "Иванович", "ID-1", "Майор", "УГРО", 5);
            Assert::AreEqual(0, inv.GetSurname().compare("Иванов"));
            Assert::AreEqual(0, inv.GetName().compare("Иван"));
            Assert::AreEqual(0, inv.GetPatronymic().compare("Иванович"));
            Assert::AreEqual(0, inv.GetId().compare("ID-1"));
            Assert::AreEqual(0, inv.GetFullName().compare("Иванов Иван Иванович"));

            Assert::ExpectException<std::invalid_argument>([]() {
                Investigator bad("Иванов", "Иван", "Иванович", "", "Майор", "УГРО", 5);
                });

            Assert::ExpectException<std::invalid_argument>([]() {
                Convict bad("Петров", "Петр", "Петрович", "   ", "01.01.1990", "1234", "2 года");
                });

            Assert::ExpectException<std::invalid_argument>([&]() {
                inv.SetId("");
                });
        }
    };

    TEST_CLASS(CrimeArticleTests)
    {
    public:
        TEST_METHOD(ConstructorsAndGetters_Test)
        {
            CrimeArticle a1;
            Assert::IsTrue(a1.GetArticleNumber().empty());

            CrimeArticle a2("ст. 158 УК РФ", "Кража", "Имущественное");
            Assert::AreEqual(0, a2.GetArticleNumber().compare("ст. 158 УК РФ"));
            Assert::AreEqual(0, a2.GetTitle().compare("Кража"));
            Assert::AreEqual(0, a2.GetCrimeCategory().compare("Имущественное"));
            Assert::AreNotEqual(std::string::npos, a2.ToString().find("ст. 158 УК РФ"));
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            CrimeArticle a1("ст. 159 УК РФ", "Мошенничество", "Экономическое");

            CrimeArticle copy(a1);
            AssertArticlesEqual(a1, copy);

            CrimeArticle assigned;
            assigned = a1;
            AssertArticlesEqual(a1, assigned);

            CrimeArticle moved(std::move(copy));
            AssertArticlesEqual(a1, moved);

            CrimeArticle moveAssigned;
            moveAssigned = std::move(assigned);
            AssertArticlesEqual(a1, moveAssigned);
        }
    };

    TEST_CLASS(InvestigatorTests)
    {
    public:
        TEST_METHOD(InvestigatorAndPolymorphism_Test)
        {
            std::unique_ptr<Person> person = std::make_unique<Investigator>(
                "Соколов", "Алексей", "Петрович", "INV-1", "Майор", "УГРО", 10);

            Assert::AreNotEqual(std::string::npos, person->ToString().find("Майор"));
            Assert::AreNotEqual(std::string::npos, person->GetSummary().find("Соколов"));
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Investigator i1("Соколов", "А.", "П.", "INV-2", "Капитан", "Отдел 1", 7);

            Investigator copy(i1);
            AssertInvestigatorsEqual(i1, copy);

            Investigator assigned;
            assigned = i1;
            AssertInvestigatorsEqual(i1, assigned);

            Investigator moved(std::move(copy));
            AssertInvestigatorsEqual(i1, moved);

            Investigator moveAssigned;
            moveAssigned = std::move(assigned);
            AssertInvestigatorsEqual(i1, moveAssigned);
        }
    };

    TEST_CLASS(ConvictTests)
    {
    public:
        TEST_METHOD(ConvictAndPolymorphism_Test)
        {
            std::unique_ptr<Person> person = std::make_unique<Convict>(
                "Волков", "Дмитрий", "Сергеевич", "CNV-1", "14.03.1988", "4510 123456", "3 года");

            Assert::AreNotEqual(std::string::npos, person->ToString().find("4510 123456"));
            Assert::AreNotEqual(std::string::npos, person->GetSummary().find("Волков"));
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Convict c1("Волков", "Д.", "С.", "CNV-2", "01.01.1990", "1111 222222", "2 года");

            Convict copy(c1);
            AssertConvictsEqual(c1, copy);

            Convict assigned;
            assigned = c1;
            AssertConvictsEqual(c1, assigned);

            Convict moved(std::move(copy));
            AssertConvictsEqual(c1, moved);

            Convict moveAssigned;
            moveAssigned = std::move(assigned);
            AssertConvictsEqual(c1, moveAssigned);
        }
    };

    TEST_CLASS(CriminalCaseTests)
    {
    public:
        TEST_METHOD(CaseCreation_Test)
        {
            Investigator inv("Соколов", "Алексей", "Петрович", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "CNV-1", "14.03.1988", "4510 123456", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            CriminalCase c(101, 2023, inv, conv, art, "Кража имущества");
            Assert::AreEqual(101, c.GetId());
            Assert::AreEqual(2023, c.GetYear());
            Assert::AreEqual(0, c.GetDescription().compare("Кража имущества"));
            AssertInvestigatorsEqual(inv, c.GetInvestigator());
            AssertConvictsEqual(conv, c.GetConvict());
            AssertArticlesEqual(art, c.GetArticle());
            Assert::AreNotEqual(std::string::npos, c.ToString().find("Волков"));
            Assert::AreNotEqual(std::string::npos, c.GetSummary().find("ст. 158 УК РФ"));
        }

        TEST_METHOD(IdValidationAndUniqueness_Test)
        {
            Investigator inv("Соколов", "А.", "П.", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "CNV-1", "14.03.1988", "123", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase invalidCase(0, 2023, inv, conv, art, "Описание");
                });

            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase invalidCase(-10, 2023, inv, conv, art, "Описание");
                });

            CriminalCase c1(201, 2023, inv, conv, art, "Описание 1");
            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase duplicateCase(201, 2024, inv, conv, art, "Описание 2");
                });
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Investigator inv("Соколов", "А.", "П.", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "CNV-1", "14.03.1988", "123", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            CriminalCase c1(301, 2024, inv, conv, art, "Кража велосипеда");

            CriminalCase copy(c1);
            AssertCasesEqual(c1, copy);

            CriminalCase assigned;
            assigned = c1;
            AssertCasesEqual(c1, assigned);

            CriminalCase moved(std::move(copy));
            AssertCasesEqual(c1, moved);

            CriminalCase moveAssigned;
            moveAssigned = std::move(assigned);
            AssertCasesEqual(c1, moveAssigned);
        }
    };

    TEST_CLASS(CriminalArchiveTests)
    {
    public:
        TEST_METHOD(Task1_CasesByConvict_Test)
        {
            CriminalArchive archive("Архив УГРО", "Петровка, 38");
            Investigator inv("Соколов", "Алексей", "Петрович", "I1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C1", "14.03.1988", "4510 123456", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            archive.AddInvestigator(inv);
            archive.AddConvict(conv);
            archive.RegisterCase(2023, inv, conv, art, "Кража со склада");

            const std::string info = archive.GetCasesByConvictInfo("Волков Дмитрий Сергеевич");
            Assert::AreNotEqual(std::string::npos, info.find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, info.find("Кража со склада"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByConvictInfo("Несуществующий").find("не найдены"));
        }

        TEST_METHOD(Task2_CasesByInvestigator_Test)
        {
            CriminalArchive archive;
            Investigator inv("Морозова", "Елена", "Викторовна", "I2", "Подполковник", "Отдел 2", 15);
            Convict conv("Кузнецов", "Игорь", "Олегович", "C2", "22.11.1992", "4512 654321", "5 лет");
            CrimeArticle art("ст. 162 УК РФ", "Разбой", "Тяжкое");

            archive.AddInvestigator(inv);
            archive.AddConvict(conv);
            archive.RegisterCase(2024, inv, conv, art, "Нападение на инкассаторов");

            const std::string info = archive.GetCasesByInvestigatorInfo("Морозова");
            Assert::AreNotEqual(std::string::npos, info.find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, info.find("Морозова Елена Викторовна"));
        }

        TEST_METHOD(Task3_CasesByContent_Test)
        {
            CriminalArchive archive;
            Investigator inv("Соколов", "Алексей", "Петрович", "I3", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C3", "14.03.1988", "111", "3 года");
            CrimeArticle art("ст. 159 УК РФ", "Мошенничество", "Экономическое");

            archive.RegisterCase(2022, inv, conv, art, "Подделка документов при продаже квартиры");

            const std::string info = archive.GetCasesByContentInfo("квартиры");
            Assert::AreNotEqual(std::string::npos, info.find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, info.find("Подделка документов"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByContentInfo("автомобиль").find("не найдены"));
        }

        TEST_METHOD(Task4_CasesByArticle_Test)
        {
            CriminalArchive archive;
            Investigator inv("Соколов", "Алексей", "Петрович", "I4", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C4", "14.03.1988", "222", "4 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное преступление");

            archive.RegisterCase(2021, inv, conv, art, "Кража велосипеда");

            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("ст. 158 УК РФ").find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("Имущественное").find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("ст. 105 УК РФ").find("не найдены"));
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            CriminalArchive archive1("Исходный", "Адрес 1");
            Investigator inv("Соколов", "А.", "П.", "I5", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "C5", "01.01.1990", "333", "2 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            archive1.AddInvestigator(inv);
            archive1.AddConvict(conv);
            archive1.RegisterCase(2023, inv, conv, art, "Тестовое дело");

            CriminalArchive archive2(archive1);
            Assert::AreEqual(0, archive1.GetName().compare(archive2.GetName()));
            Assert::AreEqual(0, archive1.GetAddress().compare(archive2.GetAddress()));
            Assert::AreEqual(archive1.GetInvestigatorCount(), archive2.GetInvestigatorCount());
            Assert::AreEqual(archive1.GetConvictCount(), archive2.GetConvictCount());
            Assert::AreEqual(archive1.GetCaseCount(), archive2.GetCaseCount());

            CriminalArchive archive3;
            archive3 = archive1;
            Assert::AreEqual(0, archive1.GetName().compare(archive3.GetName()));
            Assert::AreEqual(archive1.GetCaseCount(), archive3.GetCaseCount());

            CriminalArchive archive4(std::move(archive2));
            Assert::AreEqual(static_cast<size_t>(1), archive4.GetCaseCount());

            CriminalArchive archive5;
            archive5 = std::move(archive3);
            Assert::AreEqual(static_cast<size_t>(1), archive5.GetCaseCount());
        }
    };
}
