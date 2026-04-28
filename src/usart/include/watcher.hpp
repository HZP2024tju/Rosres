#ifndef WATCHER_HPP_
#define WATCHER_HPP_

#include "stdlib.h"
#include <QObject>

namespace Watch
{
class watcher_base : public QObject
{
    Q_OBJECT
    
    public:
    
    signals:
    void valueChange();    //信号函数
};

template<typename R>
class watcher : public watcher_base
{
    
    public:
    watcher(R data = 0)
    {
        value = data;
    }
    
    void setvalue(R data)       //我们仅通过这种方法改变value
    {
        value = data;
        emit valueChange();   
    }

    void addvalue(R add_data)
    {
        value +=add_data;
        emit valueChange();
    }

    inline R getvalue(){return value;};
    
    ~watcher(){};
    private:
    R value;
};

}


#endif