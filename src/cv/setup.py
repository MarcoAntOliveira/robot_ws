import os
from glob import glob
from setuptools import find_packages, setup

package_name = 'cv'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        
        # --- ADICIONE ESTA LINHA AQUI ABAIXO ---
        # Isso vai coletar todos os arquivos dentro da sua pasta launch (seja .py, .xml ou .yaml)
        # e vai instalar dentro de share/cv/launch
        (os.path.join('share', package_name, 'launch'), glob(os.path.join('launch', '*launch.[xml|py|yaml]*'))),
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
            'cam1 = cv.detect:main',
        ],
    },
)