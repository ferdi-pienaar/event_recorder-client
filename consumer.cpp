/*
 */
#include "consumer.h"
#include "event.h"
#include "message.h"
#include "record_table_event_itf.h"
#include <chrono>
#include <iostream>

using namespace std::chrono;

void Consumer::start()
{
    m_thread[0] = std::thread(&Consumer::thread_entry, this, 0);
    m_thread[1] = std::thread(&Consumer::thread_entry, this, 1);
}

void Consumer::thread_entry(unsigned queue_index)
{
    while (true)
    {
        std::this_thread::sleep_for(milliseconds(m_rx_interval[queue_index]));
        receive(queue_index);
    }
}

// Handle all the messages in the queue.void
void Consumer::receive(unsigned queue_index)
{
    Message *msg = nullptr;
    while (m_queue[queue_index].deq(msg))
    {
        //std::cout << queue_index << " RX: " << msg->id << std::endl;
        msg->event->end();

        // Free msg that was allocated by the consumer.
        delete (msg);
    }
}
