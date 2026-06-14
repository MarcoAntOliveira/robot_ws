import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
import math

class NaoHeadController(Node):
    def __init__(self):
        super().__init__('nao_head_test')
        
        # Criamos o publisher para o tópico que definimos na bridge
        self.publisher_ = self.create_publisher(Float64, '/head_yaw_cmd', 10)
        
        # Timer para rodar a lógica a 20Hz (0.05 segundos)
        self.timer = self.create_timer(0.05, self.timer_callback)
        self.counter = 0.0

    def timer_callback(self):
        msg = Float64()
        
        # Usamos seno para criar um movimento suave de vai e vem
        # A amplitude é 0.5 radianos
        msg.data = 0.5 * math.sin(self.counter)
        
        self.publisher_.publish(msg)
        self.get_logger().info(f'Enviando posição: {msg.data:.2f}')
        
        # Incrementa o tempo
        self.counter += 0.05

def main(args=None):
    rclpy.init(args=args)
    node = NaoHeadController()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()