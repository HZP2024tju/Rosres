#ifndef _DARTDATA_HPP_
#define _DARTDATA_HPP_

#include <QPushButton>
#include <QLabel>
#include <QWidget>
#include "watcher.hpp"
#include "serial.hpp"

//4发镖的视觉偏移,力度,角度共12个数据加上6020电机的3个角度
//当改变这个宏的值时,应该改变另一个拥有同样名字的宏

//没办法,c++经典不能重包含文件导致这个宏只能放这里

//这个文件似乎有点问题,所以当你遇到编译问题时先检查这里,可以考虑移动至qt.hpp中
//当然也有可能是你结构体或类末尾没加分号,这不一定会显示在报错中
//不要声明公有的基于QWidget的变量
//常编译是好的,这样你才能发现错误


//规定 debug命令码: 0xA0 0xA1 0xA2
//传输数据命令码 : 0xB1 ~ 0xBB
//安全码: 0x00
enum cmd
{
    cmd_shoot     = 0xA0,
    cmd_debug2006 = 0xA1,
    cmd_debug6020 = 0xA2,
    cmd_save      = 0x00
};


struct  frame
{
    //每一个帧都需要用到的
    std::vector<QWidget*> frame_objs; //这个是储存当前帧所用物件的容器,方便到时候切换帧 
};  
            //注意!所有的向量必须在初始化中赋予实际的空间
struct framemain :  frame//这里面所有的向量都需要初始化
{
    QPushButton button_addShoot;
    QPushButton button_lessShoot;
    QPushButton button_useForce;
    QPushButton button_useView;
    QPushButton button_debugForce;
    QPushButton button_debug6020;
    QPushButton button_debug2006;
    QLabel label_Angle;
    QLabel label_view;
    QLabel label_force;
    QLabel label_current_force;
    QLabel label_show_force;
    std::vector<QLabel*>   Dart_Lable_bias2006{DART_DATA_NUM};      
};

struct frame2006 : frame
{
    int dart_index = 1;   //
    QLabel label_show_data_view;
    QLabel label_show_data_angle;
    QLabel label_show_data_force;
    QLabel label_debuging_which;
    QLabel label_dart;
    QLabel label_view;
    QLabel label_force;
    QLabel label_angle;
    QPushButton button_addAngle;
    QPushButton button_lessAngle;
    QPushButton button_addView;
    QPushButton button_lessView;
    QPushButton button_addForce;
    QPushButton button_lessForce;
    QPushButton button_NextDart;
    QPushButton button_back;
};

struct frame6020 : frame
{
    int dart_index = 1;
    QLabel label_show_data_angle;
    QLabel label_debug_which;
    QLabel label_dart;
    QLabel label_angle;
    QPushButton button_addAngle;
    QPushButton button_lessAngle;
    QPushButton button_NextDart;
    QPushButton button_back;
};
#endif