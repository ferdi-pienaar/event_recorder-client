/*
 *
 */

#include "message.h"
#include <new> // bad_alloc

EventMsgPool *Message::msg_pool = nullptr;

unsigned Message::c_id = 0;

void Message::set_pool(EventMsgPool *mp)
{
    msg_pool = mp;
}

// Override operator new
void *Message::operator new(std::size_t size)
{
    uint8_t *p = msg_pool->get_buf();
    if (!p)
        throw std::bad_alloc();
    return p;
}

// Override operator delete
void Message::operator delete(void *p) noexcept
{
    EventMsgPool::put_buf(reinterpret_cast<uint8_t *>(p));
}
