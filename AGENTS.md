# Diretrizes do Projeto

Este projeto segue C++11, programação modular em `include/` e `src/`, uso da STL e foco na lógica/estrutura separada da interface.

## Trabalho final (arquivo, exceções e revisão)
Arquivo de texto com <fstream> e exceções com <stdexcept> passam a ser
permitidos (`invalid_argument` e `runtime_error`). Não crie tipos de
exceção novos.
A leitura e a escrita de arquivo ficam numa classe própria. As outras
classes não abrem arquivo.
`throw` nas classes do sistema; `try`/`catch` somente na interface (menu).
Quando o estudante pedir uma revisão, não edite nenhum arquivo: liste os
problemas com o arquivo e a linha.
Não altere a seção "Evolução" do README.md. Ela é escrita pelo
estudante.
```[cite: 8]

Para adicionar no GitHub:
1. Clique em **Add file** > **Create new file** na raiz do repositório.
2. Digite `AGENTS.md` no nome do arquivo.
3. Cole o conteúdo acima e faça o commit com a mensagem `docs: adiciona AGENTS.md com regras da unidade 3`[cite: 8].
