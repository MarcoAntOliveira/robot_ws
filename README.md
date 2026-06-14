# Robot_ws

Este repositório é um ecossistema de aplicações de robótica desenvolvidas em **ROS 2**. O objetivo principal é o desenvolvimento de sistemas autónomos, controlo de trajetórias e **telemetria avançada**.

Para a interface de telemetria, utilizamos o **Foxglove Studio**, que permite a plotagem em tempo real do estado do robô, dados de sensores e streaming das câmaras acopladas.

---

## Arquitetura e Pacotes do Workspace

O workspace está dividido em pacotes modulares, onde cada um possui uma responsabilidade específica no fluxo de controlo, perceção e localização:

###  `cv` (Computer Vision)
Pacote responsável pelo processamento de imagem e implementação básica de algoritmos de visão computacional.

###  `avoid`
Utiliza os dados processados pelo pacote de visão (`cv`) para a deteção de obstáculos e cálculo de correções dinâmicas de trajetória.

###  `ekf`
Implementação do Filtro de Kalman Estendido (*Extended Kalman Filter*) para odometria e integração com pacotes de **SLAM** (*Simultaneous Localization and Mapping*), viabilizando o voo ou navegação completamente autónoma.

### `robot_commands`
Implementação de comandos e lógicas de controlo específicas para o robô que não estão contidas nativamente no ambiente do Gazebo.

### `robot_interfaces`
Centraliza as definições de interfaces personalizadas do projeto, contendo todos os ficheiros de mensagens (`.msg`), serviços (`.srv`) e ações (`.action`).

###  `robot_description`
Contém as descrições dos modelos URDF/SDF dos robôs, ficheiros de configuração da **bridge Gazebo ↔ ROS 2** e os respetivos *launch files* para a inicialização do ambiente simulado.

###  `robot_localization`
Nó responsável pela fusão de dados de múltiplos sensores (IMU, odometria, etc.) para gerar uma estimativa de estado precisa e alimentar o sistema de SLAM.

### 🐝 `webots_ros2` e `crazy_flies`
Contém os modelos dos robôs, controladores e bridges nativas fornecidas pelo simulador **Webots**, integrando plataformas específicas (como o Crazyflie) ao ecossistema ROS 2.

---

##  Telemetria com Foxglove

A integração com o Foxglove Studio permite visualizar de forma centralizada:
* **Plots de sensores:** Gráficos em tempo real de IMU, odometria e consumo.
* **Imagens de Câmaras:** Visualização direta dos tópicos de imagem gerados pelo pacote `cv`.
* **Transformações (`tf`):** Monitorização dos frames de coordenadas do robô.