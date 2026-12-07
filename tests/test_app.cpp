#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <chrono>

#include "app.hpp"

using namespace map_project;

TEST_CASE("health body reports ok and uptime") {
    const auto started_at = std::chrono::steady_clock::now();
    const auto body = HealthBody(started_at);

    CHECK(body["status"] == "ok");
    CHECK(body.contains("uptime_seconds"));
    CHECK(body["uptime_seconds"].get<long>() >= 0);
}

TEST_CASE("version body contains all required fields") {
    const auto body = VersionBody();

    CHECK(body["app"] == kAppName);
    CHECK(body["version"] == kAppVersion);
    CHECK(body.contains("commit"));
    CHECK(body.contains("built_at"));
}

TEST_CASE("env falls back when the variable is missing") {
    CHECK(Env("MAP_VARIABLE_THAT_DOES_NOT_EXIST", "fallback") == "fallback");
}

TEST_CASE("error body has the standard shape") {
    const auto body = ErrorBody("not_found", "route does not exist");

    CHECK(body["error"] == "not_found");
    CHECK(body["message"] == "route does not exist");
}

TEST_CASE("new store starts at one") {
    Store store;
    CHECK(store.NextId() == 1);
}

TEST_CASE("take next id increments") {
    Store store;

    CHECK(store.TakeNextId() == 1);
    CHECK(store.TakeNextId() == 2);
    CHECK(store.NextId() == 3);
}

TEST_CASE("reset returns to one") {
    Store store;
    store.TakeNextId();
    store.TakeNextId();

    store.Reset();

    CHECK(store.NextId() == 1);
}

TEST_CASE("home page mentions the application name") {
    CHECK(HomePage().find(kAppName) != std::string::npos);
}

TEST_CASE("Adding contacts assigns unique IDs") {
    Store store;

    auto first = store.AddContact(
        "Ion Popescu", "0712345678", "ion@example.com");

    auto second = store.AddContact(
        "Maria Ionescu", "0723456789", "maria@example.com");

    CHECK(first.id == 1);
    CHECK(second.id == 2);
    CHECK(first.name == "Ion Popescu");
    CHECK(first.phone == "0712345678");
    CHECK(first.email == "ion@example.com");
    CHECK(store.GetContacts().size() == 2);
}

TEST_CASE("Searching contacts") {
    Store store;

    store.AddContact(
        "Ion Popescu", "0712345678", "ion@example.com");

    store.AddContact(
        "Maria Ionescu", "0723456789", "maria@example.com");

    CHECK(store.SearchContacts("Popescu").size() == 1);
    CHECK(store.SearchContacts("0723").empty());
CHECK(store.SearchContacts("maria@example.com").empty());
    CHECK(store.SearchContacts("Andrei").empty());
    CHECK(store.SearchContacts("").size() == 2);
}

TEST_CASE("Deleting contacts") {
    Store store;

    auto contact = store.AddContact(
        "Ion Popescu", "0712345678", "ion@example.com");

    CHECK(store.DeleteContact(contact.id));
    CHECK(store.GetContacts().empty());
    CHECK_FALSE(store.DeleteContact(contact.id));
}

TEST_CASE("Reset clears contacts and resets IDs") {
    Store store;

    store.AddContact(
        "Ion Popescu", "0712345678", "ion@example.com");

    store.Reset();

    CHECK(store.GetContacts().empty());

    auto contact = store.AddContact(
        "Maria Ionescu", "0723456789", "maria@example.com");

    CHECK(contact.id == 1);
}

TEST_CASE("Contact name validation") {
    CHECK(IsValidName("Ion Popescu"));
    CHECK(IsValidName("A"));
    CHECK(IsValidName(std::string(50, 'A')));
    CHECK_FALSE(IsValidName(""));
    CHECK_FALSE(IsValidName(std::string(51, 'A')));
}

TEST_CASE("Contact email validation") {
    CHECK(IsValidEmail("ion@example.com"));
    CHECK(IsValidEmail("Ion@Example.COM"));
    CHECK_FALSE(IsValidEmail(""));
    CHECK_FALSE(IsValidEmail("ionexample.com"));
    CHECK_FALSE(IsValidEmail("@example.com"));
    CHECK_FALSE(IsValidEmail("ion@@example.com"));
    CHECK_FALSE(IsValidEmail("ion@example"));
}

TEST_CASE("Contact phone validation") {
    CHECK(IsValidPhone("0712345678"));
    CHECK(IsValidPhone("+0712345678"));
    CHECK_FALSE(IsValidPhone(""));
    CHECK_FALSE(IsValidPhone("071234567"));
    CHECK_FALSE(IsValidPhone("07123456789"));
    CHECK_FALSE(IsValidPhone("071234abcd"));
}

TEST_CASE("Contact category validation") {
    CHECK(IsValidCategory("family"));
    CHECK(IsValidCategory("friends"));
    CHECK(IsValidCategory("work"));
    CHECK(IsValidCategory("other"));
    CHECK_FALSE(IsValidCategory(""));
    CHECK_FALSE(IsValidCategory("unknown"));
    CHECK_FALSE(IsValidCategory("WORK"));
}

TEST_CASE("Duplicate emails are rejected") {
    Store store;

    auto first = store.AddContact(
        "Ion Popescu", "0712345678",
        "ion@example.com", "friends");

    auto duplicate = store.AddContact(
        "Maria Ionescu", "0723456789",
        "ION@EXAMPLE.COM", "family");

    CHECK(first.id == 1);
    CHECK(duplicate.id == 0);
    CHECK(store.GetContacts().size() == 1);
    CHECK(store.NextId() == 2);
}

TEST_CASE("Contacts are sorted by name and ID") {
    Store store;

    store.AddContact(
        "Maria", "0712345678",
        "maria@example.com", "family");

    store.AddContact(
        "Ana", "0723456789",
        "ana@example.com", "friends");

    store.AddContact(
        "Ana", "0734567890",
        "ana2@example.com", "work");

    auto contacts = store.GetContacts();

    REQUIRE(contacts.size() == 3);

    CHECK(contacts[0].name == "Ana");
    CHECK(contacts[0].id == 2);
    CHECK(contacts[1].name == "Ana");
    CHECK(contacts[1].id == 3);
    CHECK(contacts[2].name == "Maria");
    CHECK(contacts[2].id == 1);

    auto results = store.SearchContacts("a");

    REQUIRE(results.size() == 3);
    CHECK(results[0].id == 2);
    CHECK(results[1].id == 3);
    CHECK(results[2].id == 1);
}

TEST_CASE("Search and category filters work together") {
    Store store;

    store.AddContact(
        "Ana Popescu", "0712345678",
        "ana@example.com", "work");

    store.AddContact(
        "Ana Ionescu", "0723456789",
        "ana2@example.com", "family");

    store.AddContact(
        "Ion Popescu", "0734567890",
        "ion@example.com", "work");

    CHECK(store.SearchContacts("ANA").size() == 2);
    CHECK(store.SearchContacts("", "work").size() == 2);

    auto results = store.SearchContacts("ana", "work");

    REQUIRE(results.size() == 1);
    CHECK(results[0].name == "Ana Popescu");

    CHECK(store.SearchContacts("Maria").empty());
    CHECK(store.SearchContacts("0712345678").empty());
    CHECK(store.SearchContacts("ana@example.com").empty());
}