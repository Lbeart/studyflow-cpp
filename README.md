# StudyFlow – Menaxheri i detyrave për studentë (C++)

![Build & Test](https://github.com/Lbeart/studyflow-cpp/actions/workflows/build.yml/badge.svg)

**Projekti 4 – Menaxhimi i Kodit Burimor dhe Bashkëpunimi në GitHub**
Lënda: *Veglat Bazë Softuerike* · Prof. Ass. Dr. Besmir Sejdiu
Universiteti i Prishtinës "Hasan Prishtina" – FIEK · Viti akademik 2026/2027 · Grupi 48

StudyFlow është aplikacion në konsolë, i shkruar në C++17, për menaxhimin e detyrave, projekteve dhe afateve të studentëve. Është versioni në C++ i prototipit mobil që grupi e dizajnoi në Figma për Projektin 3.

---

## Funksionalitetet

| Funksionaliteti | Moduli | Përgjegjësi |
|---|---|---|
| Shtimi, listimi, shënimi si e kryer dhe fshirja e detyrave | `Task`, `TaskManager` | Leart Bytyqi |
| Ndërfaqja në konsolë (menyja) | `Menu`, `main` | Leart Bytyqi |
| Ruajtja dhe leximi i detyrave në skedar CSV | `Storage` | Fatlum Dërmaku |
| Kërkimi, filtrimi dhe renditja e detyrave | `Filters` | Diar Kadriu |
| Statistikat dhe raporti i progresit | `Statistics` | Feston Rudari |

## Struktura e projektit

```
studyflow-cpp/
├── include/            # Header-at (.h) – ndërfaqet e moduleve
│   ├── Task.h
│   ├── TaskManager.h
│   ├── Storage.h
│   ├── Filters.h
│   ├── Statistics.h
│   └── Menu.h
├── src/                # Implementimet (.cpp)
├── tests/              # Testet automatike
├── data/               # Skedari shembull me detyra (sample_tasks.csv)
├── .github/            # GitHub Actions (CI), shabllonet për PR dhe Issues
├── CMakeLists.txt      # Ndërtimi me CMake
├── Makefile            # Ndërtimi i shpejtë me g++
├── CONTRIBUTING.md     # Si të kontribuosh (branches, commits, PR)
└── README.md
```

## Si ta nisësh projektin lokalisht

### Kërkesat
- Kompajler C++17: **g++ 9+**, **clang 10+** ose **MSVC 2019+**
- **CMake 3.16+** (opsional, mund të përdoret edhe `make` / `g++` direkt)
- **Git**

### 1. Klono repository-n
```bash
git clone https://github.com/Lbeart/studyflow-cpp.git
cd studyflow-cpp
```

### 2. Ndërto dhe testo

**Me CMake (Windows, Linux, macOS):**
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

**Me Make / g++ (MinGW, Linux):**
```bash
make          # ndërton build/studyflow
make test     # ndërton dhe ekzekuton testet
```
> Në Windows me MSYS2/MinGW përdor `mingw32-make` në vend të `make`.

**Vetëm me g++:**
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o studyflow
```

### 3. Ekzekuto
```bash
./build/studyflow                        # përdor data/tasks.csv
./build/studyflow data/sample_tasks.csv  # me të dhëna shembull
```

## Si të kontribuosh

Rregullat e plota janë te [CONTRIBUTING.md](CONTRIBUTING.md). Shkurt:

1. Merr një **Issue** dhe krijo branch-in tënd nga `main`: `git checkout -b feature/emri-i-modulit`
2. Bëj **commit-e të vogla dhe të qarta** (`feat: ...`, `fix: ...`, `test: ...`, `docs: ...`)
3. **Push** branch-in dhe hap një **Pull Request** drejt `main`
4. Së paku **një anëtar tjetër** e bën **code review**. Pas aprovimit dhe pasi kalon CI, bëhet **merge**
5. Para çdo pune të re: `git checkout main && git pull`

## Ekipi dhe ndarja e roleve

| Anëtari | Roli | Branch | Issue |
|---|---|---|---|
| **Leart Bytyqi** | Udhëheqës i grupit · Maintainer i repository-t · Core & UI | `feature/menu-ui` | Core + Menu |
| **Fatlum Dërmaku** | Moduli i ruajtjes (Storage) | `feature/storage` | Moduli Storage |
| **Diar Kadriu** | Moduli i filtrimit (Filters) | `feature/filters` | Moduli Filters |
| **Feston Rudari** | Moduli i statistikave (Statistics) | `feature/statistics` | Moduli Statistics |

**Code review:** çdo PR rishikohet nga një anëtar tjetër sipas rotacionit:
Leart → Diar · Fatlum → Leart · Diar → Feston · Feston → Fatlum

## Rrjedha e punës në Git (GitHub Flow)

```
main ──●────────●─────────●─────────●─────────●──▶
        \      / \       /         /         /
         feature/menu-ui  feature/storage   feature/filters ...
        (PR + review)     (PR + review)     (PR + review)
```

- `main` mbetet gjithmonë në gjendje që kompilohet dhe i kalon testet (e kontrollon GitHub Actions)
- Çdo funksionalitet zhvillohet në branch të veçantë dhe integrohet vetëm përmes Pull Request

## Licenca
Projekt akademik për lëndën *Veglat Bazë Softuerike*, FIEK 2026.
