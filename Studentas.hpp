#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <random>

#include "Zmogus.hpp"

#include "Dict.h"


/**
 * @brief `Studentas` laiko studento duomenis ir apskaičiuoja galutinius rezultatus.
 *
 * Galutinį balą sudaro namų darbų rezultatas (40 %) ir egzamino rezultatas (60 %).
 * Jei namų darbų pažymių nėra, naudojama tik 60 % egzamino rezultato.
 */
class Studentas : public Zmogus {
private:
    int egz_;
    std::vector<int> nd_;
    double vidurkis_val_;
    double mediana_val_;
public:
    /** Sukuria studentą su tuščiais pažymiais ir nuliniais rezultatais. */
    Studentas () {
        egz_ = 0;
        nd_ = std::vector<int>();
        vidurkis_val_ = 0.0;
        mediana_val_ = 0.0;
    }
    /**
     * Sukuria studentą iš srauto. Įrašą sudaro vardas, pavardė, namų darbų
     * pažymiai ir paskutinis pažymys, kuris laikomas egzamino rezultatu.
     * @param is Įvesties srautas su studento įrašu.
     */
    explicit Studentas (std::istream& is) { readStudent(is); };
    /**
     * Rule of three realizacija labai paprasta:
     * 1. Destruktorius defaultinis nes Studentas naudoja tik std::string ir std::vector, kurie turi savo destruktorius;
     * 2. Kopijavimo konstruktorius ima argumenta ana, ir inicializuoja narius su to objekto nariais;
     * 3. Kopijavimo priskyrimo operatorius patikrina ar objektai vienodi, jei ne, priskiria narius is kito objekto.
     */
    ~Studentas() override {
        nd_.clear();
        nd_.shrink_to_fit();
    }
    Studentas (const Studentas& other) : 
        Zmogus(other), 
        egz_(other.egz_), 
        nd_(other.nd_), 
        vidurkis_val_(other.vidurkis_val_), 
        mediana_val_(other.mediana_val_) 
    {}
    Studentas& operator=(const Studentas& other) {
        if (this != &other) {
            Zmogus::operator=(other);
            egz_ = other.egz_;
            nd_ = other.nd_;
            vidurkis_val_ = other.vidurkis_val_;
            mediana_val_ = other.mediana_val_;
        }
        return *this;
    }
    inline void setEgz (int egz) { egz_ = egz; }
    inline void setNd (const std::vector<int>& nd) { nd_ = nd; }
    inline int egz () const { return egz_; }
    inline const std::vector<int>& nd () const { return nd_; }
    inline double vidurkis_val () const { return vidurkis_val_; }
    inline double mediana_val () const { return mediana_val_; }

    /**
     * Sugeneruoja @p k namų darbų pažymių ir vieną egzamino rezultatą.
     * Visi sugeneruoti pažymiai yra nuo 1 iki 10; @p k numatytoji reikšmė – 10.
     */
    void randominiai_pazymiai (const int &k = 10);
    /**
     * Atsitiktinai parenka studento vardą ir pavardę iš pateiktų sąrašų.
     * @param v_p Vyrų ir moterų vardų bei pavardžių sąrašai.
     */
    void imti_random_varda_pavarde (dict& v_p);

    /**
     * Apskaičiuoja galutinį balą pagal namų darbų vidurkį ir egzamino rezultatą:
     * 0,4 * namų darbų vidurkis + 0,6 * egzamino rezultatas.
     * Apskaičiuotą reikšmę išsaugo objekte ir ją grąžina.
     * Jei namų darbų pažymių nėra, naudojama 0,6 * egzamino rezultatas.
     * @return Galutinis balas.
     */
    double vidurkis ();
    /**
     * Apskaičiuoja galutinį balą pagal namų darbų medianą ir egzamino rezultatą:
     * 0,4 * namų darbų mediana + 0,6 * egzamino rezultatas. Kai pažymių skaičius
     * lyginis, namų darbų mediana yra dviejų vidurinių reikšmių vidurkis.
     * Apskaičiuotą reikšmę išsaugo objekte ir ją grąžina.
     * Jei namų darbų pažymių nėra, naudojama 0,6 * egzamino rezultatas.
     * @return Galutinis balas.
     */
    double mediana ();


    /**
     * Išveda studento vardą, pavardę ir jau apskaičiuotus galutinius balus.
     * Šis metodas pats balų neperskaičiuoja.
     * @param os Išvesties srautas.
     */
    void spausdinti (std::ostream& os) const override;
    /**
     * Perskaito studento vardą, pavardę ir pažymius. Paskutinis perskaitytas
     * pažymys laikomas egzamino rezultatu, ankstesni – namų darbų pažymiais.
     * Jei po vardo ir pavardės nėra nė vieno pažymio, nustatoma srauto klaidos būsena.
     * @param is Įvesties srautas.
     * @return Tas pats įvesties srautas.
     */
    std::istream& readStudent(std::istream&);
    /**
     * Interaktyviai prašo namų darbų pažymių ir egzamino rezultato.
     * Namų darbų pažymių įvedimas baigiamas įvedus -1.
     */
    void duomenu_ivedimas ();
    /** Perskaito studento duomenis iš srauto, naudodamas readStudent(). */
    friend std::istream& operator>>(std::istream& is, Studentas& s) { return s.readStudent(is); }
    /** Išveda studento duomenis į srautą, naudodamas spausdinti(). */
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s) { s.spausdinti(os); return os; }

    /** Grąžina true, jei išsaugotas galutinis vidurkio balas yra mažesnis už 5. */
    friend bool vargsunas (const Studentas& s);
    /** Grąžina true, jei išsaugotas galutinis vidurkio balas yra bent 5. */
    friend bool pagyrunas (const Studentas& s);
};

/**
 * Nuskaito teigiamą sveikąjį skaičių; jei @p minusvienas yra true, taip pat priima -1.
 * @param balas Čia įrašomas nuskaitytas skaičius.
 * @param minusvienas Ar leisti -1 kaip įvestį.
 * @return true, jei įvestis tinkama; kitu atveju false.
 */
bool get_int_input (int &balas, bool minusvienas = false);