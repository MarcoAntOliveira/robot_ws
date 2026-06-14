#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from std_msgs.msg import Bool
import time

class QuadcopterController(Node):
    def __init__(self):
        super().__init__('teleop_quad')
        
        # 1. Cria os Publishers baseados nas rotas do seu YAML
        # Note que usamos o nome do tópico ROS que você definiu no YAML: "quad/X3/..."
        self.cmd_vel_pub = self.create_publisher(Twist, 'quad/X3/cmd_vel', 10)
        self.enable_pub = self.create_publisher(Bool, 'quad/X3/enable', 10)
        
        # Timer para rodar o loop de controle a 10Hz (0.1 segundos)
        self.timer = self.create_timer(0.1, self.control_loop)
        
        self.get_logger().info('Nó do Quadcopter Iniciado!')
        self.fase = 0
        self.contador_tempo = 0

    def control_loop(self):
        msg_vel = Twist()
        msg_enable = Bool()
        
        # Sempre envia True para garantir que o drone está "armado"/ativo
        msg_enable.data = True
        self.enable_pub.publish(msg_enable)

        # Máquina de estados simples para o voo
        if self.fase == 0:
            # FASE 0: Decolagem (Sobe em Z por 3 segundos)
            self.get_logger().info('Decolando...', once=True)
            msg_vel.linear.z = 1.5  # Velocidade para subir
            self.contador_tempo += 1
            if self.contador_tempo > 30: # 30 * 0.1s = 3 segundos
                self.fase = 1
                self.contador_tempo = 0

        elif self.fase == 1:
            # FASE 1: Estabilizar no ar (Fica parado por 2 segundos)
            self.get_logger().info('Estabilizando altitude...', once=True)
            msg_vel.linear.z = 0.0
            self.contador_tempo += 1
            if self.contador_tempo > 20:
                self.fase = 2
                self.contador_tempo = 0

        elif self.fase == 2:
            # FASE 2: Ir para frente (Move em X por 4 segundos)
            self.get_logger().info('Avançando para frente...', once=True)
            msg_vel.linear.x = 1.0  # Velocidade para frente
            msg_vel.linear.z = 0.0  # Mantém a altura
            self.contador_tempo += 1
            if self.contador_tempo > 40:
                self.fase = 3

        else:
            # FASE 3: Parar o drone
            self.get_logger().info('Missão concluída. Pairando.', once=True)
            msg_vel.linear.x = 0.0
            msg_vel.linear.z = 0.0

        # Publica o comando de velocidade gerado
        self.cmd_vel_pub.publish(msg_vel)

def main(args=None):
    rclpy.init(args=args)
    node = QuadcopterController()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info('Parando o drone...')
        # Envia comando zero antes de fechar para o drone não ficar louco no ar
        msg_zero = Twist()
        node.cmd_vel_pub.publish(msg_zero)
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()