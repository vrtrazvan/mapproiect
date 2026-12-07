// Starter skeleton for the MAP project.
// Pure logic lives here so it can be unit tested without starting a server.
#pragma once

#include <chrono>
#include <cstdlib>
#include <mutex>
#include <string>
#include <vector>
#include <algorithm>

#include <nlohmann/json.hpp>

namespace map_project {

inline constexpr const char* kAppName = "map-project";
inline constexpr const char* kAppVersion = "0.1.0";

/// Reads an environment variable, falling back when it is missing or empty.
inline std::string Env(const char* key, const std::string& fallback) {
    const char* value = std::getenv(key);
    return (value == nullptr || *value == '\0') ? fallback : std::string(value);
}
struct Contact {
    int id;
    std::string name;
    std::string phone;
    std::string email;
    std::string category;
};
/// Holds the application data in memory.
/// Everything is lost when the container restarts. Add your theme's structures here.

inline bool IsValidName(const std::string& name) {
    return !name.empty() && name.size() <= 50;
}

inline bool IsValidEmail(const std::string& email) {
    auto at = email.find('@');

    if (at == std::string::npos || at == 0) {
        return false;
    }

    if (email.find('@', at + 1) != std::string::npos) {
        return false;
    }

    return email.find('.', at + 1) != std::string::npos;
}

inline bool IsValidPhone(const std::string& phone) {
    std::string digits = phone;

    if (!digits.empty() && digits[0] == '+') {
        digits.erase(0, 1);
    }

    if (digits.size() != 10) {
        return false;
    }

    for (char c : digits) {
        if (c < '0' || c > '9') {
            return false;
        }
    }

    return true;
}
inline bool IsValidCategory(const std::string& category) {
    return category == "family" ||
           category == "friends" ||
           category == "work" ||
           category == "other";
}

inline std::string NormalizeEmail(std::string email) {
    for (char& c : email) {
        if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 'a';
        }
    }

    return email;
}


class Store {
public:
    void Reset() {
        std::lock_guard<std::mutex> guard(mutex_);
        contacts_.clear();
        next_id_ = 1;
    }

    int NextId() {
        std::lock_guard<std::mutex> guard(mutex_);
        return next_id_;
    }

    int TakeNextId() {
        std::lock_guard<std::mutex> guard(mutex_);
        return next_id_++;
    }

Contact AddContact(const std::string& name,
                   const std::string& phone,
                   const std::string& email,
                   const std::string& category = "other") {
    std::lock_guard<std::mutex> guard(mutex_);

    for (const auto& existing : contacts_) {
        if (NormalizeEmail(existing.email) == NormalizeEmail(email)) {
            return Contact{0, "", "", "", ""};
        }
    }

    Contact contact{next_id_++, name, phone, email, category};
    contacts_.push_back(contact);
    return contact;
}

   std::vector<Contact> GetContacts() {
    std::lock_guard<std::mutex> guard(mutex_);

    auto results = contacts_;

    std::sort(results.begin(), results.end(),
        [](const Contact& a, const Contact& b) {
            if (a.name == b.name) {
                return a.id < b.id;
            }
            return a.name < b.name;
        });

    return results;
}

  std::vector<Contact> SearchContacts(
    const std::string& query,
    const std::string& category = "") {

    std::lock_guard<std::mutex> guard(mutex_);

    std::vector<Contact> results;

    for (const auto& contact : contacts_) {
        bool matchesName =
            NormalizeEmail(contact.name).find(
                NormalizeEmail(query)) != std::string::npos;

        bool matchesCategory =
            category.empty() || contact.category == category;

        if (matchesName && matchesCategory) {
            results.push_back(contact);
        }
    }

    std::sort(results.begin(), results.end(),
        [](const Contact& a, const Contact& b) {
            if (a.name == b.name) {
                return a.id < b.id;
            }
            return a.name < b.name;
        });

    return results;
}

    bool DeleteContact(int id) {
        std::lock_guard<std::mutex> guard(mutex_);

        auto it = std::find_if(
            contacts_.begin(), contacts_.end(),
            [id](const Contact& contact) {
                return contact.id == id;
            }
        );

        if (it == contacts_.end()) {
            return false;
        }

        contacts_.erase(it);
        return true;
    }

private:
    std::mutex mutex_;
    int next_id_ = 1;
    std::vector<Contact> contacts_;
};


/// Seconds since the process started.
inline long UptimeSeconds(std::chrono::steady_clock::time_point started_at) {
    const auto elapsed = std::chrono::steady_clock::now() - started_at;
    return std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();
}

inline nlohmann::json HealthBody(std::chrono::steady_clock::time_point started_at) {
    return {{"status", "ok"}, {"uptime_seconds", UptimeSeconds(started_at)}};
}

inline nlohmann::json VersionBody() {
    return {
        {"app", kAppName},
        {"version", kAppVersion},
        {"commit", Env("APP_COMMIT", "dev")},
        {"built_at", Env("APP_BUILT_AT", "unknown")},
    };
}

inline nlohmann::json ErrorBody(const std::string& code, const std::string& message) {
    return {{"error", code}, {"message", message}};
}


inline std::string HomePage() {
    return std::string(R"HTML(
<!DOCTYPE html>
<html lang="ro">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Agenda de contacte - map-project</title>
<style>
    body {
        font-family: Arial, sans-serif;
        background: #f0f4f8;
        margin: 0;
        padding: 30px;
        color: #243247;
    }

    .container {
        max-width: 1000px;
        margin: auto;
    }

    header {
        background: #2457a7;
        color: white;
        padding: 25px;
        border-radius: 12px;
        margin-bottom: 20px;
    }

    .card {
        background: white;
        padding: 20px;
        border-radius: 12px;
        margin-bottom: 20px;
        box-shadow: 0 2px 8px #00000012;
    }

    input {
        padding: 10px;
        margin: 5px;
        border: 1px solid #ccc;
        border-radius: 6px;
        font-size: 15px;
    }

    button {
        background: #2457a7;
        color: white;
        border: none;
        padding: 11px 18px;
        border-radius: 6px;
        cursor: pointer;
    }

    button:hover {
        opacity: 0.85;
    }

    .delete {
        background: #d64545;
    }

    table {
        width: 100%;
        border-collapse: collapse;
    }

    th, td {
        padding: 12px;
        text-align: left;
        border-bottom: 1px solid #ddd;
    }

    th {
        background: #e8eff8;
    }

    footer {
        text-align: center;
        color: #667085;
        font-size: 14px;
    }

    #message {
        min-height: 20px;
    }

    .table-wrapper {
        overflow-x: auto;
    }
</style>
</head>
<body>

<div class="container">

<header>
    <h1>Agenda de contacte</h1>
    <p>Proiect MAP - Tema 1</p>
    <p>Autor: Vîrtic Răzvan-Cosmin-Cristian, grupa 2.2</p>
</header>

<div class="card">
    <h2>Adaugă un contact</h2>

    <form id="contactForm">
        <input id="name" placeholder="Nume complet" required>
        <input id="phone" type="tel" placeholder="Telefon" required>
        <input id="email" type="email" placeholder="Email" required>
        <select id="category" required>
    <option value="">Alege categoria</option>
    <option value="family">Familie</option>
    <option value="friends">Prieteni</option>
    <option value="work">Serviciu</option>
    <option value="other">Altele</option>
</select>
        <button type="submit">Adaugă</button>
    </form>

    <p id="message" role="status"></p>
</div>

<div class="card">
    <h2>Lista de contacte</h2>

    <input id="search" placeholder="Caută un contact..."
           oninput="loadContacts()">
<select id="categoryFilter" onchange="loadContacts()">
    <option value="">Toate categoriile</option>
    <option value="family">Familie</option>
    <option value="friends">Prieteni</option>
    <option value="work">Serviciu</option>
    <option value="other">Altele</option>
</select>
    <p id="count"></p>

    <div class="table-wrapper">
        <table>
            <thead>
                <tr>
                    <th>ID</th>
                    <th>Nume</th>
                    <th>Telefon</th>
                    <th>Email</th>
                    <th>Categorie</th>
                    <th>Acțiuni</th>
                </tr>
            </thead>
            <tbody id="contacts"></tbody>
        </table>
    </div>
</div>

<footer>
    <p>Metode avansate de programare</p>
    <p id="version"></p>
</footer>

</div>

<script>
const message = document.getElementById("message");
let searchRequest = 0;

async function loadContacts() {
    const requestId = ++searchRequest;
    const query = document.getElementById("search").value;
const category = document.getElementById("categoryFilter").value;

try {
    const response = await fetch(
        "/contacts?q=" + encodeURIComponent(query) +
        "&category=" + encodeURIComponent(category)
    );

        if (!response.ok) {
            throw new Error("Lista nu a putut fi încărcată.");
        }

        const contacts = await response.json();

        if (requestId !== searchRequest) return;

        const table = document.getElementById("contacts");
        table.replaceChildren();

        document.getElementById("count").textContent =
            "Contacte afișate: " + contacts.length;

        for (const contact of contacts) {
            const row = table.insertRow();

            for (const value of [
              contact.id,
contact.name,
contact.phone,
contact.email,
contact.category
            ]) {
                row.insertCell().textContent = value;
            }

            const button = document.createElement("button");
            button.textContent = "Șterge";
            button.className = "delete";
            button.onclick = () => deleteContact(contact.id);

            row.insertCell().appendChild(button);
        }
    } catch (error) {
        if (requestId === searchRequest) {
            message.textContent = error.message;
        }
    }
}

document.getElementById("contactForm")
    .addEventListener("submit", async function(event) {
        event.preventDefault();

       const contact = {
    name: document.getElementById("name").value.trim(),
    phone: document.getElementById("phone").value.trim(),
    email: document.getElementById("email").value.trim(),
    category: document.getElementById("category").value
};

        try {
            const response = await fetch("/contacts", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify(contact)
            });

            if (response.ok) {
                this.reset();
                message.textContent = "Contact adăugat cu succes!";
                document.getElementById("search").value = "";
                loadContacts();
            } else if (response.status === 409) {
    message.textContent = "Această adresă de email există deja!";
} else {
    message.textContent = "Date invalide! Verifică informațiile introduse.";
}
        } catch (error) {
            message.textContent = "Eroare de conexiune.";
        }
    });

async function deleteContact(id) {
    if (!confirm("Sigur dorești să ștergi contactul?")) {
        return;
    }

    try {
        const response = await fetch("/contacts/" + id, {
            method: "DELETE"
        });

        if (response.ok) {
            message.textContent = "Contact șters cu succes!";
            loadContacts();
        } else {
            message.textContent = "Eroare la ștergere!";
        }
    } catch (error) {
        message.textContent = "Eroare de conexiune.";
    }
}

fetch("/version")
    .then(response => response.json())
    .then(data => {
        document.getElementById("version").textContent =
            "Versiune: " + data.version + ", commit " + data.commit;
    })
    .catch(() => {});

loadContacts();
</script>

</body>
</html>
)HTML");
}


}  // namespace map_project