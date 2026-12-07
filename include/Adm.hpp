#ifndef ADM_HPP
#define ADM_HPP

#include <string>
#include "Item.hpp"
#include "Loja.hpp"

class Adm {
public:
    Adm();

    void autenticar(const std::string& senhaDigitada) const;
    void adicionar(Loja& loja, const Item& novo);
    void tirar1(Loja& loja, const std::string& nome);
    void removerTudo(Loja& loja, const std::string& nome);

private:
    std::string senha;
};

#endif
