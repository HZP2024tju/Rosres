#!/bin/bash
clear
rm -rf build/ devel/
#catkin_make clean
catkin_make -j10
source ./devel/setup.bash
roslaunch  usart run.launch