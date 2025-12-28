# Solar System Simulator

O Solar System Simulator é um programa em C que simula e mostra as órbitas dos planetas do Sistema Solar em 3D. Ele usa OpenGL para os gráficos e uma versão simplificada da física de Newton para calcular o movimento dos planetas.

## Funcionalidades

- Simulação N-Body: Simula o Sol e os 8 planetas com cálculo de movimento.
- Visualização 3D: Exibe planetas e órbitas em 3D com OpenGL.
- Dados em Tempo Real: Mostra distância ao Sol, posição e velocidade de cada planeta.
- Controle de Câmera: Permite girar e aproximar a visualização da cena.

## Tecnologias Utilizadas

O projeto foi escrito inteiramente em C e utiliza as seguintes bibliotecas:

- OpenGL / GLEW: Para renderização gráfica moderna.
- GLFW: Para gerenciamento de janelas e entrada de dados (teclado/mouse).
- CGLM: Biblioteca matemática otimizada para operações de álgebra linear (vetores e matrizes).
- Make: Automação de compilação.

## Instalação

**Pré-requisitos**

Para compilar e executar o projeto em um ambiente Linux, você precisará do compilador GCC, do Make e das bibliotecas de desenvolvimento instaladas.

Em distribuições baseadas em Debian/Ubuntu:

```Bash
sudo apt-get update
sudo apt-get install build-essential libglew-dev libglfw3-dev libcglm-dev
```

**Compilação**

Clone o repositório e compile o projeto utilizando o make:

```Bash
git clone https://github.com/maurlio/solar-system-simulator.git
cd solar-system-simulator
make
```

## Uso

Após a compilação, o executável será gerado na pasta build. 

Execute o simulador com o comando:

```Bash
./build/solar_system_simulator
```

**Controles**

A interação com a simulação é feita através do mouse:

- Mouse (Movimento): Orbitar a câmera ao redor do ponto focal.
- Scroll: Aproximar ou afastar o zoom (distância da câmera).
- No terminal onde a aplicação foi iniciada, será exibida uma tabela atualizada periodicamente com as telemetrias dos planetas.

## Licença
Este projeto é distribuído sob os termos da Licença MIT. Consulte o arquivo [LICENSE](LICENSE) para mais detalhes.