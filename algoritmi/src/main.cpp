#include <iostream>
#include <string>
#include "TestingEngine.h"

int main()
{
    std::string algoritmTestat = "nrCif";
    std::string mod = "exersare"; // "demo" sau "exersare"

    try
    {
        testing::ModTestare modTestare = testing::modDinString(mod);

        testing::RezultatTestare rezultat = testing::ruleazaTeste(algoritmTestat, modTestare);

        std::cout << "\nScor final: " << rezultat.scor << "/100\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "\nEroare: " << e.what() << "\n";
    }

    return 0;
}
