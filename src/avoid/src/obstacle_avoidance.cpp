#include <memory>
#include <algorithm>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "geometry_msgs/msg/twist.hpp"

class ObstacleAvoidanceNode : public rclcpp::Node
{
public:
  ObstacleAvoidanceNode()
  : Node("obstacle_avoidance_node"), obstacle_detected_(false)
  {
    // Parâmetros configuráveis
    this->declare_parameter("distance_threshold", 0.8); // Distância segura em metros
    this->declare_parameter("avoidance_turn_speed", 1.6); // Velocidade de rotação para desviar

    distance_threshold_ = this->get_parameter("distance_threshold").as_double();
    avoidance_turn_speed_ = this->get_parameter("avoidance_turn_speed").as_double();

    // Inscrição no LaserScan do LiDAR (ajuste o tópico se o seu robô usar outro nome)
    scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10, std::bind(&ObstacleAvoidanceNode::scanCallback, this, std::placeholders::_1));

    // Inscrição para receber o comando de movimentação original (ex: vindo do teleop ou nav2)
    cmd_vel_in_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "/cmd_vel_in", 10, std::bind(&ObstacleAvoidanceNode::cmdVelInCallback, this, std::placeholders::_1));

    // Publicador do comando de velocidade final e corrigido que vai para os motores
    cmd_vel_out_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    RCLCPP_INFO(this->get_logger(), "Nó de Desvio de Obstáculos Inicializado.");
  }

private:
  // Analisa o LaserScan para ver se há alguma forma do SDF bloqueando o caminho
  void scanCallback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
  {
    // Vamos checar o arco frontal do robô (aproximadamente os 30 graus centrais)
    int num_readings = msg->ranges.size();
    int center_index = num_readings / 2;
    int scan_window = num_readings / 12; // Ajusta a abertura do ângulo de visão frontal

    int start_idx = std::max(0, center_index - scan_window);
    int end_idx = std::min(num_readings - 1, center_index + scan_window);

    bool danger = false;
    for (int i = start_idx; i <= end_idx; ++i) {
      // Ignora leituras inválidas ou fora de alcance do sensor
      if (msg->ranges[i] > msg->range_min && msg->ranges[i] < msg->range_max) {
        if (msg->ranges[i] < distance_threshold_) {
          danger = true;
          break;
        }
      }
    }

    obstacle_detected_ = danger;
  }

  // Recebe a intenção de movimento e aplica a correção de trajetória se necessário
  void cmdVelInCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    auto safe_msg = geometry_msgs::msg::Twist();

    if (obstacle_detected_) {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 1000, 
                           "Forma detectada à frente! Corrigindo trajetória para desviar...");
      
      // ESTRATÉGIA DE DESVIO: 
      // Para de andar para frente (Zera X) e gira no próprio eixo para desviar do obstáculo
      safe_msg.linear.x = 0.0;
      safe_msg.angular.z = avoidance_turn_speed_; // Gira para a esquerda até limpar o caminho
    } else {
      // Caminho livre: Repassa exatamente o comando que recebeu
      safe_msg.linear.x = msg->linear.x;
      safe_msg.angular.z = msg->angular.z;
    }

    cmd_vel_out_pub_->publish(safe_msg);
  }

  // Assinantes e Publicadores
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_in_sub_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_out_pub_;

  // Variáveis lógicas e parâmetros
  bool obstacle_detected_;
  double distance_threshold_;
  double avoidance_turn_speed_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<ObstacleAvoidanceNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}