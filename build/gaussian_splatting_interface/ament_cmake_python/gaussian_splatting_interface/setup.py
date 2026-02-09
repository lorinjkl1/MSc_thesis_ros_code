from setuptools import find_packages
from setuptools import setup

setup(
    name='gaussian_splatting_interface',
    version='0.0.0',
    packages=find_packages(
        include=('gaussian_splatting_interface', 'gaussian_splatting_interface.*')),
)
