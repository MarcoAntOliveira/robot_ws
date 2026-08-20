#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "std_msgs/msg/float64.hpp"

class PS4ControllerNode : public rclcpp::Node
{
public:
  PS4ControllerNode() : Node("ps4_controller_node")
  {
    subscription_joy = this->create_subscription<sensor_msgs::msg::Joy>(
      "/joy", 10, std::bind(&PS4ControllerNode::joy_callback, this, std::placeholders::_1)
    );

    // CORRIGIDO: Aspas duplas em "/head_pitch_cmd"
    // /nao/head_pitch_cmd
    // /nao/head_yaw_cmd

    // /nao/l_elbow_roll_cmd
    // /nao/l_hip_yaw_pitch_cmd

    // /nao/l_shoulder_pitch_cmd
    // /nao/r_elbow_roll_cmd
    // /nao/r_shoulder_pitch_cmd
    // /nao/r_shoulder_roll_cmd

    publisher_head_pitch = this->create_publisher<std_msgs::msg::Float64>("/nao/head_pitch_cmd", 10);
    publisher_head_yaw = this->create_publisher<std_msgs::msg::Float64>("/nao/head_yaw_cmd", 10);


    pub_r_shoulder_p = this->create_publisher<std_msgs::msg::Float64>("/nao/r_shoulder_pitch_cmd", 10);
    pub_r_shoulder_r = this->create_publisher<std_msgs::msg::Float64>("/nao/r_shoulder_roll_cmd", 10);
    
    pub_l_shoulder_p = this->create_publisher<std_msgs::msg::Float64>("/nao/l_shoulder_pitch_cmd", 10);
    pub_l_shoulder_r = this->create_publisher<std_msgs::msg::Float64>("/nao/l_shoulder_roll_cmd", 10);

    // Publishers para as juntas principais das pernas
    pub_l_hip_roll_  = create_publisher<std_msgs::msg::Float64>("/nao/l_hip_roll_cmd", 10);
    pub_r_hip_roll_  = create_publisher<std_msgs::msg::Float64>("/nao/r_hip_roll_cmd", 10);
    pub_l_hip_pitch_ = create_publisher<std_msgs::msg::Float64>("/nao/l_hip_pitch_cmd", 10);
    pub_r_hip_pitch_ = create_publisher<std_msgs::msg::Float64>("/nao/r_hip_pitch_cmd", 10);
    pub_l_knee_      = create_publisher<std_msgs::msg::Float64>("/nao/l_knee_pitch_cmd", 10);
    pub_r_knee_      = create_publisher<std_msgs::msg::Float64>("/nao/r_knee_pitch_cmd", 10);

    RCLCPP_INFO(this->get_logger(), "Nó de leitura do controle de PS4 iniciado.");
  }

private:
  

  void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg) 
  {
    auto msg_head_pitch = std_msgs::msg::Float64();
    auto msg_head_yaw = std_msgs::msg::Float64();

    auto msg_r_shoulder_p = std_msgs::msg::Float64();
    auto msg_r_shoulder_r = std_msgs::msg::Float64();
    
    auto msg_l_shoulder_p = std_msgs::msg::Float64();
    auto msg_l_shoulder_r = std_msgs::msg::Float64();

    // Aplica os ângulos em radianos conforme a fase atual
    std_msgs::msg::Float64 l_hip_r, r_hip_r, l_hip_p, r_hip_p, l_knee, r_knee;


    // ==========================================
    // --- MAPEAMENTO DOS EIXOS (msg->axes) ---
    // ==========================================
    float left_stick_x  = msg->axes[0]; // Esquerda (+1.0) / Direita (-1.0)
    float left_stick_y  = msg->axes[1]; // Frente (+1.0) / Trás (-1.0)
    float right_stick_x = msg->axes[2]; // Esquerda (+1.0) / Direita (-1.0)
    float right_stick_y = msg->axes[3]; // Cima (+1.0) / Baixo (-1.0)
    float trigger_r2    = msg->axes[5]; // Solto (+1.0) até Apertado (-1.0)
    float dpad_x        = msg->axes[6]; // D-Pad Esquerda (+1.0) / Direita (-1.0)
    float dpad_y        = msg->axes[7]; // D-Pad Cima (+1.0) / Baixo (-1.0)

    // ============================================
    // --- MAPEAMENTO DOS BOTÕES (msg->buttons) ---
    // ============================================
    bool button_cross    = msg->buttons[0]; // X (Cruz)
    bool button_circle   = msg->buttons[1]; // Círculo
    bool button_triangle = msg->buttons[2]; // Triângulo
    bool button_square   = msg->buttons[3]; // Quadrado
    bool button_l1       = msg->buttons[4]; // L1
    bool button_r1       = msg->buttons[5]; // R1
    bool button_l2_digital = msg->buttons[6]; // L2 (Clique digital)
    bool button_r2_digital = msg->buttons[7]; // R2 (Clique digital)
    bool button_share    = msg->buttons[8]; // Share / Create
    bool button_options  = msg->buttons[9]; // Options / Menu
    bool button_ps       = msg->buttons[10]; // Botão PS
    bool button_l3       = msg->buttons[11]; // L3 (Clique no analógico esquerdo)
    bool button_r3       = msg->buttons[12]; // R3 (Clique no analógico direito)

    

    // --- LÓGICA DE MOVIMENTO (Prioridades sem sobrescrever) ---
    // Checa primeiro o Analógico Esquerdo (Frente / Trás)
    if (left_stick_y > 0.2f) {
      msg_head_pitch.data = 1;  // Frente
    } else if (left_stick_y < -0.2f) {
      msg_head_pitch.data = -1; // Trás
    } 
    // Se o esquerdo estiver no centro, checa o Direito (Giro/Curva)
    else if (right_stick_y > 0.2f) {
      msg_r_shoulder_p.data = 2;  // Direita
      msg_l_shoulder_p.data = 2;  // Direita
    } else if (right_stick_y < -0.2f) {
      msg_r_shoulder_p.data = -2; // Esquerda
      msg_l_shoulder_p.data = -2; // Esquerda
    } else if(right_stick_x > 0.2f) { // Botão L1
      msg_r_shoulder_r.data = 3; // Rotacionar para a direita
      msg_l_shoulder_r.data = 3; // Rotacionar para a direita
    } else if(right_stick_x < -0.2f) { // CORRIGIDO: removido 'msg->'
      msg_r_shoulder_r.data = -3; // Rotacionar para a esquerda
      msg_l_shoulder_r.data = -3; // Rotacionar para a esquerda
    }
    else {
      msg_head_pitch.data = 0;  // Parado
      msg_r_shoulder_p.data = 0; // Parado
      msg_r_shoulder_r.data = 0; // Parado
      msg_l_shoulder_p.data = 0; // Parado
      msg_l_shoulder_r.data = 0; // Parado
    }

    // // --- LÓGICA DE VELOCIDADE ---
    // bool vel_alterada = false;

    // // Aumentar velocidade com L1
    // if (button_l1) {
    //   if (robot_vel_ < VELOCIDADE_MAX) {
    //     robot_vel_ += 10;
    //     if (robot_vel_ > VELOCIDADE_MAX) robot_vel_ = VELOCIDADE_MAX;
    //     RCLCPP_INFO(this->get_logger(), "Velocidade Aumentada: %d", robot_vel_);
    //   } else {
    //     RCLCPP_WARN(this->get_logger(), "Velocidade MÁXIMA atingida (%d)!", robot_vel_);
    //   }
    //   vel_alterada = true;
    // }

    // // Diminuir velocidade com Gatilho L2 (Pressionado quando < 0.0)
    // if (trigger_l2 < 0.0f) {
    //   if (robot_vel_ > VELOCIDADE_MIN) {
    //     robot_vel_ -= 10;
    //     if (robot_vel_ < VELOCIDADE_MIN) robot_vel_ = VELOCIDADE_MIN;
    //     RCLCPP_INFO(this->get_logger(), "Velocidade Reduzida: %d", robot_vel_);
    //   } else {
    //     RCLCPP_WARN(this->get_logger(), "Velocidade MÍNIMA atingida (%d)!", robot_vel_);
    //   }
    //   vel_alterada = true;
    // }

    // Publica o estado do motor
    publisher_head_pitch->publish(msg_head_pitch);
    pub_r_shoulder_p->publish(msg_r_shoulder_p);
    pub_r_shoulder_r->publish(msg_r_shoulder_r);
    pub_l_shoulder_p->publish(msg_l_shoulder_p);
    pub_l_shoulder_r->publish(msg_l_shoulder_r);

    // Publica em todos os tópicos das juntas
    pub_l_hip_roll_->publish(l_hip_r);
    pub_r_hip_roll_->publish(r_hip_r);
    pub_l_hip_pitch_->publish(l_hip_p);
    pub_r_hip_pitch_->publish(r_hip_p);
    pub_l_knee_->publish(l_knee);
    pub_r_knee_->publish(r_knee);

   
  }

  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_joy;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_head_pitch;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_head_yaw;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_r_shoulder_p;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_r_shoulder_r;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_l_shoulder_p;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_l_shoulder_r;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PS4ControllerNode>());
  rclcpp::shutdown();
  return 0;
}