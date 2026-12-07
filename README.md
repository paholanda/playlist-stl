# Sistema de Playlist e Biblioteca de Músicas

Atividade da Unidade 2 - Linguagem de Programação I.

## Como Compilar:

Para compilar o projeto em C++11, execute no terminal na raiz do repositório:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema

```
## Onde uso a STL:

1. std::map<int, Musica> (em Biblioteca.hpp): Utilizado para guardar e indexar o catálogo de músicas de maneira eficiente através da chave única que é o ID da música.

2. std::set <std::string> (em Biblioteca.hpp): Armazena os géneros musicais únicos sem permitir duplicatas.

3. std::list<Musica> (em Playlist.hpp): Utilizado para gerenciar a sequência de faixas de uma playlist, permitindo inserções sequenciais.

4. std::sort (em Biblioteca.cpp): Utilizado para ordenar a lista do catálogo pelo título da música, fazendo uso direto do operador < sobrescrito na classe Musica.

## Onde uso a IA:

A Inteligência Artificial foi utilizada para auxiliar na estruturação e modularização do código em arquivos .hpp e .cpp, garantir o tratamento correto dos erros de leitura do buffer do cin e assegurar que as regras de C++11 fossem seguidas sem vazamento de memória.

## Evolução

### Arquivo
O que pedi à IA: Pedi para propor uma classe separada para salvar e carregar os dados em arquivo de texto usando `;` como separador e guardando o ID das músicas nas playlists, sem mexer no resto antes de eu ver.
O que encontrei ao ler o código: Ficou bem separado na classe `Arquivo`, salvando as linhas com `M` e `P` e lançando `runtime_error` quando o arquivo não abre ao carregar. Na leitura, ele lê linha por linha com `std::getline` e `std::stringstream`, converte os números com `std::stoi` e monta a biblioteca de novo.

### Exceções
O que pedi à IA: Pedi para trocar os retornos `bool` de erro na `Biblioteca` por `invalid_argument`, usar `runtime_error` em falha de arquivo e deixar os `try`/`catch` na `Interface`, tratando texto onde deveria ser número com `std::stoi`.
O que encontrei ao ler o código: Os erros são lançados na `Biblioteca` e no `Arquivo`, e tratados com `catch (const std::exception& e)` dentro da `Interface` sem derrubar o programa. Quando digito letra em campo numérico, o `lerInteiro` pega o erro e pede o número de novo.

### Revisão
O que a IA apontou, e os dois problemas que corrigi: A revisão apontou que dava pra passar duração menor ou igual a zero, campos vazios ou repetidos no cadastro e entradas misturadas na leitura numérica. Corrigi as validações em `cadastrarMusica` e `criarPlaylist` (lançando `invalid_argument`) e ajustei o `lerInteiro` para rejeitar sobra de caracteres.
Um problema que a IA apontou e eu não corrigi, e por quê: Sugeriram adicionar busca parcial por trecho do título e ordenação por artista, mas deixei de fora porque não era o foco da descrição do sistema e só deixaria o código maior sem necessidade.
