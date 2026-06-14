#include <memory>
#include <algorithm>
#include <vector>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "geometry_msgs/msg/twist.hpp"

// Definição dos estados do carrinho
enum class RobotState {
  PROCURAR_CAMINHO,
  DESVIAR,
  EM_EMERGENCIA
};

class AutonomousDriveNode : public rclcpp::Node
{
public:
  AutonomousDriveNode()
  : Node("autonomous_drive_node"), current_state_(RobotState::PROCURAR_CAMINHO)
  {
    // Parâmetros de velocidade e segurança
    this->declare_parameter("forward_speed", 0.4);       // Velocidade para frente (m/s)
    this->declare_parameter("turn_speed", 0.6);          // Velocidade de rotação (rad/s)
    this->declare_parameter("safe_distance", 0.8);       // Distância para desviar (metros)
    this->declare_parameter("emergency_distance", 0.35); // Distância de emergência para dar ré

    forward_speed_ = this->get_parameter("forward_speed").as_double();
    turn_speed_ = this->get_parameter("turn_speed").as_double();
    safe_distance_ = this->get_parameter("safe_distance").as_double();
    emergency_distance_ = this->get_parameter("emergency_distance").as_double();

    // Inscrição no LiDAR e Publicador de velocidade para as rodas
    scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10, std::bind(&AutonomousDriveNode::scanCallback, this, std::placeholders::_1));
    
    cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    // Loop de controle principal rodando a 10Hz (10 vezes por segundo)
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(100), std::bind(&AutonomousDriveNode::controlLoop, this));

    RCLCPP_INFO(this->get_logger(), "Modo Autônomo Iniciado! Carrinho explorando...");
  }

private:
  void scanCallback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
  {
    int num_readings = msg->ranges.size();
    if (num_readings == 0) return;

    int center_index = num_readings / 2;
    int scan_window = num_readings / 8; // Foca no cone frontal do carrinho

    int start_idx = std::max(0, center_index - scan_window);
    int end_idx = std::min(num_readings - 1, center_index + scan_window);

    double min_front_dist = 999.0;

    // Encontra o objeto mais próximo logo à frente
    for (int i = start_idx; i <= end_idx; ++i) {
      if (msg->ranges[i] > msg->range_min && msg->ranges[i] < msg->range_max) {
        if (msg->ranges[i] < min_front_dist) {
          min_front_dist = msg->ranges[i];
        }
      }
    }

    // Máquina de estados baseada na distância do obstáculo frontal
    if (min_front_dist < emergency_distance_) {
      current_state_ = RobotState::EM_EMERGENCIA;
    } else if (min_front_dist < safe_distance_) {
      current_state_ = RobotState::DESVIAR;
    } else {
      current_state_ = RobotState::PROCURAR_CAMINHO;
    }
  }

  void controlLoop()
  {
    auto twist_msg = geometry_msgs::msg::Twist();

    switch (current_state_) {
      case RobotState::PROCURAR_CAMINHO:
        // Caminho livre: vai para frente em linha reta
        twist_msg.linear.x = forward_speed_;
        twist_msg.angular.z = 0.0;
        RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000, "Estado: Explorando caminho livre...");
        break;

      case RobotState::DESVIAR:
        // Obstáculo detectado: para de andar e gira no próprio eixo para achar saída
        twist_msg.linear.x = 0.0;
        twist_msg.angular.z = turn_speed_; // Gira para a esquerda
        RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Estado: Obstáculo detectado! Desviando...");
        break;

      case RobotState::EM_EMERGENCIA:
        // Muito perto de bater: para o giro e dá marcha ré cautelosa
        twist_msg.linear.x = -0.2; 
        twist_msg.angular.z = -0.2; // Recua curvando ligeiramente para mudar o ângulo
        RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Estado: EMERGÊNCIA! Recuando...");
        break;
    }

    cmd_vel_pub_->publish(twist_msg);
  }

  // Elementos do ROS 2
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;
  rclcpp::TimerBase::SharedPtr timer_;

  // Variáveis de Controle e Parâmetros
  RobotState current_state_;
  double forward_speed_;
  double turn_speed_;
  double safe_distance_;
  double emergency_distance_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<AutonomousDriveNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}