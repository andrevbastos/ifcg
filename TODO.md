# TODO — Aplicações dos estudos de C++ moderno

Este arquivo reúne **possíveis alterações**, não decisões já tomadas. As sugestões relacionam o estudo de matriz/templates com o estudo de C++ moderno (`RAII`, smart pointers, move semantics, lambdas, `optional`, concepts e ranges).

## Decisões arquiteturais antes da implementação

- [ ] Definir quem é o proprietário de cada objeto da cena: aplicação, `Renderer` ou `MeshTree`.
- [ ] Definir se callbacks de `Keys` devem manter os objetos capturados vivos ou apenas observá-los.
- [ ] Escolher uma política de erro consistente: exceções para falhas de inicialização e `std::optional` para ausências esperadas.
- [ ] Decidir entre manter wrappers OpenGL específicos (`VAO`, `VBO`, `EBO`, `Shader`) ou extrair posteriormente um wrapper RAII genérico baseado em traits/templates.
- [ ] Esclarecer o significado de `LoopMode::Concurrent`: o contexto e as chamadas OpenGL devem continuar na main/render thread.

## Prioridade alta — ownership e correção

### 1. Completar o RAII dos recursos OpenGL

Arquivos:

- `include/ifcg/shader/vao.hpp`
- `include/ifcg/shader/vbo.hpp`
- `include/ifcg/shader/ebo.hpp`
- `include/ifcg/shader/shader.hpp`
- respectivas implementações em `src/ifcg/shader/`

- [ ] Inicializar todos os identificadores OpenGL com `0`.
- [ ] Excluir construtor e atribuição por cópia de `VAO`, `VBO`, `EBO` e `Shader`, evitando dois objetos destruírem o mesmo handle.
- [ ] Implementar construtor e atribuição por movimento, transferindo o handle e zerando o objeto movido.
- [ ] Tornar os destruidores responsáveis pela liberação do recurso quando o handle for válido.
- [ ] Substituir a limpeza manual de `Shader::terminate()` por destruição RAII, ou tornar `terminate()` idempotente e usá-lo internamente no destruidor.
- [ ] Revisar `Renderer::setShader()`: atualmente ele invalida o programa mesmo que outro `shared_ptr` ainda mantenha o objeto `Shader` vivo.

Conceitos aplicados: RAII, regra dos cinco, `unique_ptr`/`shared_ptr` e move semantics.

### 2. Garantir que recursos gráficos morram antes do contexto

Arquivos:

- `src/main.cpp`
- `src/ifcg/ifcg.cpp`
- `src/ifcg/components/window.cpp`
- `src/ifcg/components/context.cpp`

- [ ] Destruir todas as `Mesh`, árvores, buffers e shaders antes de destruir a janela/contexto OpenGL.
- [ ] Ajustar os exemplos de `main.cpp`: os `shared_ptr` locais continuam vivos depois de `Engine::terminate()`, podendo executar `glDelete*` sem um contexto válido.
- [ ] Considerar um objeto de sessão RAII para substituir ou encapsular o par manual `Engine::init()`/`Engine::terminate()`.
- [ ] Deixar `Context` como único responsável por `glfwInit()`/`glfwTerminate()`.
- [ ] Deixar `Window` responsável somente por `glfwCreateWindow()`/`glfwDestroyWindow()`.
- [ ] Lançar uma exceção quando a criação da janela ou a inicialização do GLAD falhar, em vez de continuar com `_window == nullptr`.

Conceitos aplicados: RAII, ownership único e tempo de vida por escopo.

### 3. Corrigir o contrato do loop concorrente

Arquivos:

- `include/ifcg/ifcg.hpp`
- `src/ifcg/ifcg.cpp`
- `src/main.cpp`

- [ ] Fazer `Engine::loop()` respeitar `LoopConfig::mode` ou remover `LoopMode` caso ele não seja necessário.
- [ ] Revisar/remover `loopP()`: ele transfere operações de renderização para outra thread e não processa eventos da mesma maneira que `loop()`.
- [ ] Manter geração de dados na worker thread e criação/alteração de objetos OpenGL na main thread.
- [ ] Medir o início do frame no começo da iteração. Atualmente `startTime` e `endTime` são obtidos consecutivamente no fim, portanto o limitador de FPS não mede o frame completo.
- [ ] Reescrever o exemplo assíncrono com `runAsyncThenMain()`: a worker retorna os vetores de vértices/índices e a continuação cria a `Mesh` na main thread.

Conceitos aplicados: lambdas, captura, movimento de resultados e separação de responsabilidades entre threads.

### 4. Tornar `TaskMaster` seguro quando não houver informação de hardware

Arquivo: `include/ifcg/components/task.hpp`

- [ ] Garantir pelo menos uma worker quando `std::thread::hardware_concurrency()` retornar `0` ou `1`.
- [ ] Definir como exceções lançadas por tarefas serão reportadas, evitando que escapem da função da worker.
- [ ] Tornar `verbose` privado ou sincronizar seu acesso caso possa mudar durante a execução.

## Prioridade média — aplicação direta dos recursos estudados

### 5. Aplicar move semantics em `Mesh`

Arquivos:

- `include/ifcg/graphics/mesh.hpp`
- `src/ifcg/graphics/mesh.cpp`

- [ ] Mover `vertices` e `indices` recebidos por valor para `_vertices` e `_indices`, evitando as cópias atuais.
- [ ] Definir explicitamente a política de cópia, movimento e atribuição de `Mesh` depois que os wrappers OpenGL se tornarem move-only.
- [ ] Preservar a cópia profunda usada por `duplicate()`, criando novos buffers OpenGL.
- [ ] Avaliar retorno por `std::span<const Vertex>` e `std::span<const GLuint>` nos getters para evitar cópias completas dos vetores.

Conceitos aplicados: cópia profunda, move semantics e interfaces de ranges contíguos.

### 6. Usar `std::optional` onde a ausência é parte normal do resultado

Arquivos candidatos:

- `src/ifcg/shader/shader.cpp`
- `include/ifcg/components/renderer.hpp`
- `include/ifcg/graphics/meshTree.hpp`

- [ ] Fazer a leitura de arquivo de shader retornar `std::optional<std::string>` em vez de usar string vazia como sentinela de erro.
- [ ] Avaliar `std::optional<GLuint>` para consulta do shader ativo, em vez de retornar `0` silenciosamente.
- [ ] Evitar desreferenciar `_camera` sem verificação em `Renderer::getCamera()`; considerar `std::optional<std::reference_wrapper<Camera>>` para uma consulta não proprietária.
- [ ] Avaliar uma consulta não proprietária em `MeshTree`, como `std::optional<std::reference_wrapper<MeshBase>>`, caso `getChild()` não deva transferir/compartilhar ownership.

Observação: não usar `optional<shared_ptr<T>>` sem necessidade, pois o próprio `shared_ptr` nulo já representa ausência.

### 7. Revisar o uso de smart pointers na cena

Arquivos:

- `include/ifcg/components/renderer.hpp`
- `include/ifcg/graphics/meshTree.hpp`
- `include/ifcg/components/keys.hpp`
- `src/main.cpp`

- [ ] Confirmar se `Renderer` e `MeshTree` realmente compartilham ownership ou se algum ponto poderia usar `unique_ptr`.
- [ ] Capturar `weak_ptr` nos callbacks de teclado quando o callback não deva prolongar a vida da cena.
- [ ] Fazer o callback usar `lock()` e ignorar a ação quando o objeto já tiver sido destruído.
- [ ] Se forem adicionadas referências de filho para pai no scene graph, fazê-las com `weak_ptr` para impedir ciclos.
- [ ] Considerar um token/handle retornado por `addKeyCallback()` para permitir remover callbacks explicitamente.

### 8. Restringir templates com concepts

Arquivos:

- `include/ifcg/components/task.hpp`
- `include/ifcg/ifcg.hpp`

- [ ] Restringir `TaskMaster::addTask()` e `Engine::runAsync()` a callables invocáveis sem argumento ou com `std::stop_token`.
- [ ] Restringir `runOnMainThread()` a callables compatíveis com `void()`.
- [ ] Em `runAsyncThenMain()`, validar em compilação se a continuação aceita o resultado produzido pela worker.
- [ ] Usar `std::invocable`, `std::invoke_result_t` e cláusulas `requires` para produzir erros de compilação mais claros.

Conceitos aplicados: templates, concepts, type traits e despacho com `if constexpr`.

### 9. Usar ranges apenas onde melhorarem a intenção

Arquivos candidatos:

- `src/ifcg/components/renderer.cpp`
- `src/ifcg/components/keys.cpp`
- `src/ifcg/graphics/meshTree.cpp`

- [ ] Trocar `std::find` por `std::ranges::find` em `Renderer::removeMesh()`.
- [ ] Avaliar `std::erase`/`std::erase_if` para remoções da fila de renderização.
- [ ] Evitar buscas duplicadas com `count()` seguido de `operator[]` nos mapas de callbacks; usar `find()` e structured bindings.
- [ ] Manter loops numéricos de geração geométrica quando forem mais claros que uma composição de views.

Conceitos aplicados: ranges, algoritmos e structured bindings.

### 10. Aplicar a ideia de índices multidimensionais na geração da esfera

Arquivo: `src/ifcg/graphics/primitives/sphere.cpp`

- [ ] Extrair a conversão `(anel, segmento) -> índice linear` para uma função nomeada e testável.
- [ ] Usar `std::size_t` de forma consistente e validar `precision` antes de divisões e alocações.
- [ ] Reservar previamente `(precision + 1) * precision` vértices e `precision * precision * 6` índices.
- [ ] Considerar um utilitário template de grid multidimensional somente se a mesma indexação aparecer em outras primitivas.

Conceitos aplicados: linearização multidimensional do estudo de `Matrix`, tipos de tamanho e templates reutilizáveis.

## Prioridade baixa — qualidade da API

- [ ] Marcar resultados relevantes com `[[nodiscard]]`, por exemplo consultas de estado, `duplicate()` e funções de busca.
- [ ] Receber `shared_ptr` por valor e mover para o armazenamento quando a função passar a compartilhar ownership; usar referência constante quando apenas consultar/remover.
- [ ] Usar `std::clamp` nas operações de cor de `Vertex` para tratar também valores abaixo de `0` ou acima de `1` após multiplicações negativas.
- [ ] Evitar `using namespace` em headers de `VAO`, `VBO`, `EBO` e `Shader`, impedindo poluição do namespace dos consumidores.
- [ ] Colocar `Vertex`, `Priority` e `TaskMaster` no namespace `ifcg` para manter a API consistente.
- [ ] Substituir casts C-style e `NULL` por `static_cast`, `reinterpret_cast` quando necessário e `nullptr`.

## Testes sugeridos

- [ ] Testes de compilação garantindo que handles OpenGL não são copiáveis e são movíveis.
- [ ] Teste da transferência de handle: o objeto movido deve ficar com ID `0`.
- [ ] Testes para shader inexistente, janela inválida e acesso sem câmera configurada.
- [ ] Testes da cópia profunda de `Mesh` e `MeshTree`.
- [ ] Testes da linearização dos índices da esfera em precisões pequenas.
- [ ] Testes de `TaskMaster` com tarefas sem argumento, com `stop_token`, diferentes prioridades e exceções.

## Evitar aplicação artificial dos estudos

- [ ] Não substituir `glm::mat4` por uma matriz própria: GLM já fornece a representação e integração esperadas pelo OpenGL.
- [ ] Não converter todo loop em ranges se a versão imperativa for mais legível.
- [ ] Não trocar automaticamente todo `shared_ptr` por `unique_ptr`; primeiro documentar o ownership desejado.
- [ ] Não criar um wrapper OpenGL template genérico antes de estabilizar e testar os wrappers RAII específicos.
