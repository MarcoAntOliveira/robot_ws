import rclpy
from rclpy.node import Node
from std_msgs.msg import String, Float64
import time

class NaoActions(Node):
    def __init__(self):
        super().__init__('nao_actions')
        
        # Inscrição para receber comandos de texto
        self.create_subscription(String, '/robot_command', self.command_callback, 10)
        
        # Publishers das juntas
        self.pub_r_shoulder_p = self.create_publisher(Float64, '/r_shoulder_pitch_cmd', 10)
        self.pub_r_shoulder_r = self.create_publisher(Float64, '/r_shoulder_roll_cmd', 10)
        self.pub_r_elbow = self.create_publisher(Float64, '/r_elbow_roll_cmd', 10)

    def send_pos(self, pub, angle):
        msg = Float64()
        msg.data = float(angle)
        pub.publish(msg)

    def command_callback(self, msg):
        command = msg.data.lower()
        
        if command == "oi":
            self.get_logger().info("Executando: Oi!")
            self.action_wave()
        else:
            self.get_logger().warn(f"Comando '{command}' não reconhecido.")

    def action_wave(self):
        # 1. Levanta o braço para o lado
        self.send_pos(self.pub_r_shoulder_p, 0.0)
        self.send_pos(self.pub_r_shoulder_r, -1.5)
        time.sleep(0.5)

        # 2. Balança o cotovelo 3 vezes
        for _ in range(3):
            self.send_pos(self.pub_r_elbow, 0.5)
            time.sleep(0.4)
            self.send_pos(self.pub_r_elbow, 1.2)
            time.sleep(0.4)

        # 3. Volta para a posição inicial (braço para baixo)
        self.send_pos(self.pub_r_shoulder_r, 0.0)
        self.send_pos(self.pub_r_shoulder_p, 1.5)
        self.send_pos(self.pub_r_elbow, 0.0)

def main():
    rclpy.init()
    node = NaoActions()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()