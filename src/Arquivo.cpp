#include <fstream>
#include <sstream>
#include <cstdlib>
#include <stdexcept>
#include "Arquivo.hpp"

Arquivo::Arquivo()
    : nomeArquivo("dados.txt") {
}

void Arquivo::salvar(const Loja& loja, const Personagem& personagem) const {
    std::ofstream out(nomeArquivo.c_str());
    if (!out.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para salvar");
    }

    const std::map<std::string, Item>& itensLoja = loja.itens();
    std::map<std::string, Item>::const_iterator itL;
    for (itL = itensLoja.begin(); itL != itensLoja.end(); ++itL) {
        const Item& item = itL->second;
        out << "LOJA;"
            << item.getNome() << ";"
            << item.getPreco() << ";"
            << item.getPeso() << ";"
            << item.getQuantidade() << std::endl;
    }

    out << "PERSONAGEM;"
        << personagem.getNome() << ";"
        << personagem.dinheiro() << ";"
        << personagem.pesoMax() << std::endl;

    const Inventario& mochila = personagem.mochila();
    if (!mochila.vazio()) {
        const std::list<Item>& listaM = mochila.lista();
        std::list<Item>::const_iterator itM;
        for (itM = listaM.begin(); itM != listaM.end(); ++itM) {
            const Item& item = *itM;
            out << "MOCHILA;"
                << item.getNome() << ";"
                << item.getPreco() << ";"
                << item.getPeso() << ";"
                << item.getQuantidade() << std::endl;
        }
    }

    out.close();
}

void Arquivo::carregar(Loja& loja, Personagem& personagem) {
    std::ifstream in(nomeArquivo.c_str());
    if (!in.is_open()) {
        throw std::runtime_error("Nao existem dados salvos");
    }

    std::string linha;
    bool viuLoja = false;

    while (std::getline(in, linha)) {
        if (linha.empty()) {
            continue;
        }

        std::stringstream ss(linha);
        std::string tipo;
        std::getline(ss, tipo, ';');

        if (tipo == "LOJA") {
            if (!viuLoja) {
                loja.limpar();
                viuLoja = true;
            }
            std::string nome, precoStr, pesoStr, qtdStr;
            std::getline(ss, nome, ';');
            std::getline(ss, precoStr, ';');
            std::getline(ss, pesoStr, ';');
            std::getline(ss, qtdStr, ';');
            if (nome.empty() || precoStr.empty() || pesoStr.empty() || qtdStr.empty()) {
                throw std::runtime_error("Dados invalidos no arquivo");
            }

            int preco = atoi(precoStr.c_str());
            double peso = atof(pesoStr.c_str());
            int qtd = atoi(qtdStr.c_str());
            if (preco < 0 || peso < 0 || qtd < 0) {
                throw std::invalid_argument("nao conpativel com valores negativos, voltando ao menu principal");
            }
            if (qtd <= 0) {
                throw std::invalid_argument("Quantidade do item para a loja invalida, voltando ao menu principal");
            }

            loja.adicionarItem(Item(nome, preco, peso, qtd));
            continue;
        }

        if (tipo == "PERSONAGEM") {
            std::string nome, dinheiroStr, pesoMaxStr;
            std::getline(ss, nome, ';');
            std::getline(ss, dinheiroStr, ';');
            std::getline(ss, pesoMaxStr, ';');
            if (dinheiroStr.empty() || pesoMaxStr.empty()) {
                throw std::runtime_error("Dados invalidos no arquivo");
            }

            int dinheiro = atoi(dinheiroStr.c_str());
            double pesoMax = atof(pesoMaxStr.c_str());
            if (dinheiro < 0 || pesoMax < 0) {
                throw std::invalid_argument("nao conpativel com valores negativos, voltando ao menu principal");
            }
            personagem.setDinheiro(dinheiro);
            personagem.setPesoMax(pesoMax);
            (void)nome;
            continue;
        }

        if (tipo == "MOCHILA") {
            std::string nome, precoStr, pesoStr, qtdStr;
            std::getline(ss, nome, ';');
            std::getline(ss, precoStr, ';');
            std::getline(ss, pesoStr, ';');
            std::getline(ss, qtdStr, ';');
            if (nome.empty() || precoStr.empty() || pesoStr.empty() || qtdStr.empty()) {
                throw std::runtime_error("Dados invalidos no arquivo");
            }

            int preco = atoi(precoStr.c_str());
            double peso = atof(pesoStr.c_str());
            int qtd = atoi(qtdStr.c_str());
            if (preco < 0 || peso < 0 || qtd < 0) {
                throw std::invalid_argument("nao conpativel com valores negativos, voltando ao menu principal");
            }

            if (qtd > 0) {
                personagem.mochila().adicionar(Item(nome, preco, peso, qtd));
            }
            continue;
        }
    }

    in.close();
}
