#include <stdexcept>
#include "Adm.hpp"

Adm::Adm()
    : senha("123456") {
}

void Adm::autenticar(const std::string& senhaDigitada) const {
    if (senhaDigitada != senha) {
        throw std::invalid_argument("Senha incorreta");
    }
}

void Adm::adicionar(Loja& loja, const Item& novo) {
    if (novo.getNome().empty()) {
        throw std::invalid_argument("Nome vazio");
    }
    if (novo.getPreco() < 0) {
        throw std::invalid_argument("Preco invalido");
    }
    if (novo.getPeso() < 0) {
        throw std::invalid_argument("Peso invalido");
    }
    if (novo.getQuantidade() <= 0) {
        throw std::invalid_argument("Quantidade do item para a loja invalida");
    }
    if (loja.existe(novo.getNome())) {
        loja.aumentarEstoque(novo.getNome(), novo.getQuantidade());
        return;
    }
    loja.adicionarItem(novo);
}

void Adm::tirar1(Loja& loja, const std::string& nome) {
    loja.baixarEstoque(nome);
}

void Adm::removerTudo(Loja& loja, const std::string& nome) {
    if (!loja.existe(nome)) {
        throw std::invalid_argument("Item nao encontrado na loja");
    }
    loja.removerItem(nome);
}
