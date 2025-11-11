# APS 2 - Rede Social

Um projeto em C++ orientado a objetos, desenvolvido com base no diagrama UML da Atividade 05 – Diagrama de Classes.
O foco é demonstrar a estruturação das classes e relacionamentos, não a implementação completa de todas as funcionalidades.

![Diagrama de classes](Atividade5.png)

## Organização dos Arquivos

```bash
├── include/
│   ├── Comment.h
│   ├── Group.h
│   ├── Message.h
│   ├── Post.h
│   ├── Profile.h
│   └── User.h
├── src/
│   ├── Comment.cpp
│   ├── Group.cpp
│   ├── Message.cpp
│   ├── Post.cpp
│   ├── Profile.cpp
│   └── User.cpp
├── aps2.exe
├── Atividade5.png
├── main.cpp
└── README.md

```

## Compilação e Execução

### Pré-requisitos

- Compilador compatível com C++17 ou superior.
- Sistema operacional: Linux, macOS ou Windows (via MSYS2, MinGW ou WSL).

### Compilar

```bash
g++ -g main.cpp src/*.cpp -I include/ -o aps2
```

### Execução

Executar o `aps2.exe`.

## Repositório do Github

https://github.com/loregbrw/SocialNetworkCpp