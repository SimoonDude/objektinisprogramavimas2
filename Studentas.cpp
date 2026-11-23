#include "Studentas.hpp"
#include "Papildai.hpp"

std::istream& Studentas::readStudent(std::istream& is) {
    std::string vardas, pavarde;
    if(!(is >> vardas >> pavarde)) {
        return is;
    }
    std::vector<int> nd;
    nd.reserve(20);
    int nd_value;
    while (is >> nd_value) {
        nd.push_back(nd_value);
    }
    if (nd.empty()) {
        is.setstate(std::ios::failbit);
        return is;
    }
    if (is.eof()) {
        is.clear();
    }
    Zmogus::setVardas(std::move(vardas));
    Zmogus::setPavarde(std::move(pavarde));

    egz_ = nd.back();
    nd.pop_back();
    nd_ = std::move(nd);

    return is;
}


void Studentas::duomenu_ivedimas () {
    std::cout << "veskite namu darbu pazymius, baige iveskite -1:\n";
    while(true) {
        int balas;
        if (!get_int_input(balas, 1)) continue;
        if (balas == -1) break;
        nd_.push_back(balas);
    }
    std::cout << "egzamino rez.:\n";
    get_int_input(egz_);
}

void Studentas::randominiai_pazymiai (const int &k) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10);

    for (int i = 0; i < k; i++) { // +1 for egzaminas
        nd_.push_back(dis(gen));
    }
    egz_ = dis(gen);
}

void Studentas::imti_random_varda_pavarde (dict& v_p) {
    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_int_distribution<> distrib(0, 1); // cia istraukiau is cppreference.com
    if (distrib(gen) == 0) { // vyras
        std::uniform_int_distribution<> distrib_vardas(0, v_p.vardai_vyr.size() - 1);
        std::uniform_int_distribution<> distrib_pavarde(0, v_p.pavardes_vyr.size() - 1);
        setVardas(v_p.vardai_vyr[distrib_vardas(gen)]);
        Zmogus::setPavarde(v_p.pavardes_vyr[distrib_pavarde(gen)]);
    } else { // moteris
        std::uniform_int_distribution<> distrib_vardas(0, v_p.vardai_mot.size() - 1);
        std::uniform_int_distribution<> distrib_pavarde(0, v_p.pavardes_mot.size() - 1);
        Zmogus::setVardas(v_p.vardai_mot[distrib_vardas(gen)]);
        Zmogus::setPavarde(v_p.pavardes_mot[distrib_pavarde(gen)]);
    }
}

void Studentas::spausdinti (std::ostream& os) const {
    os << std::left << std::setw(stulpelio_plotis(Zmogus::vardas(), 30)) << Zmogus::vardas()
            << std::setw(stulpelio_plotis(Zmogus::pavarde(), 30)) << Zmogus::pavarde()
            << std::setw(20) << vidurkis_val_
            << std::setw(20) << mediana_val_ << '\n';
}

double Studentas::vidurkis () {
    if (nd_.empty()) {vidurkis_val_ = egz_ * .6; return vidurkis_val_;}
    double galutinis = 0;
    for (int pazymys : nd_) galutinis += pazymys;
    galutinis /= nd_.size();
    vidurkis_val_ = galutinis * .4 + egz_ * .6;
    return vidurkis_val_;
}

double Studentas::mediana () { // ikelti funkcijas i struktura ?
    if (nd_.empty()) {mediana_val_ = egz_ * .6; return mediana_val_;}
    auto pazymiai = nd_;
    const size_t vidurys = pazymiai.size() / 2;
    std::nth_element(pazymiai.begin(), pazymiai.begin() + vidurys, pazymiai.end());
    double mediana = pazymiai[vidurys];
    if (pazymiai.size() % 2 == 0) {
        mediana = (*std::max_element(pazymiai.begin(), pazymiai.begin() + vidurys) + mediana) / 2.0;
    }
    mediana_val_ = mediana * .4 + egz_ * .6;
    return mediana_val_;
}