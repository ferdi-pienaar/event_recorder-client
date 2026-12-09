/*
 */
#pragma once

#include "queue.h"
#include <thread>

namespace Event_record
{
template <typename ENTRY> class Table_event_itf;
}

class Consumer
{
public:
    Consumer(EventMsgQueue &q, unsigned rx_int) : m_queue(q), m_rx_interval(rx_int) {}
    void start();

private:
    void thread_entry();
    void receive();

    EventMsgQueue &m_queue;
    std::thread m_thread;
    unsigned m_rx_interval;
};
