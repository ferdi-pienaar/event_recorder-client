/*
 *
 */
#pragma once
#include "buf_pool.h"
#include <cstddef>

struct Event;

// Msg carries an ID and a reference to Event.
struct Message
{
    static void set_pool(EventMsgPool *mp);
    Message(Event &e) : id(c_id++), event(&e) {}
    void *operator new(std::size_t size);
    void operator delete(void *p) noexcept;

    unsigned id;
    Event *event;
    static unsigned c_id;
    static EventMsgPool *msg_pool;
};
