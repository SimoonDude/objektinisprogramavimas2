# Objektinis programavimas — Studentų galutinių balų skaičiavimas

## Projekto aprašymas

Programa skirta studentų namų darbų ir egzamino rezultatams apdoroti bei galutiniam balui apskaičiuoti.

Projekto metu realizuojamas studentų duomenų įvedimas, apdorojimas, grupavimas į dvi kategorijas ir skirtingų konteinerių bei algoritmų veikimo spartos tyrimas.

## Versijos ir jų pakeitimai

### `v1.0`

- Pasirinkta naudoti trečiąją strategiją.
- Ištaisyti galutinės klaidos, galutinai testuota.
- Parengtos programos kompiliavimo ir paleidimo instrukcijos.

### `v1.1`

- Pereita prie `class` tipo objekto studentas
- Įvestos optimizacijos 

### `v1.2`

- Implementuota "Rule Of Three"

### `v1.5`

- Nauja abstraktuota bazinė klasė `Zmogus`, kuria išvedama `Studentas` klasė

### `v2.0`

- Pridėta `Studentas` klasės Doxygen dokumentacija, generuojama į `doxygen/`.
- Pridėti `doctest` vienetiniai testai ir `make test` komanda.
- Papildytos įdiegimo, naudojimo ir testų paleidimo instrukcijos.

## Įdiegimas ir paleidimas (WSL / Linux)

Reikia `g++`, `make` ir Doxygen. Ubuntu arba WSL aplinkoje įdiekite įrankius ir sukompiliuokite programą:

```bash
sudo apt update
sudo apt install build-essential doxygen
git clone https://github.com/SimoonDude/objektinisprogramavimas2.git
cd objektinisprogramavimas2
make
./studentai
```

Paleiskite programą iš projekto šakninio katalogo, kad ji rastų `assets/` failus. Norėdami išvalyti sukompiliuotą programą, vykdykite `make clean`.

### Vienetiniai testai

Testai naudoja kartu su projektu pateiktą `doctest` 2.5.0 antraštės failą (`tests/doctest.h`). Iš projekto šakninio katalogo paleiskite:

```bash
make test
```

Komanda sukompiliuoja testus ir patikrina `Studentas` galutinio vidurkio bei medianos skaičiavimus.

### Doxygen dokumentacija

Sugeneruokite HTML dokumentaciją iš projekto šakninio katalogo:

```bash
make docs
```

Dokumentacijos pradinis puslapis bus `doxygen/index.html`. Nustatymus rasite [Doxyfile](Doxyfile).

## Naudojimosi instrukcija

1. Paleiskite `./studentai` iš projekto šakninio katalogo.
2. Pasirinkite veiksmą:
   - `1` – įvesti studentų vardus, pavardes ir pažymius ranka. Įveskite `-1`, kai baigsite įvesti vieno studento namų darbų pažymius.
   - `2` – nuskaityti studentų duomenis iš failo.
   - `3` – įvesti studentų vardus ir pavardes, o pažymius sugeneruoti atsitiktinai.
   - `4` – sugeneruoti atsitiktinius studentus ir jų pažymius.
   - `5` – vykdyti spartumo bandymą su `benchmark-data/` duomenų failais.
3. Pasirinkus 1–4 veiksmą, pasirinkite išvestį į terminalą arba failą. Įvesdami duomenis iš failo, pateikite jo pavadinimą.
4. Pasirinkite rikiavimą pagal pavardę, galutinį vidurkį arba nerikiuoti.
5. Peržiūrėkite apskaičiuotus rezultatus. Galutinis balas laikomas išlaikytu, jei jis yra ne mažesnis kaip 5.

Duomenų failo antraštė praleidžiama. Kiekvienoje tolesnėje eilutėje pateikite vardą, pavardę, namų darbų pažymius, o paskutiniu skaičiumi – egzamino rezultatą, pvz. `Jonas Jonaitis 8 9 10`. Spartumo bandymui reikalingi failai `studentai10000.txt`, `studentai100000.txt` ir `studentai1000000.txt` kataloge `benchmark-data/`.

### Perkrautų (Overloadin'tų) funkcijų aprašymas

| Implementacija | Aprašymas |
|---|---|
**spausdinti ()**
|`void spausdinti (const std::vector<Studentas>& studentai);` | Spausdiname į terminalą; |
|`void spausdinti (const std::vector<Studentas>& studentai, const std::string failo_pav, bool debug = false);` | Spausdiname į failą; |
|`void spausdinti (const Studentas* begin, const Studentas* end, const std::string& failo_pav, bool debug = false);` | Spausdiname į failą (bet duodame `begin` ir `end` pointer'ius dėl greitesnio veikimo); |
| `void Studentas::spausdinti (std::ostream& os) const;` | Išveda vieną `Studentas` objektą *(nelabai overloadinimas)*; |
**Studentas ()**
| `Studentas ()` | Bazinis. Priskiria egz_ = 0 ir nd_  į tuščią vektorių; |
| `explicit Studentas (std::istream& is)` | Ima input stream'ą ir iš jo duomenų konstruoja `Studentas` objektą; |
| `Studentas (const Studentas& other)` | Priskiria objekto `other` kintamuosius naujam objektui; basically labai panašu į operator= overloadinimui; |
**operator=**
| `Studentas& operator=(const Studentas& other)` | jeigu nevienodi šie, priskiria kiekvienam `this` Studentas objektui objekto `other` kintamuosius; |
**operator>>**
| `friend std::istream& operator>>(std::istream& is, Studentas& s)` | Iškviečia `readStudent(is)`; |
**operator<<**
| `friend std::ostream& operator<<(std::ostream& os, const Studentas& s)` | Iškviečia `spausdinti(s)` ir grąžina `os` |



## Studentų skirstymo strategijos

Studentai suskirstomi į dvi grupes pagal galutinio balo kriterijų:

- **Vargšiukai** – studentai, kurių galutinis balas mažesnis už nustatytą ribą.
- **Kietiakai** – studentai, kurių galutinis balas yra lygus ribai arba ją viršija.

### Skirstymo riba. 
#### Laikoma "išlaikyta", jeigu

$ vidurkis_{nd} * 0,4 + egzaminas * 0,6 \geq 5 $

## Eksperimentų metodika

Eksperimentų tikslas – palyginti skirtingų programos įgyvendinimų strategijų veikimo spartą ir įvertinti, kokią įtaką daro įvariūs algoritmai bei konteineriai.

Matavimo metu į laiką neįtraukiama įvairi informacijos manipuliacija (pvz.apskaičiavimas vidurkių) ar kitos operacijos, kurios nėra tiesiogiai susijusios su failais ar nėra intensyvios resursų ar laiko sąnaudos atžvilgiu.

Kartu testuota ir kompiliatoriaus naudoti flag'ai ir jų prisidėjimas prie programos efektyvumo ar kt. Šalia nurodytas ir failo dydis, siekiant parodyti santykį tarp kompiliatoriaus optimizacijų ir failo dydžio.

Rezultatai pateikiami lentelės pavidalu, išskirstyti naudotų studentų duomenų dydžiu ir pateiktas kiekvieno darbo punkto laikas sekundėmis.

### Testavimo aplinka

- CPU: Intel Core Ultra 7 155H, 16 branduolių, 3.8 GHz
- RAM: 16 GB DDR5
- Diskas: 1 TB SSD NVME 
- Kompiliatorius: `g++`, `-std=c++17`

### Naudoti duomenų rinkiniai

Eksperimentams naudojami iš anksto sugeneruoti failai:

| Studentų skaičius | Failo pavadinimas | Paskirtis |
|---:|---|---|
| 10 000 | `studentai10000.txt` | Mažesnio rinkinio testas |
| 100 000 | `studentai100000.txt` | Vidutinio rinkinio testas |
| 1 000 000 | `studentai1000000.txt` | Didelio rinkinio testas |

Kiekviena strategija testuojama su tais pačiais duomenų rinkiniais. Kiekvienas bandymas atliekamas iš naujo paruošus pradinį konteinerį. Skaičiuojamas 5 bandymų laiko vidurkis.

### Rezultatai, tiriantys `class` ir `struct` skirtumus 

#### Dabar, naudojant klases (`class`):
| Studentų skaičius | Skaitymas | Skirstymas | Rašymas |
|---:|---:|---:|---:|
`O1`, 216 KB
| 10,000 | 0.020826 | 0.000012 | 0.012536 |
| 100,000 | 0.222845 | 0.000382 | 0.114582 |
| 1,000,000 | 1.078042 | 0.005574 | 1.094501 |
`O2`, 212 KB
| 10,000 | 0.016937 | 0.000013 | 0.022052 |
| 100,000 | 0.229391 | 0.000391 | 0.119202 |
| 1,000,000 | 1.171074 | 0.004880 | 1.247350 |
`O3`, 232 KB
| 10,000 | 0.017131 | 0.000007 | 0.012343 |
| 100,000 | 0.215817 | 0.000278 | 0.113277 |
| 1,000,000 | 1.189372 | 0.004933 | 1.342095 |

#### Pirminė realizacija, naudojanti struktūras (`struct`):
| Studentų skaičius | Skaitymas | Skirstymas | Rašymas |
|---:|---:|---:|---:|
`O1`, 252 KB
| 10,000 | 0.020339 | 0.000145 | 0.012311 |
| 100,000 | 0.239246 | 0.002276 | 0.119872 |
| 1,000,000 | 1.175576 | 0.028370 | 1.223900 |
`O2`, 232 KB
| 10,000 | 0.022739 | 0.001209 | 0.013092 |
| 100,000 | 0.257048 | 0.012539 | 0.129134 |
| 1,000,000 | 1.402110 | 0.124734 | 1.315480 |
`O3`, 272 KB
| 10,000 | 0.017633 | 0.000160 | 0.011547 |
| 100,000 | 0.219756 | 0.002356 | 0.112539 |
| 1,000,000 | 1.079966 | 0.027164 | 1.144756 |

## Išvados

Šiuose matavimuose studentų skirstymas su `class` realizacija buvo greitesnis nei su pradine `struct` realizacija visuose pateiktuose rinkiniuose ir optimizavimo lygiuose. Skaitymo ir rašymo laikas skyrėsi mažiau ir ne visais atvejais `class` realizacija buvo greitesnė, todėl šie rezultatai neįrodo, kad vien `class` sintaksė yra spartesnė už `struct`. Rezultatams įtakos turėjo ir kiti įgyvendinimo pakeitimai.

Pagal pateiktus `class` realizacijos matavimus, `O2` sugeneruoto failo dydis buvo mažiausias (212 KB), o `O1` failas buvo 216 KB ir kai kuriuose bandymuose veikė greičiau. Vis dėlto `O1`, `O2` ar `O3` pranašumas priklausė nuo konkrečios operacijos ir duomenų rinkinio; šių bandymų nepakanka vienam optimizavimo lygiui paskelbti visais atvejais geriausiu.

---

### Papildomi komentarai

<img width="656" height="50" alt="{009B9741-B639-469F-80A3-92D4BEF856D2}" src="https://github.com/user-attachments/assets/6561230b-3892-4733-98d2-fe40ba4f4ff4" />
