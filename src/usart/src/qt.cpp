#include "thread"
#include "qt.hpp"
#include "serial.hpp"
#include "usart/usart.h"
#include "DartData.hpp"


struct framemain *FrameMain;
struct frame2006 *Frame2006;
struct frame6020 *Frame6020;

std::vector<Watch::watcher<float>*>Dart_data{DART_DATA_NUM}; //用指针是因为Qt不准随便传递实例,只能用指针绕过去了
const std::string filename = "/home/hzp/Rosres/dart.txt";          //这个也可以改到config文件中
static int dart_cmd = cmd_shoot;//这个变量将来一定得优化一下
static Watch::watcher<float>* force;

myui *ui;

void unpack_force(const usart::usart::ConstPtr& ptr)
{
    force->setvalue(ptr->data); 
} 
  
int main(int argc,char** argv)             //只负责交互和显示的节点
{
    QApplication app(argc,argv);
    ui  = new myui("dart debugger",0,0,UI_LENTH,UI_WIDE);  

    ros::init(argc,argv,"uart_test");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe("usart_force",10,unpack_force);//串口节点作为订阅方,向下位机发送数据
    ros::Publisher  pub  = nh.advertise<usart::usart>("usart_res",10);   //qt节点作为发布方,发布交互数据

    
    init_dart_data_watcher();
    qt_IniMainFrame();
    qt_Ini2006Frame();
    qt_Ini6020Frame();
    std::thread ros_thread([pub]()//创建一个线程运行ros 最好是低占用率
    {
        usart::usart message;
        
        int send_count = 0;
        ros::Rate loop(15);
        while (ros::ok())
        {
            if (send_count == 0)
            {
                message.cmd = dart_cmd;
                message.data = ((dart_cmd&0xF) == 1 ? Frame2006->dart_index : Frame6020->dart_index);
            }
            else
            {
                message.cmd = 0xB0 | send_count; // 1 ~ 15 
                message.data = Dart_data[send_count-1]->getvalue();
            }
            pub.publish(message);
            send_count++;
            if (send_count > DART_DATA_NUM)
            {
                send_count = 0;
            }
            ros::spinOnce();  
            loop.sleep();
        }
    });

    app.exec();
    //ui关闭之前不会运行到这
    ROS_INFO("\n****************\n\n  ui is closed\n\n****************\n");    
    return 0;
}


void signal_butt_debug6020()
{
   dart_cmd = cmd_debug6020;
   ui->hide_frame(*FrameMain);
   ui->show_frame(*Frame6020);
}

void signal_butt_debug2006()
{
   dart_cmd = cmd_debug2006;
   ui->hide_frame(*FrameMain);
   ui->show_frame(*Frame2006);
}

void signal_butt_addAngle2006()
{
    Dart_data[Frame2006->dart_index -1]->addvalue(0.1);
    Frame2006->label_show_data_angle.setText(QString::number(Dart_data[Frame2006->dart_index-1]->getvalue()));
}

void signal_butt_lessAngle2006()
{
    Dart_data[Frame2006->dart_index -1]->addvalue(-0.1);
    Frame2006->label_show_data_angle.setText(QString::number(Dart_data[Frame2006->dart_index-1]->getvalue()));
}

void signal_butt_addAngle6020()
{
    Dart_data[Frame6020->dart_index + 12 -1]->addvalue(0.001);
    Frame6020->label_show_data_angle.setText(QString::number(Dart_data[Frame6020->dart_index+12-1]->getvalue()));
}

void signal_butt_lessAngle6020()
{
    Dart_data[Frame6020->dart_index + 12 -1]->addvalue(-0.001);
    Frame6020->label_show_data_angle.setText(QString::number(Dart_data[Frame6020->dart_index+12-1]->getvalue()));
}

void signal_butt_addview()
{
    Dart_data[Frame2006->dart_index + 4 -1]->addvalue(0.001);
    Frame2006->label_show_data_view.setText(QString::number(Dart_data[Frame2006->dart_index + 4-1]->getvalue()));
}

void signal_butt_lessview()
{
    Dart_data[Frame2006->dart_index + 4 -1]->addvalue(-0.001);
    Frame2006->label_show_data_view.setText(QString::number(Dart_data[Frame2006->dart_index + 4-1]->getvalue()));
}

void signal_butt_back()
{
   for (int i = 0; i < DART_DATA_NUM; i++) //太jb搞笑了哥们
   {
        FrameMain->Dart_Lable_bias2006[i]->setText(QString::number(Dart_data[i]->getvalue()));
   }
   dart_cmd = cmd_shoot;
   ui->hide_frame(*Frame6020);
   ui->hide_frame(*Frame2006);
   ui->show_frame(*FrameMain);
}

void signal_butt_nextDart2006()
{
    Frame2006->dart_index +=1;
    if (Frame2006->dart_index == 5)
    {
        Frame2006->dart_index =1 ;
    }

    Frame2006->label_show_data_angle.setText(QString::number(Dart_data[Frame2006->dart_index-1]->getvalue()));
    Frame2006->label_show_data_view.setText(QString::number(Dart_data[Frame2006->dart_index+4 -1]->getvalue()));
    Frame2006->label_show_data_force.setText(QString::number(Dart_data[Frame2006->dart_index+8 -1]->getvalue()));

    Frame2006->label_debuging_which.setText(QString::number(Frame2006->dart_index));
}

void signal_butt_nextDart6020()
{
    Frame6020->dart_index +=1;
    if (Frame6020->dart_index == 4)
    {
        Frame6020->dart_index =1 ;
    }

    Frame6020->label_show_data_angle.setText(QString::number(Dart_data[Frame6020->dart_index+12-1]->getvalue()));

    Frame6020->label_debug_which.setText(QString::number(Frame6020->dart_index));
}

void signal_watcher()
{
    Write_data_watcher(filename,Dart_data,DART_DATA_NUM);//一旦监视着的数值更新就重新写入
}

void signal_force_watcher()
{
    FrameMain->label_show_force.setText(QString::number(force->getvalue()));
}

void qt_IniMainFrame()
{
    FrameMain = new struct framemain;

    for (int i = 0; i < DART_DATA_NUM; i++)
    {
        FrameMain->Dart_Lable_bias2006[i] = new QLabel;//初始化,必须放在最前面
    }
    force = new Watch::watcher<float>;
    //到这里完成基本初始化

   // ui->make_Frame_objects("2006角度值",&FrameMain->label_2006,FrameMain,20,5,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);

    for (int j = 0; j < 3; j++)            //写完这段不笑的是gay
    {
        for (int i = 0; i < 4; i++)
        {
            ui->make_Frame_objects(QString::number(Dart_data[i+j*4]->getvalue()),*FrameMain->Dart_Lable_bias2006[i+j*4],FrameMain,5+j*LABEL_LENTH,55+i*(LABEL_WIDE+20),LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);//我去,怎么这么长
        }
    }
    ui->make_Frame_objects("Angle",FrameMain->label_Angle,FrameMain,5,6,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("View",FrameMain->label_view,FrameMain,5+LABEL_LENTH,6,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("Force",FrameMain->label_force,FrameMain,5+LABEL_LENTH*2,6,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("Current force :",FrameMain->label_current_force,FrameMain,10,250,300,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects(QString::number(force->getvalue()),FrameMain->label_show_force,FrameMain,20,300,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);

    ui->make_connect(force,signal_force_watcher);

    ui->make_Frame_objects("debug6020",FrameMain->button_debug6020,FrameMain,350,200,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&FrameMain->button_debug6020,signal_butt_debug6020);

    ui->make_Frame_objects("debug2006",FrameMain->button_debug2006,FrameMain,350,310,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&FrameMain->button_debug2006,signal_butt_debug2006);
    
    //ROS_INFO("this frame has %d objects",FrameMain->frame_objs.size());
}


void qt_Ini2006Frame()
{
    Frame2006 = new struct frame2006;
    
    //到这里完成基本初始化

    ui->make_Frame_objects(QString::number(Frame2006->dart_index),Frame2006->label_debuging_which,Frame2006,250,30,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("debuging dart :",Frame2006->label_dart,Frame2006,10,30,250,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("Angle :",Frame2006->label_angle,Frame2006,0,100,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("View bias :",Frame2006->label_view,Frame2006,0,130 ,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("force :",Frame2006->label_force,Frame2006,0,160,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    
    ui->make_Frame_objects(QString::number(Dart_data[0]->getvalue()),Frame2006->label_show_data_angle,Frame2006,150,100,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects(QString::number(Dart_data[4]->getvalue()),Frame2006->label_show_data_view,Frame2006,150,130,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects(QString::number(Dart_data[8]->getvalue()),Frame2006->label_show_data_force,Frame2006,150,160,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);


    ui->make_Frame_objects("add Angle",Frame2006->button_addAngle,Frame2006,0,200,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_addAngle,signal_butt_addAngle2006);

    ui->make_Frame_objects("less Angle",Frame2006->button_lessAngle,Frame2006,0,300,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_lessAngle,signal_butt_lessAngle2006);

    ui->make_Frame_objects("add View",Frame2006->button_addView,Frame2006,150,200,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_addView,signal_butt_addview);

    ui->make_Frame_objects("less View",Frame2006->button_lessView,Frame2006,150,300,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_lessView,signal_butt_lessview);

    ui->make_Frame_objects("Next Dart",Frame2006->button_NextDart,Frame2006,350,260,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_NextDart,signal_butt_nextDart2006);
    
    ui->make_Frame_objects("back",Frame2006->button_back,Frame2006,350,380,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame2006->button_back,signal_butt_back);

    ui->hide_frame(*Frame2006);
}

void qt_Ini6020Frame()
{
    Frame6020 = new struct frame6020;
    
    //到这里完成基本初始化

    ui->make_Frame_objects(QString::number(Frame6020->dart_index),Frame6020->label_debug_which,Frame6020,250,30,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("debuging dart :",Frame6020->label_dart,Frame6020,10,30,250,LABEL_WIDE,LABEL_WIDE);
    ui->make_Frame_objects("Angle :",Frame6020->label_angle,Frame6020,0,100,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);

    ui->make_Frame_objects(QString::number(Dart_data[12]->getvalue()),Frame6020->label_show_data_angle,Frame6020,150,100,LABEL_LENTH,LABEL_WIDE,LABEL_WIDE);
 

    ui->make_Frame_objects("add Angle",Frame6020->button_addAngle,Frame6020,0,200,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame6020->button_addAngle,signal_butt_addAngle6020);

    ui->make_Frame_objects("less Angle",Frame6020->button_lessAngle,Frame6020,0,300,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame6020->button_lessAngle,signal_butt_lessAngle6020);

    ui->make_Frame_objects("Next Dart",Frame6020->button_NextDart,Frame6020,350,260,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame6020->button_NextDart,signal_butt_nextDart6020);
    
    ui->make_Frame_objects("back",Frame6020->button_back,Frame6020,350,380,BUTTON_LENTH,BUTTON_WIDE,15);
    ui->make_connect(&Frame6020->button_back,signal_butt_back);

    ui->hide_frame(*Frame6020);
}

void init_dart_data_watcher()
{
    for (int i = 0; i < DART_DATA_NUM; i++)
    {
        Dart_data[i]  = new Watch::watcher<float>;
    }
    Read_data_watcher(filename,Dart_data,DART_DATA_NUM);//对不起这样写真的很唐
    for (int i = 0; i < DART_DATA_NUM; i++)
    {
        ui->make_connect(Dart_data[i],signal_watcher);
    }
}