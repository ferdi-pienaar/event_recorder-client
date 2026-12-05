/*
 */
#pragma once

#include "event.h"
#include "buf_pool.h"
#include "fail_record.h"
#include "queue.h"
#include <array>
#include <thread>
#include <vector>

namespace Event_record
{
template <typename ENTRY> class Table_event_itf;
}

class Producer
{
public:
    Producer(std::vector<Event_record::Table_event_itf<Event> *>et, Event_record::Table_event_itf<FailRecord> &ft,
             std::array<EventMsgQueue, 2> &q, EventMsgPool &mp, unsigned tx_int,
             unsigned realloc_d, unsigned resend_d)
        : m_event_table(et), m_fail_table(ft), m_queue(q), m_msg_pool(mp), m_tx_interval(tx_int), m_realloc_delay(realloc_d),
          m_resend_delay(resend_d)
    {
    }

    void start();

private:
    void thread_entry();
    void produce_event(unsigned queue_id);
    bool send(Message *, unsigned queue_id);

    std::vector<Event_record::Table_event_itf<Event> *>m_event_table;
    Event_record::Table_event_itf<FailRecord> &m_fail_table;
    std::array<EventMsgQueue, 2> &m_queue;
    EventMsgPool &m_msg_pool;
    std::thread m_thread;
    const unsigned m_tx_interval;
    const unsigned m_realloc_delay;
    const unsigned m_resend_delay;
};
