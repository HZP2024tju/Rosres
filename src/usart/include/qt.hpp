#ifndef _QT_HPP_
#define _QT_HPP_

#include <vector>
#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout> //水平布局
#include <QVBoxLayout> 
#include <type_traits>
#include <sys/unistd.h>
#include <sys/socket.h>
#include <signal.h>
#include <iostream>
#include <type_traits>
#include <fstream>
#include "DartData.hpp"
#include "watcher.hpp"
#include "thread"
#include "usart/usart.h"

//本库不依赖Ros
//需要优化,或许可以把Watcher的数据结构优化一下

#define UI_WIDE 500
#define UI_LENTH 800
#define LABEL_WIDE 20
#define LABEL_LENTH 150
#define BUTTON_LENTH 130
#define BUTTON_WIDE 100
#define TEXT_WIDE 15

template<typename T,typename = void>
struct has_set_text : std::false_type{};  //默认情况
template<typename T>
struct has_set_text<T,std::__void_t<decltype(std::declval<T>().setText(std::declval<QString>()))> > 
: std::true_type{};//按照先匹配特化后匹配主模板的原则判断

//利用编译时模板推导检测入参是否为QWidget派生类
void Write_data_watcher(const std::string &filename,std::vector<Watch::watcher<float>*> &dartdata,int num);
void Read_data_watcher(const std::string &filename,std::vector<Watch::watcher<float>*> &dartdata,int num);


class myui : public QWidget
{
    public:
    myui(QString ui_name = "myUi",int x = 0,int y = 0,
         int size_x = 500, int size_y = 500,int argc = 0,char* argv[] = nullptr);
         
    template<typename T, typename = typename std::enable_if<std::is_base_of<QWidget,T>::value> >
    void make_objects(QString msg,T& obj,int x,int y,int size_x,int size_y,
    int alpha_size = 10,QString alpha_type = "仿宋") ;

    template<typename T, typename = typename std::enable_if<std::is_base_of<QWidget,T>::value> >
    void make_Frame_objects(QString msg,T& obj,struct frame* frame,int x,int y,int size_x,int size_y,
    int alpha_size = 10,QString alpha_type = "仿宋") ;
    
    void show_frame(struct frame& frame);
    void hide_frame(struct frame& frame);


    template<typename T,typename Ret>
    void make_connect(T* obj,Ret(*fuc));

    void cmd_run(QString msg = "fucku");
    void cmd_set(QString msg = "cmd",int x = 0,int y = 0);
    
    std::vector<frame*> ui_frames;
    private:
    QLineEdit *cmd;
   // QProcess* pro ;
    QFont font;
    std::vector<QWidget*> obj_pointor_vector;
};


myui::myui(QString ui_name,int x ,int y ,
         int size_x , int size_y ,int argc,char* argv[])
{
    // pro = new QProcess;
    //cmd = new QLineEdit(this);   //cmd似乎并没有必要
    //cmd->move(0,0);
    //cmd->setText("cmd");
    this->move(x,y);
    this->resize(size_x,size_y);
    this->setWindowTitle(ui_name);
    this->show();
    std::cout<<"ui opened"<<std::endl;
}
template<typename T,typename Enable>

void myui::make_objects(QString msg,T& obj,int x,int y,int size_x,int size_y,
int alpha_size,QString alpha_type)
{
    static_assert(has_set_text<T>::value,"make_object error");
    font.setFamily(alpha_type);
    font.setPointSize(alpha_size);
    obj.setFont(font);
    obj.setText(msg);
    obj.move(x,y);
    obj.setParent(this);
    obj.setFixedSize(size_x,size_y);
    obj.show();
   //obj_pointor_vector.push_back(&obj);
}

template<typename T,typename Enable>

void myui::make_Frame_objects(QString msg,T& obj,struct frame* frame,int x,int y,int size_x,int size_y,
int alpha_size,QString alpha_type)
{
    static_assert(has_set_text<T>::value,"make_object error");
    
    font.setFamily(alpha_type);
    font.setPointSize(alpha_size);
    obj.setFont(font);
    obj.setText(msg);
    obj.move(x,y);
    obj.setParent(this);
    obj.setFixedSize(size_x,size_y);
    obj.show();
    frame->frame_objs.push_back(&obj);//左右脑互搏了
   //obj_pointor_vector.push_back(obj);
}
template<typename T,typename Ret>

void myui::make_connect(T* obj,Ret(*fuc))
{
    if constexpr (std::is_same<T,QPushButton>::value)
    {
        connect(obj,&QPushButton::clicked,fuc);
        return;
    }

    if constexpr (std::is_base_of<Watch::watcher_base,T>::value)
    {   
        connect(obj,&Watch::watcher_base::valueChange,fuc);
        return;
    }
    else
    {
        std::cout<<"\n no this type,connect error"<<std::endl;
        return;
    }
    return;   
}

void myui::cmd_run(QString msg)
{
    if (msg == nullptr)
    {
         return;
    }
    else
    {
        QString program = cmd->text();
    }
}

void myui::cmd_set(QString msg,int x,int y)
{
    cmd->setText(msg);
    cmd->move(x,y);
}

void myui::hide_frame(struct frame& frame)
{
    for (int i = 0; i < frame.frame_objs.size(); i++)      
    {
        frame.frame_objs[i]->hide();
    }
}

void myui::show_frame(struct frame& frame)
{
    for (int i = 0; i < frame.frame_objs.size(); i++)       
    {
        frame.frame_objs[i]->show();
    }
}

//这个写是全覆盖式写
void Write_data_watcher(const std::string &filename,std::vector<Watch::watcher<float>*> &dartdata,int num)
{
    std::ofstream  file_dart;
    file_dart.open(filename,std::ios::out | std::ios::trunc);
    if (!file_dart.is_open())
    {
        std::cout<<"file "<<filename<<"is not exist"<<std::endl;
        return;
    }
    
    for (int i = 0; i < num; i++)
    {
        file_dart<<dartdata[i]->getvalue()<<std::endl;
    }
    file_dart.close();
}

//不可以略过,或许这里可以优化
void Read_data_watcher(const std::string &filename,std::vector<Watch::watcher<float>*> &dartdata,int num)//入参
{
    std::ifstream file_dart;
    file_dart.open(filename,std::ios::in);
    
    std::string temp;
    if (!file_dart.is_open())
    {
        std::cout<<"file "<<filename<<"is not exist"<<std::endl;
        return;
    }
    
    for (int i = 0; i < num; i++)  //如果qt崩溃了那么有可能是没有初始化watcher向量
    {
        std::getline(file_dart,temp);
        dartdata[i]->setvalue(std::stof(temp));        //这里感觉有更好的写法
    }
   
    file_dart.close();
}

void unpack(const usart::usart::ConstPtr& ptr);//传入只读消息指针
void signal_butt_debug6020();
void signal_butt_debug2006();

void signal_butt_addAngle();
void signal_butt_lessAngle();
void signal_butt_addview();
void signal_butt_lessview();
void signal_butt_addforce();
void signal_butt_lessforce();

void signal_butt_back();
void signal_print();
void signal_watcher();

void qt_IniMainFrame();
void qt_Ini2006Frame();
void qt_Ini6020Frame();
void init_dart_data_watcher();
#endif