/*
 */
#include "producer.h"
#include "message.h"
#include "record_table_event_itf.h"
#include <chrono>
#include <iostream>

using namespace std::chrono;

void Producer::start()
{
    m_thread = std::thread(&Producer::thread_entry, this);
}

void Producer::thread_entry()
{
    unsigned queue_id = 0;
    while (true)
    {
        auto next_send_time = steady_clock::now() + milliseconds(m_tx_interval);
        produce_event(queue_id);
        // Try to start the next event 1 sec after this one, regardless of how long send took.
        queue_id = (queue_id + 1) % 2;
        std::this_thread::sleep_until(next_send_time);
    }
}

void Producer::produce_event(unsigned queue_id)
{
    Event &event = m_event_table[queue_id]->get_write_entry();
    event.begin();

    bool sent = false;
    while (not sent)
    {
        try
        {
            // msg will be freed by the consumer.
            sent = send(new Message(event), queue_id);
        }
        catch (const std::bad_alloc &e)
        {
            // Pool is empty, wait for the consumer to put buffers and try again.
            //std::cerr << "Allocation failed: " << e.what() << std::endl;

            FailRecord &fr = m_fail_table.get_write_entry();
            fr.pool.available = m_msg_pool.num_available();
            fr.pool.free = m_msg_pool.num_free();
            fr.queue_num_items[0] = m_queue[0].numItems();
            fr.queue_num_items[1] = m_queue[1].numItems();

            std::this_thread::sleep_for(milliseconds(m_realloc_delay));
        }
    }
}

// todo: timeout or repeat counter after which we fail, but note that this function
// owns the msg, so that a simple abort (return without enqueing the msg) would be a resource leak.
bool Producer::send(Message *msg, unsigned queue_id)
{
    //std::cout << "TX " << msg->id << " on q" << queue_id << std::endl;
    while (true)
    {
        if (m_queue[queue_id].enq(msg))
        {
            return true;
        }
        std::cout << "TX " << msg->id << " enq failed: sleep and try again." << std::endl;
        std::this_thread::sleep_for(milliseconds(m_resend_delay));
    }
    return false;
}
