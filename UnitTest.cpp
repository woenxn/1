#include "CppUnitTest.h"

#include <vector>
#include <string>
#include <stdexcept>
#include <utility>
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
        /**
         * @brief Проверка, что Person является абстрактным классом, оператор копирования запрещен, а базовые методы работают через наследников
         */
        TEST_METHOD(AbstractBaseAndGetters_Test)
        {
            Assert::IsTrue(std::is_abstract<Person>::value);
            Assert::IsFalse(std::is_copy_assignable<Person>::value);

            Convict c1;
            Assert::IsTrue(c1.GetSurname().empty());
            Assert::IsFalse(c1.GetId().empty());

            Investigator inv("Иванов", "Иван", "Иванович", "ID-1", "Майор", "УГРО", 5);
            Person& personRef = inv;

            Assert::AreEqual(0, personRef.GetSurname().compare("Иванов"));
            Assert::AreEqual(0, personRef.GetName().compare("Иван"));
            Assert::AreEqual(0, personRef.GetPatronymic().compare("Иванович"));
            Assert::AreEqual(0, personRef.GetId().compare("ID-1"));
            Assert::AreEqual(0, personRef.GetFullName().compare("Иванов Иван Иванович"));

            personRef.SetSurname("Петров");
            personRef.SetName("Петр");
            personRef.SetId("NEW-ID");
            Assert::AreEqual(0, personRef.GetSurname().compare("Петров"));
            Assert::AreEqual(0, personRef.GetName().compare("Петр"));
            Assert::AreEqual(0, personRef.GetId().compare("NEW-ID"));
        }

        /**
         * @brief Проверка валидации ID (идентификатор не может быть пустым)
         */
        TEST_METHOD(IdValidation_Test)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Investigator bad("Иванов", "Иван", "Иванович", "", "Майор", "УГРО", 5);
                });

            Assert::ExpectException<std::invalid_argument>([]() {
                Convict bad("Петров", "Петр", "Петрович", "   ", "01.01.1990", "1234", "2 года");
                });

            Convict c;
            Person& personRef = c;
            Assert::ExpectException<std::invalid_argument>([&]() {
                personRef.SetId("");
                });
        }
    };

    TEST_CLASS(CrimeArticleTests)
    {
    public:
        /**
         * @brief Проверка конструкторов, геттеров и строкового представления CrimeArticle
         */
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

        /**
         * @brief Проверка правила пяти для CrimeArticle
         */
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
        /**
         * @brief Проверка создания следователя, наследования и полиморфизма через ссылку базового класса
         */
        TEST_METHOD(InvestigatorAndPolymorphism_Test)
        {
            Investigator inv("Соколов", "Алексей", "Петрович", "INV-1", "Майор", "УГРО", 10);
            Assert::AreEqual(0, inv.GetRank().compare("Майор"));
            Assert::AreEqual(0, inv.GetDepartment().compare("УГРО"));
            Assert::AreEqual(10, inv.GetServiceYears());

            Person& person = inv;
            Assert::AreNotEqual(std::string::npos, person.ToString().find("Майор"));
            Assert::AreNotEqual(std::string::npos, person.GetSummary().find("Соколов"));
        }

        /**
         * @brief Проверка копирования, перемещения и запрета оператора копирования для Investigator
         */
        TEST_METHOD(RuleOfFive_Test)
        {
            Investigator i1("Соколов", "А.", "П.", "INV-2", "Капитан", "Отдел 1", 7);

            Investigator copy(i1);
            AssertInvestigatorsEqual(i1, copy);

            Assert::IsFalse(std::is_copy_assignable<Investigator>::value);

            Investigator moved(std::move(copy));
            AssertInvestigatorsEqual(i1, moved);

            Investigator moveAssigned;
            moveAssigned = std::move(moved);
            AssertInvestigatorsEqual(i1, moveAssigned);
        }
    };

    TEST_CLASS(ConvictTests)
    {
    public:
        /**
         * @brief Проверка создания осужденного, наследования и полиморфизма через ссылку базового класса
         */
        TEST_METHOD(ConvictAndPolymorphism_Test)
        {
            Convict conv("Волков", "Дмитрий", "Сергеевич", "CNV-1", "14.03.1988", "4510 123456", "3 года");
            Assert::AreEqual(0, conv.GetBirthDate().compare("14.03.1988"));
            Assert::AreEqual(0, conv.GetPassportNumber().compare("4510 123456"));
            Assert::AreEqual(0, conv.GetSentence().compare("3 года"));

            Person& person = conv;
            Assert::AreNotEqual(std::string::npos, person.ToString().find("4510 123456"));
            Assert::AreNotEqual(std::string::npos, person.GetSummary().find("Волков"));
        }

        /**
         * @brief Проверка копирования, перемещения и запрета оператора копирования для Convict
         */
        TEST_METHOD(RuleOfFive_Test)
        {
            Convict c1("Волков", "Д.", "С.", "CNV-2", "01.01.1990", "1111 222222", "2 года");

            Convict copy(c1);
            AssertConvictsEqual(c1, copy);

            Assert::IsFalse(std::is_copy_assignable<Convict>::value);

            Convict moved(std::move(copy));
            AssertConvictsEqual(c1, moved);

            Convict moveAssigned;
            moveAssigned = std::move(moved);
            AssertConvictsEqual(c1, moveAssigned);
        }
    };

    TEST_CLASS(CriminalCaseTests)
    {
    public:
        /**
         * @brief Проверка создания дела, геттеров и строкового представления
         */
        TEST_METHOD(CaseCreation_Test)
        {
            CriminalCase::ResetRegistry();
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

        /**
         * @brief Проверка валидации номера дела и отсутствия дубликатов
         */
        TEST_METHOD(IdValidationAndUniqueness_Test)
        {
            CriminalCase::ResetRegistry();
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

        /**
         * @brief Проверка копирования, перемещения и запрета оператора копирования для CriminalCase
         */
        TEST_METHOD(RuleOfFive_Test)
        {
            CriminalCase::ResetRegistry();
            Investigator inv("Соколов", "А.", "П.", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "CNV-1", "14.03.1988", "123", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            CriminalCase c1(301, 2024, inv, conv, art, "Кража велосипеда");

            CriminalCase copy(c1);
            AssertCasesEqual(c1, copy);

            Assert::IsFalse(std::is_copy_assignable<CriminalCase>::value);

            CriminalCase moved(std::move(copy));
            AssertCasesEqual(c1, moved);

            CriminalCase moveAssigned;
            moveAssigned = std::move(moved);
            AssertCasesEqual(c1, moveAssigned);
        }
    };

    TEST_CLASS(CriminalArchiveTests)
    {
    public:
        /**
         * @brief Проверка добавления и поиска сущностей в архиве
         */
        TEST_METHOD(AddAndFind_Test)
        {
            CriminalCase::ResetRegistry();
            CriminalArchive archive("Архив УГРО № 1", "ул. Петровка, 38");
            Assert::AreEqual(0, archive.GetName().compare("Архив УГРО № 1"));

            Investigator inv("Соколов", "Алексей", "Петрович", "I1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C1", "14.03.1988", "4510 123456", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            archive.AddInvestigator(inv);
            archive.AddConvict(conv);
            const CriminalCase& created = archive.RegisterCase(2023, inv, conv, art, "Кража со склада");

            Assert::AreEqual(static_cast<size_t>(1), archive.GetInvestigatorCount());
            Assert::AreEqual(static_cast<size_t>(1), archive.GetConvictCount());
            Assert::AreEqual(static_cast<size_t>(1), archive.GetCaseCount());

            AssertInvestigatorsEqual(inv, archive.FindInvestigatorById("I1"));
            AssertInvestigatorsEqual(inv, archive.FindInvestigatorBySurname("Соколов"));
            AssertConvictsEqual(conv, archive.FindConvictByPassport("4510 123456"));
            AssertCasesEqual(created, archive.FindCaseById(created.GetId()));

            Assert::ExpectException<std::out_of_range>([&]() {
                (void)archive.FindCaseById(9999);
                });
        }

        /**
         * @brief Проверка Задания 1: список дел по ФИО осужденного
         */
        TEST_METHOD(Task1_CasesByConvict_Test)
        {
            CriminalCase::ResetRegistry();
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

        /**
         * @brief Проверка Задания 2: список дел, которые вел данный следователь
         */
        TEST_METHOD(Task2_CasesByInvestigator_Test)
        {
            CriminalCase::ResetRegistry();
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

        /**
         * @brief Проверка Задания 3: поиск дел по содержанию
         */
        TEST_METHOD(Task3_CasesByContent_Test)
        {
            CriminalCase::ResetRegistry();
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

        /**
         * @brief Проверка Задания 4: список дел по статье и характеру преступления
         */
        TEST_METHOD(Task4_CasesByArticle_Test)
        {
            CriminalCase::ResetRegistry();
            CriminalArchive archive;
            Investigator inv("Соколов", "Алексей", "Петрович", "I4", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C4", "14.03.1988", "222", "4 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное преступление");

            archive.RegisterCase(2021, inv, conv, art, "Кража велосипеда");

            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("ст. 158 УК РФ").find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("Имущественное").find("Найдено дел: 1"));
            Assert::AreNotEqual(std::string::npos, archive.GetCasesByArticleInfo("ст. 105 УК РФ").find("не найдены"));
        }

        /**
         * @brief Проверка правила пяти для CriminalArchive
         */
        TEST_METHOD(RuleOfFive_Test)
        {
            CriminalCase::ResetRegistry();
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
