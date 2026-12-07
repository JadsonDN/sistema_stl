#include <stdexcept>
#include "Personagem.hpp"

Personagem::Personagem(std::string nome, int dinheiro, double pesoMax)
    : nome(nome), dinheiroAtual(dinheiro), pesoMaximo(pesoMax) {
}

std::string Personagem::getNome() const {
    return nome;
}

int Personagem::dinheiro() const {
    return dinheiroAtual;
}

double Personagem::pesoMax() const {
    return pesoMaximo;
}

double Personagem::pesoAtual() const {
    return inventario.pesoTotal();
}

void Personagem::comprar(Loja& loja, const std::string& nome) {
    Item item;
    if (!loja.buscar(nome, item)) {
        throw std::invalid_argument("Item nao encontrado");
    }
    if (item.getPreco() > dinheiroAtual) {
        throw std::invalid_argument("Saldo insuficiente");
    }
    if (pesoAtual() + item.getPeso() > pesoMaximo) {
        throw std::invalid_argument("Peso limite excedido");
    }

    dinheiroAtual -= item.getPreco();
    loja.baixarEstoque(nome);
    Item comprado(item.getNome(), item.getPreco(), item.getPeso(), 1);
    inventario.adicionar(comprado);
}

void Personagem::descartar(const std::string& nome) {
    inventario.remover1(nome);
}

const Inventario& Personagem::mochila() const {
    return inventario;
}

Inventario& Personagem::mochila() {
    return inventario;
}

void Personagem::setDinheiro(int valor) {
    dinheiroAtual = valor;
}

void Personagem::setPesoMax(double valor) {
    pesoMaximo = valor;
}
