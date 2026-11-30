
# Agenda de contacte

Proiect individual la disciplina Metode avansate de programare,
anul universitar 2026-2027.

## Autor

- **Nume:** Vîrtic Răzvan-Cosmin-Cristian
- **Grupa:** 2.2
- **Marca:** LH715719
- **Tema:** 1 - Agenda de contacte

## Descriere

Aplicatia este un serviciu web REST pentru gestionarea unei agende
de contacte, realizat in C++20.

Aplicatia dispune de o interfata web prin care utilizatorul poate
adauga, lista, cauta si sterge contacte.

Datele sunt stocate in memorie si se pierd la repornirea serverului.

## Functionalitati

- Adaugarea contactelor cu nume, telefon si email.
- Generarea automata a unui ID unic pentru fiecare contact.
- Afisarea listei de contacte.
- Cautarea dupa nume, telefon sau email.
- Stergerea contactelor dupa ID.
- Resetarea agendei.
- Validarea campurilor obligatorii.
- Interfata web interactiva.
- Tratarea erorilor HTTP.
- Teste automate.

## Tehnologii

- C++20
- cpp-httplib
- nlohmann/json
- HTML, CSS si JavaScript
- CMake
- doctest
- Docker
- GitHub Actions

## Rulare cu Docker

```bash
docker build -t map-project .
docker run --rm -p 127.0.0.1:8080:8080 map-project
```

Aplicatia poate fi accesata in browser la:

http://localhost:8080/

## Compilare locala

Sunt necesare un compilator compatibil cu C++20,
CMake, Ninja si Git.

```bash
cmake -S . -B build -G Ninja -DBUILD_TESTS=ON
cmake --build build
```

Pentru CMake 4.x, daca apar probleme de compatibilitate
cu doctest, se poate utiliza:

```bash
cmake -S . -B build -G Ninja -DBUILD_TESTS=ON "-DCMAKE_POLICY_VERSION_MINIMUM=3.5"
```

Pornire pe Windows:

```powershell
.\build\server.exe
```

Pornire pe Linux:

```bash
./build/server
```

## Rutele implementate

| Ruta | Metoda | Descriere |
|---|---|---|
| `/` | GET | Interfata web a aplicatiei |
| `/health` | GET | Starea serviciului |
| `/version` | GET | Informatii despre versiune |
| `/contacts` | GET | Listarea contactelor |
| `/contacts` | POST | Adaugarea unui contact |
| `/contacts?q=Ion` | GET | Cautarea contactelor |
| `/contacts/{id}` | DELETE | Stergerea unui contact |
| `/reset` | POST | Resetarea agendei |

## Exemplu de contact

```json
{
    "name": "Ion Popescu",
    "phone": "0712345678",
    "email": "ion@example.com"
}
```

## Testare

Testele automate se executa folosind:

```bash
ctest --test-dir build --output-on-failure
```

Proiectul contine 12 cazuri de testare automata.

Sunt verificate functionalitatile de baza ale serverului,
adaugarea contactelor, unicitatea ID-urilor, cautarea,
stergerea si resetarea agendei.

Toate testele automate au trecut cu succes in mediul local.

Interfata web a fost testata manual pentru adaugarea,
afisarea, cautarea si stergerea contactelor.

## Structura proiectului

- `src/app.hpp` - logica aplicatiei si interfata web.
- `src/main.cpp` - serverul si rutele HTTP.
- `tests/test_app.cpp` - testele automate.
- `docs/` - documentatia proiectului.
- `CMakeLists.txt` - configurarea compilarii.
- `Dockerfile` - configurarea imaginii Docker.
- `map.json` - informatiile proiectului.
- `.github/workflows/` - automatizarea procesului de build.

## Decizii de implementare

Contactele sunt reprezentate prin structura Contact si sunt
stocate intr-un vector in cadrul clasei Store.

Accesul la date este protejat prin mutex.

Logica aplicatiei este separata de rutele HTTP, permitand
testarea acesteia fara pornirea serverului.

Comunicarea dintre interfata web si server se realizeaza
prin cereri HTTP si date in format JSON.

Cautarea utilizeaza potrivirea partiala a textului si
diferentiaza literele mari de cele mici.

Stocarea in memorie respecta arhitectura initiala a
proiectului.
