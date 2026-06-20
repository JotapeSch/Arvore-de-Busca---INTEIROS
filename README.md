# Árvore Binária de Busca - Manipulação em Memória e Arquivo Binário

Este projeto é uma implementação completa de uma Árvore Binária de Busca (BST) em linguagem C para ambientes Linux. Ele engloba operações clássicas de estrutura de dados e manipulação de arquivos binários utilizando alocação de bits.

**Desenvolvido por:** João Pedro Schons  
**Instituição:** Universidade Estadual de Mato Grosso do Sul (UEMS) - Ciência da Computação  

## 📌 Sobre o Projeto

O programa permite a criação, manipulação e persistência de uma árvore binária interativa. As operações de árvore garantem a integridade da estrutura, com destaque para a remoção de nós implementada rigorosamente segundo o algoritmo *Tree-Delete* (CLRS / Cormen), utilizando substituição de subárvores e manipulação direta de ponteiros duplos, sem o uso de ponteiros para o nó pai na `struct`.

### ⚙️ Requisitos do Sistema e Dependências
* Sistema Operacional: **Linux** (Testado em distribuições baseadas em Debian/Ubuntu e Fedora).
* Compilador: **GCC**
* Ferramenta de build: **Make**
* Biblioteca gráfica de terminal: **ncurses** (Obrigatória para a impressão visual da árvore).

Para instalar a dependência `ncurses` (caso não possua):
* **Ubuntu/Debian:** `sudo apt-get install libncurses5-dev libncursesw5-dev`
* **Fedora:** `sudo dnf install ncurses-devel`

## 📂 Estrutura de Diretórios

O projeto foi modularizado para facilitar a manutenção e compilação:

```text
📦 arvore-binaria
 ┣ 📂 bin/       # Contém o executável final gerado após a compilação
 ┣ 📂 include/   # Arquivos de cabeçalho (.h)
 ┃ ┣ 📜 arvore.h
 ┃ ┗ 📜 print-ab.h
 ┣ 📂 obj/       # Arquivos objeto (.o) gerados durante o build
 ┣ 📂 src/       # Código fonte principal (.c)
 ┃ ┣ 📜 main.c
 ┃ ┗ 📜 arvore.c
 ┣ 📜 Makefile   # Script de automação de compilação
 ┗ 📜 README.md  # Esta documentação
