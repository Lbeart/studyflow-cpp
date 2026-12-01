# Si të kontribuosh në StudyFlow

Ky dokument përshkruan rregullat e bashkëpunimit të Grupit 48 në GitHub.

## 1. Konfigurimi i parë (një herë)

```bash
git clone https://github.com/Lbeart/studyflow-cpp.git
cd studyflow-cpp
git config user.name "Emri Mbiemri"
git config user.email "emri.mbiemri@student.uni-pr.edu"
```

> Përdor email-in që e ke të lidhur me llogarinë tënde GitHub, që commit-et të shfaqen me emrin tënd.

## 2. Para se të fillosh punë

```bash
git checkout main
git pull origin main                 # merr ndryshimet e fundit
git checkout -b feature/emri-modulit # krijo branch-in tënd
```

### Emërtimi i branch-eve
| Prefiksi | Për çka | Shembull |
|---|---|---|
| `feature/` | funksionalitet i ri | `feature/storage` |
| `fix/` | rregullim gabimi | `fix/date-validation` |
| `docs/` | dokumentim | `docs/readme-build` |
| `test/` | teste | `test/filters` |

## 3. Commit-et

Bëj commit-e të vogla, secili me një qëllim të qartë. Formati ([Conventional Commits](https://www.conventionalcommits.org/)):

```
<lloji>: <përshkrim i shkurtër në kohën e tashme>
```

Shembuj:
```
feat: shto ruajtjen e detyrave në CSV
fix: anashkalo rreshtat e dëmtuar gjatë leximit
test: shto teste për renditjen sipas afatit
docs: përditëso udhëzimet e ndërtimit
```

Llojet: `feat`, `fix`, `test`, `docs`, `refactor`, `chore`, `ci`

## 4. Push dhe Pull Request

```bash
git push -u origin feature/emri-modulit
```

Pastaj në GitHub:
1. Hap **Pull Request** nga branch-i yt drejt `main`
2. Plotëso shabllonin e PR-it dhe shkruaj `Closes #<numri-i-issue>`
3. Cakto **reviewer-in** sipas rotacionit (shiko README)
4. Prit që **CI (Build & Test)** të dalë ✅

## 5. Code review

Reviewer-i:
- lexon kodin dhe lë komente te rreshtat konkretë (pyetje, sugjerime, gabime)
- e kontrollon që kodi kompilohet dhe testet kalojnë
- zgjedh **Approve** ose **Request changes**

Autori:
- përgjigjet në komente dhe bën commit-e të reja në të njëjtin branch (PR-i përditësohet vetë)

Merge bëhet nga autori ose maintainer-i, **vetëm pasi**:
- ka së paku 1 aprovim
- CI është ✅
- nuk ka konflikte me `main`

Pas merge-it, branch-i fshihet.

## 6. Zgjidhja e konflikteve

```bash
git checkout feature/emri-modulit
git pull origin main        # sjell ndryshimet e reja nga main
# rregullo konfliktet në skedarë, pastaj:
git add .
git commit -m "chore: zgjidh konfliktet me main"
git push
```

## 7. Standardet e kodit
- C++17, pa librari të jashtme
- Header-at në `include/`, implementimet në `src/`
- Emrat: `camelCase` për funksione/variabla, `PascalCase` për klasa
- Çdo funksion publik ka koment të shkurtër në header
- Çdo modul i ri ka teste në `tests/`
