#ifndef TESTING_ENGINE_H
#define TESTING_ENGINE_H

#include <string>

namespace testing
{
    enum class ModTestare
    {
        Demo,
        Exersare
    };

    struct RezultatTestare
    {
        int totalTeste = 0;
        int testeCorecte = 0;
        double procent = 0.0;
        int scor = 0;
    };

    RezultatTestare ruleazaTeste(const std::string& algoritmTestat, ModTestare mod);
    ModTestare modDinString(const std::string& mod);
}

#endif
