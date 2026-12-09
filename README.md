# Nome do sistema

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Uma frase dizendo o que o sistema faz. A descrição completa está em
`DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```
para compilar os testes, so trocar o numero do cerario:
```bash
./sistema < exemplos/cenario1.txt
```
Se o comando mudar, atualize esta seção. Na correção eu vou usar o que
estiver escrito aqui.

## Onde uso a STL

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

| Onde | O quê | Por quê |
| loja | map<string, Item> |para facilitar a busca diretamente pelo nome do item|
|Inventario |list<Item>|para ser mais facil tirar e colocar os itens sem peocupar em os itens seren copiados e andarem |
|Inventario com o adicionar e remover1|std::find|verifica se o item ja existe na lista para entao adicionar ou remover |
|Item|operator==|ajuda o std::find a funcionar|
## Como usei a IA

Escreva com as suas palavras:

- Modelo usado: opencode big pickle
- Um pedido que deu certo, e por que você acha que deu certo: a implementaçao do dados.txt para salvar os arquivos acredito que tenha sido muito bem aplicada funcionando muito bem logo de cara.
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: toda a parte da interface, mesmo eu pedindo de um geito que eu achava que estava bem explicado, ela foi gerada com diversos erros de qualidade de vida
- Uma coisa que a IA sugeriu e você recusou, e por quê: 


# Evolução


# Arquivo
- O que pedi à IA: uma analise atual do codgo listando os pontos de analise e se o salvamanto ja estava de acordo com as diretrises, ja que eu ja tinha inplementado a funcionalidade de inplementar e carregar
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio
diferente?): ela implementou de uma forma que o programa ficava com uma funcionalidade truncada, ja que nao tem como meu programa começar "vazio", ja que ele precisa de uma loja padrao, por isso pedi que ela acrecentassse uma primeira opçao de continuar cessao ou nova cessao, para que antes de tudo houvesse a escolha, e em nova cessao, fosse carregado nao um arquivo vazio mas a loja padrao com os itens pre selecionados.

# Exceções
- O que pedi à IA: pedi para ter uma analise de como hoje eram tratados os erros atualmente, e depois pedi a implementaçao do tratamento com o try,catch e throw dada as condiçoes da explicaçao do exercicio.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê): o throw faz o lançamento sem a presença de cin e cout so retornando as mensagens de erro, o try e catch que so esta aplicado no main, esta tratando dos erros e ao encontrar exibindo a mensagem de erro, e o usuario so ve as messagens de erro com o e.what + o alerta de volta ao menu principal.

# Revisão
- O que a IA apontou, e os dois problemas que corrigi: varios trechos no codgo onde era possivel adicionar, nomes invalidos, numeros negativos entre outras coisas. Corrigi uma leva de problemas envolvendo isso na primeira leva de correçao, e na segunda apareceu mais um desse mesmo estilo, com o ADM conseguindo adicionar um item com uma string em sua quantidade, sem mostrar o erro.
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só
acertou, uma coisa que ela errou): ela deu varias mudanças validas das quais tentei corrigir todas, as que eu nao aceitei foram so de formataçao dos avisos de erro.
