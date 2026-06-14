import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
import math

class NaoGym(Node):
    def __init__(self):
        super().__init__('nao_gym')
        
        # Publishers
        self.pub_head = self.create_publisher(Float64, '/head_pitch_cmd', 10)
        self.pub_l_shoulder = self.create_publisher(Float64, '/l_shoulder_pitch_cmd', 10)
        self.pub_l_elbow = self.create_publisher(Float64, '/l_elbow_roll_cmd', 10)
        
        self.timer = self.create_timer(0.05, self.do_exercise)
        self.t = 0.0

    def do_exercise(self):
        # Mensagens
        head_msg = Float64()
        shoulder_msg = Float64()
        elbow_msg = Float64()

        # Lógica de Movimento
        # Cabeça: sobe e desce devagar
        head_msg.data = 0.3 * math.sin(self.t * 0.5)
        
        # Ombro: levanta e abaixa o braço (amplitude maior)
        shoulder_msg.data = 1.0 * math.sin(self.t)
        
        # Cotovelo: dobra sincronizado com o ombro
        elbow_msg.data = -0.5 * abs(math.sin(self.t))

        # Publicar
        self.pub_head.publish(head_msg)
        self.pub_l_shoulder.publish(shoulder_msg)
        self.pub_l_elbow.publish(elbow_msg)
        
        self.t += 0.05

def main():
    rclpy.init()
    rclpy.spin(NaoGym())
    rclpy.shutdown()

if __name__ == '__main__':
    main()