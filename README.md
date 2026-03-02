*This project has been created as part of the 42 curriculum by dhde-lim*

# get_next_line

## 📖 Descrição

O projeto **get_next_line** consiste na implementação de uma função capaz de ler um arquivo linha por linha a partir de um *file descriptor*.

A cada chamada, a função retorna a próxima linha do arquivo, incluindo o `\n` quando presente, mantendo o estado da leitura entre execuções.

O projeto reforça conceitos essenciais como:

* Alocação dinâmica de memória
* Uso de variáveis estáticas
* Manipulação de strings
* Controle fino de buffers
* Gerenciamento manual de memória

---

## ⚙️ Protótipo

```c
char	*get_next_line(int fd);
```

---

## 🛠️ Instruções

### Compilação

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line.c get_next_line_utils.c
```

### Exemplo de uso

```c
int fd = open("arquivo.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)))
{
	printf("%s", line);
	free(line);
}
close(fd);
```

---

## 🧠 Algoritmo e Estrutura

A implementação segue três etapas principais:

1. **Leitura incremental** com `read` utilizando um buffer de tamanho `BUFFER_SIZE`.
2. **Armazenamento estático** do conteúdo restante entre chamadas.
3. **Extração da linha** até `\n`, mantendo o restante para a próxima execução.

O gerenciamento de memória garante:

* Liberação correta dos buffers
* Ausência de vazamentos
* Tratamento de erros de leitura
* Funcionamento com qualquer `BUFFER_SIZE > 0`

---

## 📚 Recursos

* `man 2 read`
* Norm da 42
* Subject oficial do projeto
* Documentação da linguagem C

### Uso de IA

A IA foi utilizada como apoio conceitual para revisão de lógica, organização estrutural e verificação de conformidade com a Norma. Toda a implementação foi validada manualmente.

---

## 📂 Estrutura

```
get_next_line.c
get_next_line_utils.c
get_next_line.h
README.md
```
