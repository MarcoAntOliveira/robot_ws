
# 🛠️ Entendendo o Filtro de Kalman Estendido (EKF) no ROS 2

Este documento detalha o funcionamento do **Filtro de Kalman Estendido (EKF)** no ecossistema ROS 2 através do pacote `robot_localization`, mapeando a relação direta entre as configurações do arquivo `.yaml` e as equações matemáticas implementadas no código fonte em C++ (`ekf.cpp`).

---

## 🧬 O Ciclo do EKF: Predição vs. Correção

O Filtro de Kalman Estendido opera essencialmente em um ciclo contínuo dividido em duas grandes etapas repetitivas: **Predição** (`predict`) e **Correção** (`correct`).


```

```
┌────────────────────────────────────────────────────────┐
│                                                        │
│                      航空 1. PREDIÇÃO                    │
│     Estima onde o drone deveria estar baseado no       │
│          tempo decorrido e na física (Vel/Acc).        │
│                                                        │
└───────────────────────────┬────────────────────────────┘
                            │
                            ▼
┌────────────────────────────────────────────────────────┐
│                                                        │
│                      🎯 2. CORREÇÃO                     │
│     Chega um novo sensor (GPS, IMU, Odometria).        │
│   O filtro funde a predição com a realidade medida.     │
│                                                        │
└───────────────────────────┴────────────────────────────┘

```

```

---

## 1. O Coração Matemático: O Código C++ (`ekf.cpp`)

### 🛰️ A Etapa de Predição (`predict`)
Diferente de um robô terrestre, um drone opera no espaço com 6 Graus de Liberdade (6 DoF). Para estimar o movimento 3D, o código utiliza matrizes trigonométricas de rotação espacial baseadas nos ângulos de Euler (**Roll, Pitch, Yaw**).

No código C++, isso se traduz no cálculo da **Matriz Jacobiana de Transição de Estados ($F$)**:

```cpp
transfer_function_(StateMemberX, StateMemberVx) = cy * cp * delta_sec;
transfer_function_(StateMemberX, StateMemberVy) = (cy * sp * sr - sy * cr) * delta_sec;
transfer_function_(StateMemberX, StateMemberVz) = (cy * sp * cr + sy * sr) * delta_sec;

```

* **Significado prático:** As variáveis `sr, cr, sp, cp, sy, cy` representam os senos e cossenos de Roll, Pitch e Yaw.
* **O que faz:** Se o drone estiver inclinado para frente (Pitch negativo) e se deslocando, essas equações projetam exatamente quanta dessa velocidade local vai se transformar em deslocamento real nos eixos globais $X, Y, Z$ do mapa durante o intervalo de tempo `delta_sec`.

### 📊 A Etapa de Correção (`correct`)

Quando um dado de sensor chega, o filtro roda a correção. O ponto crítico aqui é calcular o **Ganho de Kalman ($K$)**, que determina em quem o robô deve confiar mais: na sua predição teórica ou na leitura do sensor.

No código C++:

```cpp
// K = (PH') / (HPH' + R)
Eigen::MatrixXd pht = estimate_error_covariance_ * state_to_measurement_subset.transpose();
Eigen::MatrixXd hphr_inverse = (state_to_measurement_subset * pht + measurement_covariance_subset).inverse();
kalman_gain_subset.noalias() = pht * hphr_inverse;

```

A equação clássica que o código executa é:

$$K = \frac{P \cdot H^T}{H \cdot P \cdot H^T + R}$$

* **$P$ (`estimate_error_covariance_`)**: É a incerteza *atual* do filtro (o quanto ele acha que o drone está perdido).
* **$R$ (`measurement_covariance_subset`)**: É a incerteza *do sensor* (o quão barulhento ou impreciso é o GPS/IMU).
* **A Inovação (`innovation_subset`)**: O código calcula a diferença entre o que o sensor mediu e o que o drone previu. Se o sensor tiver muita precisão ($R$ muito pequeno), o Ganho $K$ aumenta e o filtro corrige a posição do robô imediatamente baseado no sensor.

---

## 2. Traduzindo o Arquivo de Configuração (`ekf.yaml`)

O arquivo YAML dita as propriedades de entrada que alimentam as matrizes do C++.

### 🎛️ A Máscara de Configuração (`odom0_config`)

O vetor de booleanos (`true` ou `false`) diz ao código C++ quais campos da mensagem do sensor ele deve extrair para colocar dentro do vetor de medição. A estrutura padrão de 15 posições segue esta ordem:

$$\begin{bmatrix} X & Y & Z \\ Roll & Pitch & Yaw \\ V_x & V_y & V_z \\ V_{roll} & V_{pitch} & V_{yaw} \\ A_x & A_y & A_z \end{bmatrix}$$

No arquivo padrão:

```yaml
odom0_config: [true,  true,  false,
               false, false, false,
               false, false, false,
               false, false, true,
               false, false, false]

```

* **O que estava fazendo:** Avisava ao C++ para processar apenas $X$, $Y$ e a velocidade angular $Yaw$. Ao ativar a navegação 3D para o drone, alteramos a terceira posição para `true` ($Z$), permitindo que o filtro estime a altitude.

### 📉 Matriz de Ruído de Processo (`process_noise_covariance`)

Esta matriz diagonal de tamanho $15 \times 15$ preenche a matriz matemática de ruído do sistema ($Q$). Ela dita o quão rápido o robô acumula erros e "se perde" na sua própria física de predição caso fique sem sensores.

```yaml
process_noise_covariance: [0.05, 0.0,  0.0, ...
                           0.0,  0.05, 0.0, ...

```

* **Valores menores (ex: `0.05`)**: Dizem ao C++ que o modelo matemático cinemático do robô é extremamente confiável e estável.
* **Valores maiores**: Indicam que o sistema físico é muito instável (como um drone sofrendo com rajadas de vento), forçando o ganho de Kalman no C++ a dar mais peso aos sensores reais.

### 🧭 Incerteza Inicial (`initial_estimate_covariance`)

Preenche a matriz de covariância de erro inicial ($P$).

```yaml
initial_estimate_covariance: [1e-9, 1e-9, 1e-9, ...

```

* Configurar valores extremamente pequenos como $10^{-9}$ funciona como um aviso absoluto ao filtro: *"O drone está começando exatamente na origem e eu tenho certeza absoluta da sua posição inicial"*. Isso evita saltos fantasmas na tela do simulador assim que o nó acorda.

### 🛡️ Filtro de Outliers (`rejection_threshold`)

No código C++, existe uma condicional protetiva: `if (checkMahalanobisThreshold(...))`. Ela lê diretamente este parâmetro do YAML:

```yaml
odom0_pose_rejection_threshold: 5.0

```

* **O que faz:** Se o sensor (ex: GPS) sofrer uma interferência bizarra do simulador e enviar uma coordenada com erro absurdo, o cálculo da **Distância de Mahalanobis** ultrapassará o limite de `5.0` desvios padrões estabelecido. O código C++ então **descarta a leitura**, protegendo o filtro de Kalman de ser corrompido por dados falsos.

```

```