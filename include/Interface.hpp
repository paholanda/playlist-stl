#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include "Biblioteca.hpp"
#include "Arquivo.hpp"

class Interface {
private:
    Biblioteca biblio;
    Arquivo arquivo;
    std::string nomeArquivoDados;
    int lerInteiro(const std::string& prompt);

public:
    Interface();
    void executar();
};

#endif
