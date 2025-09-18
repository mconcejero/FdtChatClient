# FDT Chat Client (Qt 6.9 + QML)

## Requisitos
- Qt 6.9 con módulos: Quick, Qml, Network, Sql
- LM Studio sirviendo API OpenAI-compatible (ej. http://127.0.0.1:1234/v1)

## Abrir en Qt Creator
1. File > Open File or Project… -> `CMakeLists.txt`
2. Elige kit Desktop Qt 6.9
3. Build & Run

## Uso
- Sidebar -> + Nuevo hilo
- Enviar mensaje -> se guarda en SQLite y llama a /v1/chat/completions (stream)
- Ajustes -> cambia endpoint, apiKey y model

## Notas
- DB en QStandardPaths::AppDataLocation -> fdt_chatclient.sqlite
- Se crea proyecto raíz "Root" automáticamente

## Próximas iteraciones
- Árbol de proyectos/hilos (QAbstractItemModel + CRUD completo)
- Memoria semántica auto por proyecto (embeddings /v1/embeddings)
- RAG por proyecto con indexado de ficheros