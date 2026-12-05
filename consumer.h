/*
 */
#pragma once

#include "queue.h"
#include <array>
#include <thread>

namespace Event_record
{
template <typename ENTRY> class Table_event_itf;
}

class Consumer
{
public:
    Consumer(std::array<EventMsgQueue, 2> &q, unsigned rx_int1, unsigned rx_int2)
        : m_queue(q)
    {
        m_rx_interval[0] = rx_int1;
        m_rx_interval[1] = rx_int2;
    }

    void start();

private:
    void thread_entry(unsigned id);
    void receive(unsigned id);

    std::array<EventMsgQueue, 2> &m_queue;
    std::array<std::thread, 2> m_thread;
    std::array<unsigned, 2> m_rx_interval;
};
