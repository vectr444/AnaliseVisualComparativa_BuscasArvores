# SA2 - Análise Visual e Comparativa de Buscas e Árvores

**Integrantes do Grupo:**
- Juan Carlos Simões Soares

---

## 1. Descrição do Projeto
Este projeto implementa uma comparação prática de desempenho e número de comparações entre três algoritmos de busca:
- **Busca Sequencial** em vetor.
- **Busca Binária** em vetor ordenado.
- **Busca em Árvore Binária de Busca (BST)**.

O objetivo é demonstrar que a eficiência da BST depende diretamente da ordem de inserção dos dados (ordenados vs. embaralhados) e observar os casos em que a árvore degenera em uma lista ligada.

---

## 2. Como Compilar e Executar

Este projeto requer o compilador GCC. No Windows, recomenda-se o uso do MinGW via terminal.

### Passo 1: Abrir o terminal
Abra o terminal e navegue até a pasta raiz do projeto (`AnaliseVisualComparativaBuscasArvores`).

### Passo 2: Compilar
Utilize o comando `make` para compilar o código:
```bash
make
```

### Passo 3: Executar
Se estiver no Windows (PowerShell/CMD):
```bash
.\experimento.exe
```

Isso executará os testes em lotes e gerará o arquivo `resultados.csv` na pasta `resultados/`.

*Nota: O experimento de 1 Bilhão de elementos consumirá muita memória e a ordenação poderá demorar alguns minutos. A geração da árvore para 1 Bilhão de elementos ordenados é pulada automaticamente, pois degeneraria e demoraria muitas horas/dias para terminar na prática, comportando-se exatamente como uma busca sequencial.*

---

## 3. Resultados

Os resultados detalhados (incluindo número de comparações e tempo) estarão no arquivo `resultados/resultados.csv`. 
Abaixo está o resumo dos conceitos demonstrados:

### Gráficos
Para visualizar os gráficos, basta abrir os seguintes arquivos HTML em qualquer navegador (eles utilizam a biblioteca Chart.js):
- `resultados/grafico_comparacoes.html`
- `resultados/grafico_altura_arvore.html`

*(As imagens PNG equivalentes, `grafico_comparacoes.png` e `grafico_altura_arvore.png`, também podem ser encontradas na pasta caso tenham sido geradas externamente a partir dos HTMLs).*

---

## 4. Análise Crítica

### 1. Qual algoritmo teve menos comparações na maioria dos testes?
A **Busca Binária** teve, de forma consistente, o menor número de comparações, executando a busca em tempo $O(\log n)$. Em vetores de 1 milhão de elementos, encontrava o dado em aproximadamente 20 comparações no máximo.

### 2. A busca em árvore foi sempre melhor que a busca sequencial? Explique.
**Não.** Quando a árvore foi criada com dados já ordenados, ela sofreu o que chamamos de *degeneração*. Todos os novos nós eram inseridos à direita, formando essencialmente uma lista encadeada. Nesse cenário, o número de comparações na árvore foi idêntico ao da busca sequencial ($O(n)$). A busca na árvore só é superior quando ela está razoavelmente balanceada (dados embaralhados), aproximando-se do tempo logarítmico.

### 3. O que aconteceu com a árvore quando os valores foram inseridos em ordem crescente?
A árvore ficou "puxada" para um único lado (o direito), tornando-se **degenerada**. Em vez de assemelhar-se a uma árvore ramificada, tornou-se uma linha reta. A sua altura, em vez de ser na casa dos $\log_2(n)$, passou a ser exatamente igual a $n$ (número de elementos).

### 4. Por que a altura da árvore influencia diretamente a quantidade de comparações?
Na busca em uma BST, o caminho percorrido da raiz até o nó desejado (ou até um ponteiro nulo, caso não exista) é, no pior dos casos, igual à altura da árvore. Cada descida para um nível inferior representa uma comparação. Logo, se a altura da árvore é $h$, a busca precisará de no máximo $h$ comparações.

### 5. Por que a busca binária exige dados ordenados?
A busca binária se baseia no princípio da divisão e conquista. Ela olha o elemento do meio e sabe que, se o valor procurado for menor, ele *obrigatoriamente* tem que estar na metade esquerda. Se os dados não estiverem ordenados, essa lógica matemática cai por terra, pois números menores ou maiores poderiam estar em qualquer lugar, exigindo que se olhasse tudo (busca sequencial).

### 6. Qual estrutura você escolheria para um sistema que precisa buscar dados com frequência? Justifique.
Se os dados forem **estáticos** (não há inserções/remoções constantes), escolheria um vetor ordenado e **Busca Binária**. O armazenamento é sequencial em memória (o que beneficia o cache do processador) e a busca é extremamente rápida $O(\log n)$. 
Se houver **inserções frequentes**, usar um vetor ordenado é muito custoso, pois exige mover os elementos após a inserção. Nesse caso, a **Árvore Binária de Busca** (idealmente balanceada, como AVL ou Red-Black) seria a melhor escolha, oferecendo busca, inserção e remoção em tempo médio $O(\log n)$.

### 7. Qual é a relação entre esta atividade e o uso de índices em bancos de dados?
Os índices em bancos de dados (como os B-Trees, que são uma variação das árvores de busca) servem exatamente o propósito estudado: evitar varreduras sequenciais completas (*Full Table Scans*, equivalentes à nossa Busca Sequencial). Manter um índice estruturado em forma de árvore balanceada permite que o banco de dados encontre registros entre milhões ou bilhões de linhas realizando apenas algumas dezenas de comparações.

### 8. O que uma árvore balanceada resolveria neste experimento?
Uma árvore auto-balanceada (como AVL ou Red-Black) corrigiria o problema estrutural ao receber dados ordenados. Durante a inserção em ordem, ela efetuaria "rotações" de nós, espalhando os galhos e impedindo a degeneração. Assim, a altura da árvore permaneceria obrigatoriamente próxima a $\log_2(n)$ mesmo se alimentada sequencialmente, garantindo eficiência na busca $O(\log n)$ em todos os casos testados.
