from setuptools import find_packages, setup

package_name = 'gaussian_splatting_slam'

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
    maintainer='lorin',
    maintainer_email='jlk1@bfh.ch',
    description='TODO: Package description',
    license='TODO: License declaration',
    extras_require={
        'test': [
            'pytest',
        ],
    },
    entry_points={
        'console_scripts': [
            'pose_estimator = gaussian_splatting_slam.pose_estimator:main',
            'custom_msg_visualiser = gaussian_splatting_slam.custom_msg_visualizer:main',
            'accel_calib_node = gaussian_splatting_slam.accel_calib_node:main'
        ],
    },
)
