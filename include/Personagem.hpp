#ifndef PERSONAGEM_HPP
#define PERSONAGEM_HPP

#include <string>
#include "Inventario.hpp"
#include "Loja.hpp"

class Personagem {
public:
    Personagem(std::string nome, int dinheiro, double pesoMax);

    std::string getNome() const;
    int dinheiro() const;
    double pesoMax() const;
    double pesoAtual() const;

    void comprar(Loja& loja, const std::string& nome);
    void descartar(const std::string& nome);

    const Inventario& mochila() const;
    Inventario& mochila();

    void setDinheiro(int valor);
    void setPesoMax(double valor);

private:
    std::string nome;
    int dinheiroAtual;
    double pesoMaximo;
    Inventario inventario;
};

#endif
