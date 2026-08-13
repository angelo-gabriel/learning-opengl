# LearningOpenGL

Projeto de aprendizado de OpenGL usando FreeGLUT e C++20.

## Descrição

Este é um projeto simples que renderiza um triângulo colorido usando OpenGL e FreeGLUT. O objetivo é servir como base para aprender conceitos de programação gráfica.

## Pré-requisitos

- **Visual Studio 2022 ou superior** (com workload de C++)
- **CMake 3.10 ou superior**
- **vcpkg** (gerenciador de pacotes C++)

## Setup

### 1. Instalar vcpkg

Se você ainda não tem o vcpkg instalado:

```powershell
# Clone o repositório do vcpkg
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg

# Execute o bootstrap
cd C:\vcpkg
.\bootstrap-vcpkg.bat

# Integre com o Visual Studio (opcional, mas recomendado)
.\vcpkg integrate install
```

### 2. Instalar FreeGLUT

Com o vcpkg instalado:

```powershell
vcpkg install freeglut:x64-windows
```

### 3. Configurar o CMake

O projeto precisa saber onde está o vcpkg. Existem duas formas:

#### Opção A: Usando CMakePresets.json (Recomendado)

Crie um arquivo `CMakePresets.json` na raiz do projeto:

```json
{
  "version": 3,
  "configurePresets": [
	{
	  "name": "windows-default",
	  "generator": "Ninja",
	  "binaryDir": "${sourceDir}/out/build/${presetName}",
	  "cacheVariables": {
		"CMAKE_TOOLCHAIN_FILE": "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
	  }
	}
  ]
}
```

**Importante:** Ajuste o caminho `C:/vcpkg` para o local onde você instalou o vcpkg.

#### Opção B: Configurar manualmente

Ao abrir o projeto no Visual Studio, adicione o seguinte argumento ao CMake:

```
-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

Para fazer isso no Visual Studio:
1. Vá em **Project → CMake Settings**
2. Em **CMake command arguments**, adicione a linha acima
3. Salve e reconfigure o projeto

### 4. Compilar e Executar

No Visual Studio:
1. Abra a pasta do projeto
2. Aguarde o CMake configurar o projeto
3. Pressione **F5** ou clique em **Debug → Start Debugging**

Ou via linha de comando:

```powershell
# Configurar
cmake -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

# Compilar
cmake --build build

# Executar
.\build\Debug\LearningOpenGL.exe
```

## Estrutura do Projeto

```
LearningOpenGL/
├── CMakeLists.txt          # Configuração do CMake
├── CMakePresets.json       # Presets do CMake (opcional)
├── README.md               # Este arquivo
└── src/
	└── main.cpp            # Código principal
```

## Tecnologias Utilizadas

- **C++20** - Linguagem de programação
- **OpenGL** - API gráfica
- **FreeGLUT** - Biblioteca para criação de janelas e gerenciamento de contexto OpenGL
- **CMake** - Sistema de build
- **vcpkg** - Gerenciamento de dependências
- **Ninja** - Sistema de build usado pelo CMake
- **MSVC** - Compilador

## Licença

Este é um projeto de aprendizado. Sinta-se livre para usar e modificar como desejar.

## Recursos de Aprendizado

- [LearnOpenGL](https://learnopengl.com/) - Tutorial completo de OpenGL
- [FreeGLUT Documentation](https://freeglut.sourceforge.net/) - Documentação oficial do FreeGLUT
- [vcpkg Documentation](https://vcpkg.io/) - Documentação do vcpkg
- [Learning Modern 3D Graphics Programming](https://paroj.github.io/gltut/index.html) - Livro consultado