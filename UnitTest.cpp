#include "CppUnitTest.h"

#include <vector>
#include <string>
#include <stdexcept>

#include "Person.h"
#include "CrimeArticle.h"
#include "Investigator.h"
#include "Convict.h"
#include "CriminalCase.h"
#include "CriminalArchive.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Tests
{
    TEST_CLASS(PersonTests)
    {
    public:
        TEST_METHOD(ConstructorsAndGetters_Test)
        {
            Person p1;
            Assert::IsTrue(p1.GetSurname().empty());
            Assert::IsFalse(p1.GetId().empty());

            Person p2("Иванов", "Иван", "Иванович", "ID-1");
            Assert::AreEqual(std::string("Иванов"), p2.GetSurname());
            Assert::AreEqual(std::string("Иван"), p2.GetName());
            Assert::AreEqual(std::string("Иванович"), p2.GetPatronymic());
            Assert::AreEqual(std::string("ID-1"), p2.GetId());
            Assert::AreEqual(std::string("Иванов Иван Иванович"), p2.GetFullName());

            p1.SetSurname("Петров");
            p1.SetName("Петр");
            p1.SetId("NEW-ID");
            Assert::AreEqual(std::string("Петров"), p1.GetSurname());
            Assert::AreEqual(std::string("Петр"), p1.GetName());
            Assert::AreEqual(std::string("NEW-ID"), p1.GetId());
        }

        TEST_METHOD(IdValidation_Test)
        {
            Assert::ExpectException<std::invalid_argument>([]() {
                Person p("Иванов", "Иван", "Иванович", "");
            });

            Assert::ExpectException<std::invalid_argument>([]() {
                Person p("Иванов", "Иван", "Иванович", "   ");
            });

            Person p;
            Assert::ExpectException<std::invalid_argument>([&]() {
                p.SetId("");
            });
        }

        TEST_METHOD(RuleOfFiveAndEquality_Test)
        {
            Person orig("Сидоров", "Сидор", "Сидорович", "ID-10");
            Person copy(orig);
            Assert::IsTrue(orig == copy);

            Person assigned;
            assigned = orig;
            Assert::IsTrue(orig == assigned);

            Person moved(std::move(copy));
            Assert::AreEqual(std::string("Сидоров"), moved.GetSurname());

            Person moveAssigned;
            moveAssigned = std::move(assigned);
            Assert::AreEqual(std::string("Сидоров"), moveAssigned.GetSurname());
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
            Assert::AreEqual(std::string("ст. 158 УК РФ"), a2.GetArticleNumber());
            Assert::AreEqual(std::string("Кража"), a2.GetTitle());
            Assert::AreEqual(std::string("Имущественное"), a2.GetCrimeCategory());
            Assert::IsTrue(a2.ToString().find("ст. 158 УК РФ") != std::string::npos);
        }

        TEST_METHOD(RuleOfFiveAndEquality_Test)
        {
            CrimeArticle a1("ст. 159 УК РФ", "Мошенничество", "Экономическое");
            CrimeArticle copy(a1);
            Assert::IsTrue(a1 == copy);

            CrimeArticle assigned;
            assigned = a1;
            Assert::IsTrue(a1 == assigned);

            CrimeArticle moved(std::move(copy));
            Assert::AreEqual(std::string("ст. 159 УК РФ"), moved.GetArticleNumber());

            CrimeArticle moveAssigned;
            moveAssigned = std::move(assigned);
            Assert::AreEqual(std::string("ст. 159 УК РФ"), moveAssigned.GetArticleNumber());
        }
    };

    TEST_CLASS(InvestigatorTests)
    {
    public:
        TEST_METHOD(InvestigatorAndPolymorphism_Test)
        {
            Investigator inv("Соколов", "Алексей", "Петрович", "INV-1", "Майор", "УГРО", 10);
            Assert::AreEqual(std::string("Майор"), inv.GetRank());
            Assert::AreEqual(std::string("УГРО"), inv.GetDepartment());
            Assert::AreEqual(10, inv.GetServiceYears());

            Person* person = &inv;
            Assert::IsTrue(person->ToString().find("Майор") != std::string::npos);
            Assert::IsTrue(inv.GetSummary().find("Соколов") != std::string::npos);
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Investigator i1("Соколов", "А.", "П.", "INV-2", "Капитан", "Отдел 1", 7);
            Investigator copy(i1);
            Assert::IsTrue(i1 == copy);

            Investigator assigned;
            assigned = i1;
            Assert::IsTrue(i1 == assigned);

            Investigator moved(std::move(copy));
            Assert::AreEqual(std::string("Капитан"), moved.GetRank());

            Investigator moveAssigned;
            moveAssigned = std::move(assigned);
            Assert::AreEqual(std::string("Капитан"), moveAssigned.GetRank());
        }
    };

    TEST_CLASS(ConvictTests)
    {
    public:
        TEST_METHOD(ConvictAndPolymorphism_Test)
        {
            Convict conv("Волков", "Дмитрий", "Сергеевич", "CNV-1", "14.03.1988", "4510 123456", "3 года");
            Assert::AreEqual(std::string("14.03.1988"), conv.GetBirthDate());
            Assert::AreEqual(std::string("4510 123456"), conv.GetPassportNumber());
            Assert::AreEqual(std::string("3 года"), conv.GetSentence());

            Person* person = &conv;
            Assert::IsTrue(person->ToString().find("4510 123456") != std::string::npos);
            Assert::IsTrue(conv.GetSummary().find("Волков") != std::string::npos);
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Convict c1("Волков", "Д.", "С.", "CNV-2", "01.01.1990", "1111 222222", "2 года");
            Convict copy(c1);
            Assert::IsTrue(c1 == copy);

            Convict assigned;
            assigned = c1;
            Assert::IsTrue(c1 == assigned);

            Convict moved(std::move(copy));
            Assert::AreEqual(std::string("1111 222222"), moved.GetPassportNumber());

            Convict moveAssigned;
            moveAssigned = std::move(assigned);
            Assert::AreEqual(std::string("1111 222222"), moveAssigned.GetPassportNumber());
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

            CriminalCase c(101, 2023, &inv, &conv, art, "Кража имущества");
            Assert::AreEqual(101, c.GetId());
            Assert::AreEqual(2023, c.GetYear());
            Assert::IsTrue(c.GetInvestigator() == &inv);
            Assert::IsTrue(c.GetConvict() == &conv);
            Assert::IsTrue(c.ToString().find("Волков") != std::string::npos);
            Assert::IsTrue(c.GetSummary().find("ст. 158 УК РФ") != std::string::npos);
        }

        TEST_METHOD(IdValidationAndUniqueness_Test)
        {
            Investigator inv("Соколов", "А.", "П.", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "CNV-1", "14.03.1988", "123", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase invalidCase(0, 2023, &inv, &conv, art, "Описание");
            });

            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase invalidCase(-10, 2023, &inv, &conv, art, "Описание");
            });

            CriminalCase c1(201, 2023, &inv, &conv, art, "Описание 1");
            Assert::ExpectException<std::invalid_argument>([&]() {
                CriminalCase duplicateCase(201, 2024, &inv, &conv, art, "Описание 2");
            });
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            Investigator inv("Соколов", "А.", "П.", "INV-1", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "CNV-1", "14.03.1988", "123", "3 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            CriminalCase c1(301, 2024, &inv, &conv, art, "Кража велосипеда");
            CriminalCase copy(c1);
            Assert::IsTrue(c1 == copy);

            CriminalCase assigned;
            assigned = c1;
            Assert::IsTrue(c1 == assigned);

            CriminalCase moved(std::move(copy));
            Assert::AreEqual(301, moved.GetId());

            CriminalCase moveAssigned;
            moveAssigned = std::move(assigned);
            Assert::AreEqual(301, moveAssigned.GetId());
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

            archive.AddInvestigator(&inv);
            archive.AddConvict(&conv);
            CriminalCase* c = archive.RegisterCase(2023, &inv, &conv, art, "Кража со склада");

            std::string info = archive.GetCasesByConvictInfo("Волков Дмитрий Сергеевич");
            Assert::IsTrue(info.find("Найдено дел: 1") != std::string::npos);
            Assert::IsTrue(info.find("Кража со склада") != std::string::npos);
            Assert::IsTrue(archive.GetCasesByConvictInfo("Несуществующий").find("не найдены") != std::string::npos);

            delete c;
        }

        TEST_METHOD(Task2_CasesByInvestigator_Test)
        {
            CriminalArchive archive;
            Investigator inv("Морозова", "Елена", "Викторовна", "I2", "Подполковник", "Отдел 2", 15);
            Convict conv("Кузнецов", "Игорь", "Олегович", "C2", "22.11.1992", "4512 654321", "5 лет");
            CrimeArticle art("ст. 162 УК РФ", "Разбой", "Тяжкое");

            archive.AddInvestigator(&inv);
            archive.AddConvict(&conv);
            CriminalCase* c = archive.RegisterCase(2024, &inv, &conv, art, "Нападение на инкассаторов");

            std::string info = archive.GetCasesByInvestigatorInfo("Морозова");
            Assert::IsTrue(info.find("Найдено дел: 1") != std::string::npos);
            Assert::IsTrue(info.find("Морозова Елена Викторовна") != std::string::npos);

            delete c;
        }

        TEST_METHOD(Task3_CasesByContent_Test)
        {
            CriminalArchive archive;
            Investigator inv("Соколов", "Алексей", "Петрович", "I3", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C3", "14.03.1988", "111", "3 года");
            CrimeArticle art("ст. 159 УК РФ", "Мошенничество", "Экономическое");

            CriminalCase* c = archive.RegisterCase(2022, &inv, &conv, art, "Подделка документов при продаже квартиры");

            std::string info = archive.GetCasesByContentInfo("квартиры");
            Assert::IsTrue(info.find("Найдено дел: 1") != std::string::npos);
            Assert::IsTrue(info.find("Подделка документов") != std::string::npos);
            Assert::IsTrue(archive.GetCasesByContentInfo("автомобиль").find("не найдены") != std::string::npos);

            delete c;
        }

        TEST_METHOD(Task4_CasesByArticle_Test)
        {
            CriminalArchive archive;
            Investigator inv("Соколов", "Алексей", "Петрович", "I4", "Майор", "УГРО", 10);
            Convict conv("Волков", "Дмитрий", "Сергеевич", "C4", "14.03.1988", "222", "4 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное преступление");

            CriminalCase* c = archive.RegisterCase(2021, &inv, &conv, art, "Кража велосипеда");

            Assert::IsTrue(archive.GetCasesByArticleInfo("ст. 158 УК РФ").find("Найдено дел: 1") != std::string::npos);
            Assert::IsTrue(archive.GetCasesByArticleInfo("Имущественное").find("Найдено дел: 1") != std::string::npos);
            Assert::IsTrue(archive.GetCasesByArticleInfo("ст. 105 УК РФ").find("не найдены") != std::string::npos);

            delete c;
        }

        TEST_METHOD(RuleOfFive_Test)
        {
            CriminalArchive archive1("Исходный", "Адрес 1");
            Investigator inv("Соколов", "А.", "П.", "I5", "Майор", "УГРО", 10);
            Convict conv("Волков", "Д.", "С.", "C5", "01.01.1990", "333", "2 года");
            CrimeArticle art("ст. 158 УК РФ", "Кража", "Имущественное");

            archive1.AddInvestigator(&inv);
            archive1.AddConvict(&conv);
            CriminalCase* c = archive1.RegisterCase(2023, &inv, &conv, art, "Тестовое дело");

            CriminalArchive archive2(archive1);
            Assert::AreEqual(archive1.GetInvestigatorCount(), archive2.GetInvestigatorCount());
            Assert::AreEqual(archive1.GetConvictCount(), archive2.GetConvictCount());
            Assert::AreEqual(archive1.GetCaseCount(), archive2.GetCaseCount());

            CriminalArchive archive3;
            archive3 = archive1;
            Assert::AreEqual(archive1.GetCaseCount(), archive3.GetCaseCount());

            CriminalArchive archive4(std::move(archive2));
            Assert::AreEqual(static_cast<size_t>(1), archive4.GetCaseCount());

            CriminalArchive archive5;
            archive5 = std::move(archive3);
            Assert::AreEqual(static_cast<size_t>(1), archive5.GetCaseCount());

            delete c;
        }
    };
}
