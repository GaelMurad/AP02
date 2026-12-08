# Construtor de Slides — Lista Duplamente Encadeada em C + Interface Web em Python

- **Aluno(a):** _(coloque seu nome aqui)_
- **Estrutura de dados:** Lista duplamente encadeada (implementada em C com `malloc`/`free` e ponteiros)
- **Aplicação prática:** Construtor de apresentação de slides (estilo PowerPoint)
- **Modalidade de demonstração:** Modalidade 2 (Web com CPython/`ctypes`) — a Modalidade 1 (terminal) também funciona

## O que a aplicação faz

Cada slide (título, texto e endereço de imagem) é um nó da lista. Como a lista é duplamente encadeada, dá para andar nos dois sentidos:

| Ação na tela | Função em C | Uso da lista |
|---|---|---|
| Adicionar slide | `adicionar_slide` | insere no final |
| Próximo / Anterior | `avancar` / `retroceder` | segue `proximo` / `anterior` |
| Clicar na lista lateral | `ir_para_posicao` | percorre a lista até a posição |
| Mover para frente / trás | `mover_para_frente` / `mover_para_tras` | troca o conteúdo com o vizinho |
| Remover slide | `remover_slide_atual` | religa os vizinhos e dá `free` |
| Editar slide | `editar_slide_atual` | altera o nó atual |
| Títulos na lateral | `titulo_na_posicao` | percorre a lista |
| Lista vazia? | `esta_vazia` | consulta |

## Arquivos

```
lista.h              struct e protótipos das funções
lista.c              implementação da lista em C
main.c               teste da lista no terminal (Modalidade 1)
app.py               interface web em Python (Flask + ctypes)
templates/index.html página HTML
```

## Como compilar e executar

### Modalidade 1 — Terminal (somente C)

```bash
gcc main.c lista.c -o slides
./slides          # no Windows: slides.exe
```

### Modalidade 2 — Web (Python + C)

1. Instale o Flask:
   ```bash
   pip install flask
   ```
2. Compile o C como biblioteca dinâmica:
   - Linux / macOS:
     ```bash
     gcc -shared -fPIC -o liblista.so lista.c
     ```
   - Windows (MinGW):
     ```bash
     gcc -shared -o lista.dll lista.c
     ```
3. Rode o servidor:
   ```bash
   python app.py
   ```
4. Abra no navegador: http://127.0.0.1:5000

## Como o Python conversa com o C

O `app.py` carrega a biblioteca com `ctypes.CDLL`, informa os tipos das funções (`argtypes` e `restype`) e chama as funções em C diretamente. A lista fica na memória do C; o Python só chama as funções e mostra o resultado na página.

## Observações

- Cada campo de texto aceita até 255 bytes.
- A imagem é informada por URL (ex.: `https://...`). Para imagens locais, coloque o arquivo na pasta `static/` e use `/static/nome.png`.
- Os dados ficam só na memória: ao parar o servidor, os slides são perdidos.
