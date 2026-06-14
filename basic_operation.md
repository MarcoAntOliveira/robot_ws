# Documentação de Operação e Diagnóstico do Robô (ROS 2 Jazzy & Gazebo)

Este documento centraliza as configurações, arquitetura de transformações (TF) e procedimentos de diagnóstico desenvolvidos para colocar o sistema de navegação autônoma (Nav2) e localização (EKF) do robô para funcionar em harmonia com o simulador Gazebo.

---

## 1. Arquitetura de Coordenadas e TFs (REP-105)

Para que o Nav2 funcione, o sistema exige uma árvore de transformações contínua e sem ramificações órfãs. A nossa estrutura está dividida em três camadas de responsabilidade:

```mermaid
 graph TD
    %% Estilos Globais de Conexão
    linkStyle default stroke:#555,stroke-width:2px;

    %% --- ÁRVORE DE LOCALIZAÇÃO (REP-105) ---
    subgraph Localizacao ["📍 Árvore de Coordenadas Globais (REP-105)"]
        MAP[map] 
        ODOM[odom]
        
        MAP -->|Transformada Global<br>slam_toolbox / Map Server| ODOM
    end

    %% --- ÁRVORE FÍSICA DO ROBÔ (URDF/XACRO) ---
    subgraph Robo ["🤖 Estrutura Cinemática do Robô (URDF)"]
        FOOTPRINT[base_footprint]
        BASE_LINK[base_link]
        CHASSIS[chassis]
        
        %% Sensores e Atuadores
        LIDAR[lidar_link]
        CAM_F[camera_front]
        CAM_B[camera_back]

        %% Conexões da Estrutura
        FOOTPRINT -->|Projeção no Solo Z=0| BASE_LINK
        BASE_LINK -->|Fixação Rígida| CHASSIS
        
        %% Ramificações do Chassis
        CHASSIS -->|Fixed Joint| LIDAR
        CHASSIS -->|Fixed Joint| CAM_F
        CHASSIS -->|Fixed Joint| CAM_B
    end

    %% Conexão entre o Mundo Virtual e o Robô Físico
    ODOM -->|Transformada Local<br>robot_localization / EKF| FOOTPRINT

    %% --- ESTILIZAÇÃO DE CORES (CSS) ---
    classDef mapClass fill:#f9f,stroke:#333,stroke-width:2px,font-weight:bold;
    classDef odomClass fill:#bbf,stroke:#333,stroke-width:2px,font-weight:bold;
    classDef robotClass fill:#fff,stroke:#333,stroke-width:1px;
    classDef sensorClass fill:#f96,stroke:#333,stroke-width:1px;

    class MAP mapClass;
    class ODOM odomClass;
    class FOOTPRINT,BASE_LINK,CHASSIS robotClass;
    class LIDAR,CAM_F,CAM_B sensorClass;
`