import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
import math

class NaoDancer(Node):
    def __init__(self):
        super().__init__('nao_dancer')
        
        # Criando dicionário de publishers para facilitar
        self.pubs = {
            'head': self.create_publisher(Float64, '/head_pitch_cmd', 10),
            'l_sh': self.create_publisher(Float64, '/l_shoulder_pitch_cmd', 10),
            'r_sh': self.create_publisher(Float64, '/r_shoulder_pitch_cmd', 10),
            'l_el': self.create_publisher(Float64, '/l_elbow_roll_cmd', 10),
            'r_el': self.create_publisher(Float64, '/r_elbow_roll_cmd', 10),
            'hip':  self.create_publisher(Float64, '/l_hip_yaw_pitch_cmd', 10)
        }
        
        self.timer = self.create_timer(0.05, self.dance_step)
        self.t = 0.0

    def publish_val(self, pub_name, value):
        msg = Float64()
        msg.data = float(value)
        self.pubs[pub_name].publish(msg)

    def dance_step(self):
        # Movimento sincronizado oposto dos braços
        arm_wave = math.sin(self.t * 2.0)
        
        self.publish_val('l_sh', arm_wave)
        self.publish_val('r_sh', -arm_wave) # Invertido
        
        # Cotovelos fecham quando o braço sobe
        self.publish_val('l_el', -abs(arm_wave))
        self.publish_val('r_el', abs(arm_wave))
        
        # Quadril e Cabeça acompanham o ritmo
        self.publish_val('hip', 0.2 * math.cos(self.t))
        self.publish_val('head', 0.3 * math.sin(self.t * 0.5))
        
        self.t += 0.05

def main():
    rclpy.init()
    rclpy.spin(NaoDancer())
    rclpy.shutdown()