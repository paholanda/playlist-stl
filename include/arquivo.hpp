#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include <string>
#include "Biblioteca.hpp"

class Arquivo {
public:
    void salvar(const std::string& nomeArquivo, const Biblioteca& biblioteca) const;
    void carregar(const std::string& nomeArquivo, Biblioteca& biblioteca) const;
};

#endif
