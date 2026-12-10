# Documentação Técnica: Camada de Domínio (`paciente.h` e `paciente.c`)

Este documento detalha a estrutura, as funções e as decisões de engenharia de software aplicadas nos arquivos `include/paciente.h` e `src/paciente.c` do **Sistema de Triagem e Atendimento Hospitalar**.

---

## 1. Papel Arquitetural do Módulo

O módulo `paciente` representa a **Camada de Domínio** da aplicação. Ele define o que é um paciente no sistema, quais são seus estados clínicos possíveis, como validar seus dados e como classificar sua gravidade segundo o Protocolo de Manchester.

### Por que essa separação existe?
* **Independência de Interface (CLI):** Nenhuma função de validação ou cálculo de risco depende de `scanf` ou `fgets`. Se o projeto ganhar uma interface gráfica ou leitura em lote no futuro, a regra de negócio já está pronta.
* **Fonte Única da Verdade:** Todos os outros módulos (`estruturas.c`, `arquivo.c`, `ui.c` e `main.c`) importam `paciente.h` para falar a mesma língua sobre tipos de dados e constantes.

---

## 2. Análise do Contrato Público (`include/paciente.h`)

### 2.1. Guardas de Inclusão (`#ifndef PACIENTE_H`)
Evitam que o compilador processe o mesmo cabeçalho mais de uma vez caso dois arquivos `.c` ou `.h` incluam `paciente.h` indiretamente, prevenindo erros de redefinição de tipos.

### 2.2. Enumerações (`enum`)
Em vez de usar números soltos no código (os chamados *números mágicos*, como `1`, `2`, `3`), utilizamos tipos enumerados que dão semântica e segurança de tipo:
* **`NivelRisco`:** Define as 4 prioridades do Protocolo de Manchester (`RISCO_VERMELHO = 1` até `RISCO_AZUL = 4`). A ordem numérica crescente representa gravidade decrescente, o que facilita comparações matemáticas (`novo < atual`).
* **`StatusPaciente`:** Controla o ciclo de vida do paciente na unidade (`STATUS_AGUARDANDO`, `STATUS_EM_ATENDIMENTO` e `STATUS_ATENDIDO`).
* **`TipoDocumento`:** Discrimina qual campo da `union` está ativo no momento (`DOC_CPF` ou `DOC_SUS`).

### 2.3. União (`union DocumentoPaciente`)
```c
typedef union {
    char cpf[15];
    char cartao_sus[20];
} DocumentoPaciente;
```
* **Por que `union` e não dois campos na `struct`?** Um paciente informa CPF **ou** Cartão SUS no cadastro, nunca os dois simultaneamente. Na `union`, ambos os campos compartilham o mesmo endereço de memória (ocupando apenas o tamanho do maior campo, `20 bytes`, em vez de `15 + 20 = 35 bytes`), além de demonstrar o uso adequado de união discriminada (*tagged union*) junto com `TipoDocumento`.

### 2.4. Estrutura Principal (`struct Paciente`)
Agrupa todos os atributos coesos de uma entidade `Paciente` (`id`, `nome`, `idade`, `tipo_doc`, `doc`, `risco`, `status`), eliminando os antigos vetores paralelos da Fase 1 e facilitando a passagem por ponteiro (`const Paciente *`) e a alocação dinâmica na Fase 3.

---

## 3. Análise da Implementação (`src/paciente.c`)

### 3.1. Encapsulamento da Tabela de Sintomas (`static const`)
```c
typedef struct {
    const char *nome;
    NivelRisco risco;
} SintomaClinico;

static const SintomaClinico TABELA_SINTOMAS[] = { ... };
```
* **`SintomaClinico` dentro do `.c`:** Como nenhum outro módulo precisa manipular essa estrutura diretamente, ela fica oculta em `paciente.c` (*Information Hiding*).
* **`static`:** Restringe a visibilidade da variável apenas a este arquivo, evitando colisões de nomes no *linker*.
* **`const`:** Coloca os dados em memória somente leitura (`.rodata`), impedindo alterações acidentais em tempo de execução e evitando que o array seja recriado na pilha (*stack*) a cada chamada de função.
* **`TOTAL_SINTOMAS` automático:** Calculado com `sizeof(TABELA_SINTOMAS) / sizeof(TABELA_SINTOMAS[0])` em tempo de compilação. Se novos sintomas forem adicionados à tabela, o sistema se ajusta sozinho.

### 3.2. Normalização Segura de Strings (`normalizar_minusculas`)
* Converte a entrada do usuário para letras minúsculas antes de comparar com `strcmp`, evitando que `"Febre"` ou `"FEBRE"` sejam rejeitados por diferença de caixa.
* Utiliza `while (i + 1 < tam_destino && origem[i] != '\0')` para garantir espaço para o terminador nulo `\0` (proteção contra *buffer overflow*).
* Aplica o *cast* `(unsigned char)origem[i]` antes de chamar `tolower()`, evitando comportamento indefinido (*Undefined Behavior*) caso o usuário digite caracteres acentuados (que possuem valor negativo em `char` assinado).

### 3.3. Avaliação Clínica (`paciente_avaliar_sintoma` e `paciente_mais_grave`)
* **`paciente_avaliar_sintoma`:** Recebe `int *encontrado` como parâmetro de saída. Em C, isso permite que o retorno da função seja estritamente do tipo `NivelRisco`, sem precisar inventar valores inválidos como `0` ou `-1` para indicar erro. Também valida `encontrado != NULL` e `sintoma != NULL` antes de acessar a memória.
* **`paciente_mais_grave`:** Retorna `(novo < atual) ? novo : atual`. Como `RISCO_VERMELHO` vale `1` e `RISCO_AZUL` vale `4`, o menor número sempre corresponde ao quadro clínico mais urgente.

### 3.4. Getters Controlados para a Interface
* **`paciente_total_sintomas_conhecidos()`** e **`paciente_obter_nome_sintoma(int indice)`:** Permitem que a camada de interface (`ui.c`) exiba dinamicamente na tela todos os sintomas reconhecidos pelo sistema sem violar o encapsulamento da `TABELA_SINTOMAS`. O retorno `const char *` impede que a UI modifique o texto original.

### 3.5. Validação Defensiva (`paciente_validar_dados`)
Atua como barreira de integridade antes de qualquer inserção no sistema ou carregamento de arquivo:
* Verifica ponteiros nulos (`NULL`) e strings vazias (`[0] == '\0'`).
* Garante que `tipo_doc`, `idade` (`0` a `130`) e `risco` (`RISCO_VERMELHO` a `RISCO_AZUL`) estejam dentro dos domínios válidos.

### 3.6. Exibição Formatada (`paciente_exibir_resumo`)
* Recebe `const Paciente *paciente`: passar por ponteiro evita copiar toda a `struct` na memória, enquanto o modificador `const` garante ao compilador que a função apenas lê os dados sem alterá-los.
* Utiliza o operador ternário para selecionar o rótulo (`"Cartão SUS"` ou `"CPF"`) e o respectivo campo da `union` (`doc.cartao_sus` ou `doc.cpf`).
* Utiliza `switch / case` sobre os enums `risco` e `status` para mapear cada constante ao seu texto legível.

---

