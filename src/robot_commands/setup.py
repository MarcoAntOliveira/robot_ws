from setuptools import find_packages, setup

package_name = 'robot_commands'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='marco',
    maintainer_email='marcoolivera096@gmail.com',
    description='TODO: Package description',
    license='TODO: License declaration',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'head_test = robot_commands.head_test:main',
            'nao_gym = robot_commands.nao_gym:main',
            'dance_test = robot_commands.dance_test:main',
            'hello_world = robot_commands.hello_world:main',
            'teleop_quad = robot_commands.teleop_quad:main',
        ],
    },
)
