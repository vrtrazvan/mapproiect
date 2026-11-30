// Wires the HTTP routes of the common contract.
// Add the routes required by your assigned theme below.

#include <chrono>
#include <iostream>

#include <httplib.h>

#include "app.hpp"

int main() {
    using namespace map_project;

    const auto started_at = std::chrono::steady_clock::now();
    Store store;
    httplib::Server server;

    server.Get("/health", [&](const httplib::Request&, httplib::Response& response) {
        response.set_content(HealthBody(started_at).dump(), "application/json; charset=utf-8");
    });

    server.Get("/version", [](const httplib::Request&, httplib::Response& response) {
        response.set_content(VersionBody().dump(), "application/json; charset=utf-8");
    });

    server.Post("/reset", [&](const httplib::Request&, httplib::Response& response) {
        store.Reset();
        response.status = 204;
    });

    server.Get("/", [](const httplib::Request&, httplib::Response& response) {
        response.set_content(HomePage(), "text/html; charset=utf-8");
    });


// Adaugare contact
server.Post("/contacts", [&](const httplib::Request& request,
                             httplib::Response& response) {
    auto body = nlohmann::json::parse(request.body, nullptr, false);

    if (!body.is_object() ||
        !body.contains("name") ||
        !body.contains("phone") ||
        !body.contains("email") ||
        !body["name"].is_string() ||
        !body["phone"].is_string() ||
        !body["email"].is_string()) {

        response.status = 400;
        response.set_content(
            ErrorBody("invalid_input", "Name, phone and email are required").dump(),
            "application/json");
        return;
    }

    std::string name = body["name"];
    std::string phone = body["phone"];
    std::string email = body["email"];

    if (name.empty() || phone.empty() || email.empty()) {
        response.status = 400;
        response.set_content(
            ErrorBody("invalid_input", "Fields cannot be empty").dump(),
            "application/json");
        return;
    }

    Contact contact = store.AddContact(name, phone, email);

    nlohmann::json result = {
        {"id", contact.id},
        {"name", contact.name},
        {"phone", contact.phone},
        {"email", contact.email}
    };

    response.status = 201;
    response.set_content(result.dump(), "application/json");
});

// Listare si cautare contacte
server.Get("/contacts", [&](const httplib::Request& request,
                            httplib::Response& response) {
    std::vector<Contact> contacts;

    if (request.has_param("q")) {
        contacts = store.SearchContacts(request.get_param_value("q"));
    } else {
        contacts = store.GetContacts();
    }

    nlohmann::json result = nlohmann::json::array();

    for (const auto& contact : contacts) {
        result.push_back({
            {"id", contact.id},
            {"name", contact.name},
            {"phone", contact.phone},
            {"email", contact.email}
        });
    }

    response.set_content(result.dump(), "application/json");
});

// Stergere contact
server.Delete(R"(/contacts/(\d+))",
    [&](const httplib::Request& request,
        httplib::Response& response) {

        int id;

        try {
            id = std::stoi(request.matches[1].str());
        } catch (const std::exception&) {
            response.status = 400;
            response.set_content(
                ErrorBody("invalid_id", "Invalid contact ID").dump(),
                "application/json");
            return;
        }

        if (store.DeleteContact(id)) {
            response.status = 204;
        } else {
            response.status = 404;
            response.set_content(
                ErrorBody("not_found", "Contact not found").dump(),
                "application/json");
        }
    });



    server.set_error_handler([](const httplib::Request&, httplib::Response& response) {
        if (response.status == 404 && response.body.empty()) {
            response.set_content(ErrorBody("not_found", "route does not exist").dump(),
                                 "application/json; charset=utf-8");
        }
    });

    std::cout << kAppName << " " << kAppVersion << " starting on port 8080" << std::endl;
    if (!server.listen("0.0.0.0", 8080)) {
        std::cerr << "failed to bind port 8080" << std::endl;
        return 1;
    }
    return 0;
}
