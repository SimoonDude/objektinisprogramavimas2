#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../Studentas.hpp"

TEST_CASE("`Studentas` apskaiciuoja galutini vidurki") {
    Studentas studentas;
    studentas.setNd({8, 6});
    studentas.setEgz(10);

    CHECK(studentas.vidurkis() == doctest::Approx(8.8));
}

TEST_CASE("`Studentas` apskaiciuoja galutine mediana") {
    Studentas studentas;
    studentas.setNd({1, 3, 7, 9});
    studentas.setEgz(10);

    CHECK(studentas.mediana() == doctest::Approx(8.0));
}