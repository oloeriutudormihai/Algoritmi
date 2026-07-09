#include "TestingEngine.h"
#include "Algoritmi.h"
#include "Exersare.h"

#include <cmath>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
std::string trim(const std::string& s)
{
    const std::string spatii = " \t\r\n";
    size_t start = s.find_first_not_of(spatii);

    if (start == std::string::npos)
    {
        return "";
    }

    size_t end = s.find_last_not_of(spatii);
    return s.substr(start, end - start + 1);
}

std::vector<std::string> citesteLiniiFisier(const std::string& path)
{
    std::ifstream fin(path);

    if (!fin.is_open())
    {
        throw std::runtime_error("Nu pot deschide fisierul: " + path);
    }

    std::vector<std::string> linii;
    std::string linie;

    while (std::getline(fin, linie))
    {
        linie = trim(linie);

        if (!linie.empty())
        {
            linii.push_back(linie);
        }
    }

    return linii;
}

void afiseazaBaraProgres(double procent)
{
    const int latime = 30;
    int completat = static_cast<int>(std::round((procent / 100.0) * latime));

    std::cout << "\n[";

    for (int i = 0; i < latime; i++)
    {
        if (i < completat)
        {
            std::cout << '#';
        }
        else
        {
            std::cout << '-';
        }
    }

    std::cout << "] " << std::fixed << std::setprecision(2) << procent << "%\n";
}

std::string ruleazaPrim(const std::string& input, testing::ModTestare mod)
{
    int n = std::stoi(input);

    bool rezultat;

    if (mod == testing::ModTestare::Demo)
    {
        rezultat = algoritmi::estePrim(n);
    }
    else
    {
        rezultat = exersare::estePrim(n);
    }

    return rezultat ? "1" : "0";
}
std::string ruleazaNrCif(const std::string& input, testing::ModTestare mod)
{
    long long n = std::stoll(input);

    int rezultat;

    if (mod == testing::ModTestare::Demo)
    {
        rezultat = algoritmi::nrCif(n);
    }
    else
    {
        rezultat = exersare::nrCif(n);
    }

    return std::to_string(rezultat);
}
std::string ruleazaCiur(const std::string& input, testing::ModTestare mod)
{
    int n = std::stoi(input);

    int rezultat;

    if (mod == testing::ModTestare::Demo)
    {
        rezultat = algoritmi::ciur(n);
    }
    else
    {
        rezultat = exersare::ciur(n);
    }

    return std::to_string(rezultat);
}
std::string ruleazaCifraControl(const std::string& input, testing::ModTestare mod)
{
    long long n = std::stoll(input);

    int rezultat;

    if (mod == testing::ModTestare::Demo)
    {
        rezultat = algoritmi::cifraControl(n);
    }
    else
    {
        rezultat = exersare::cifraControl(n);
    }

    return std::to_string(rezultat);
}

using FunctieAlgoritm = std::function<std::string(const std::string&, testing::ModTestare)>;

FunctieAlgoritm gasesteAlgoritm(const std::string& algoritmTestat)
{
    if (algoritmTestat == "prim")
{
    return ruleazaPrim;
}

if (algoritmTestat == "nrCif")
{
    return ruleazaNrCif;
}

if (algoritmTestat == "ciur")
{
    return ruleazaCiur;
}

if (algoritmTestat == "cifraControl")
{
    return ruleazaCifraControl;
}

throw std::runtime_error("Algoritm necunoscut: " + algoritmTestat);
}
}

namespace testing
{
ModTestare modDinString(const std::string& mod)
{
    if (mod == "demo")
    {
        return ModTestare::Demo;
    }

    if (mod == "exersare")
    {
        return ModTestare::Exersare;
    }

    throw std::runtime_error("Mod necunoscut. Foloseste demo sau exersare.");
}

RezultatTestare ruleazaTeste(const std::string& algoritmTestat, ModTestare mod)
{
    std::string inputPath = "inputValidare/" + algoritmTestat + "In.txt";
    std::string outputPath = "outputValidare/" + algoritmTestat + "Out.txt";

    std::vector<std::string> inputuri = citesteLiniiFisier(inputPath);
    std::vector<std::string> outputuriCorecte = citesteLiniiFisier(outputPath);

    if (inputuri.size() != outputuriCorecte.size())
    {
        throw std::runtime_error("Numarul de inputuri nu corespunde cu numarul de outputuri pentru: " + algoritmTestat);
    }

    FunctieAlgoritm functie = gasesteAlgoritm(algoritmTestat);

    RezultatTestare rezultat;
    rezultat.totalTeste = static_cast<int>(inputuri.size());

    bool afiseazaOutputuri = true;

    for (size_t i = 0; i < inputuri.size(); i++)
    {
        std::string outputObtinut = trim(functie(inputuri[i], mod));
        std::string outputCorect = trim(outputuriCorecte[i]);

        if (afiseazaOutputuri)
        {
            std::cout << "Test " << i + 1
                      << " | input: " << inputuri[i]
                      << " | output obtinut: " << outputObtinut
                      << " | output asteptat: " << outputCorect
                      << "\n";
        }

        if (outputObtinut == outputCorect)
        {
            rezultat.testeCorecte++;
        }
    }


    if (rezultat.totalTeste > 0)
    {
        rezultat.procent = (100.0 * rezultat.testeCorecte) / rezultat.totalTeste;
    }

    rezultat.scor = static_cast<int>(std::round(rezultat.procent));

    std::cout << "\nAlgoritm testat: " << algoritmTestat << "\n";
    std::cout << "Mod: " << (mod == ModTestare::Demo ? "demo" : "exersare") << "\n";
    std::cout << "Teste corecte: " << rezultat.testeCorecte << "/" << rezultat.totalTeste << "\n";

    afiseazaBaraProgres(rezultat.procent);

    return rezultat;
}
}
