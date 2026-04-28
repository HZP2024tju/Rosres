#include "serial.hpp"

static std::string port;
static int boterate;

static float data[18] = {0};
static uint8_t tx_data[7] = {0};
static uint8_t read_data[5] = {0};
static int dart_cmd = 0;

void  unpack(const usart::usart::ConstPtr& ptr)//传入只读消息指针
{
    if (ptr->cmd >> 4 == 0xA)
    {
        dart_cmd = ptr->cmd;
        data[0] = ptr->data;
    } 
    else if ((ptr->cmd >> 4) == 0xB)
    {
        data[ptr->cmd & 0x0F] = ptr->data;   //接收数据 1-15
    }
}

int main(int argc,char** argv)            //我们让这个节点作为发布节点
{
    ros::init(argc,argv,"uart_res");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe("usart_res",10,unpack);//串口节点作为订阅方,向下位机发送数据
    ros::Publisher  pub  = nh.advertise<usart::usart>("usart_force",10);
    usart::usart message;

    serial::Serial port_test;
    
    if (!nh.getParam("head",port))          //这里可以从config文件中获取参数,留给大一的写了
    {
        ROS_INFO("no config Using head: 0xC6\n");
        tx_data[0] = 0xC6;
    }
    
    if(!nh.getParam("port_name",port))
    {
        ROS_INFO("no config Using port: /dev/ttyUSB0\n");
        port = "/dev/ttyUSB0";
    }
    if(!nh.getParam("boterate",boterate))
    {
        ROS_INFO("no config Using boterate: 115200\n");
        boterate = 115200;
    }

    port_test.setPort(port);
    port_test.setBaudrate(boterate);
    serial::Timeout tout = serial::Timeout::simpleTimeout(1000);
    port_test.setTimeout(tout);
    try
    {
        port_test.open();
    }
    catch(const std::exception& e)
    {
        ROS_ERROR_STREAM("port is not opened");
    }
    ROS_INFO("\nport is opened\n");

    ros::Rate loop(100);//指定循环频率 100hz
    int send_count = 0; //指定当前命令码

    while(ros::ok())
    {
        if (send_count == 0)
        {
            tx_data[1] = dart_cmd;  //为0则设置状态命令
            std::memcpy(&tx_data[2],&data[send_count],sizeof(float));//传递index
           // ROS_INFO("cmd 0x%x :debuging index: %.1f",tx_data[1],data[0]);
        }
        else if(data[send_count] != 0)  
        {
            tx_data[1] = 0xB0 | send_count;  //不为零则发送数据
            std::memcpy(&tx_data[2],&data[send_count],sizeof(float));
          //  ROS_INFO("sending 0x%x : %.5f",tx_data[1] ,data[send_count]);
        }//论石山是怎么来的
        
        port_test.write(tx_data,6);

        if(port_test.available())
        {                                   //一般不会进这里
            port_test.read(read_data,4);
            ROS_INFO("Readind from port: %x %x %x %x\n", read_data[0],read_data[1],read_data[2],read_data[3]);
            std::memcpy(&message.data,&read_data[0],sizeof(float) );
            pub.publish(message);   //向qt节点发送力传感数据
        }
        

        send_count++;
        if(send_count > DART_DATA_NUM)
        {
            send_count = 0;
        }
        ros::spinOnce();
        loop.sleep();
    }

    return 0;
}
