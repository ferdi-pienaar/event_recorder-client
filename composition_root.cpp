/*
 *
 */
#include "buf_pool.h"
#include "consumer.h"
#include "event.h"
#include "message.h"
#include "operator.h"
#include "operator_helper.h"
#include "producer.h"
#include "queue.h"
#include "record_table.h"
#include "record_table_manager.h"
#include <iostream>

static_assert(BUF_SIZE >= sizeof(Message), "Message fits in buffer.");

using namespace Event_record;

static void init_params(int argc, char *argv[], unsigned &tx_interval, unsigned &rx_interval1,
                        unsigned &rx_interval2, unsigned &realloc_delay, unsigned &resend_delay)
{
    if (argc > 1)
    {
        tx_interval = strtoul(argv[1], nullptr, 0);
    }
    if (argc > 2)
    {
        rx_interval1 = strtoul(argv[2], nullptr, 0);
    }
    if (argc > 3)
    {
        rx_interval2 = strtoul(argv[3], nullptr, 0);
    }
    if (argc > 4)
    {
        realloc_delay = strtoul(argv[4], nullptr, 0);
    }
    if (argc > 5)
    {
        resend_delay = strtoul(argv[5], nullptr, 0);
    }
    std::cout << tx_interval << " " << rx_interval1 << " " << rx_interval2 << " " << realloc_delay << " " << resend_delay << std::endl;
}

int main(int argc, char *argv[])
{
    unsigned tx_interval = 1000;
    unsigned rx_interval1 = 1000;
    unsigned rx_interval2 = 3000;
    unsigned realloc_delay = 500;
    unsigned resend_delay = 500;
    init_params(argc, argv, tx_interval, rx_interval1, rx_interval2, realloc_delay, resend_delay);

    EventMsgPool msg_pool;
    Message::set_pool(&msg_pool);

    Table<Event> ttable0(Table_init_config().size(20).enable(), dump_event_cb, dump_table_state_cb);
    Table<Event> ttable1(Table_init_config().size(20).enable(), dump_event_cb, dump_table_state_cb);
    Table<FailRecord> ftable(Table_init_config().size(20).enable(), dump_fail_cb, dump_table_state_cb);
    Table_manager table_mgr({{"t0", ttable0}, {"t1", ttable1}, {"alloc_fail", ftable}}, operator_result_cb, operator_out_cb);

    // Start producer and consumer tasks that communicate via msg_queues.
    std::array<EventMsgQueue, 2> msg_queue;
    Producer tx({&ttable0, &ttable1}, ftable, msg_queue, msg_pool, tx_interval, realloc_delay, resend_delay);
    tx.start();
    Consumer rx1(msg_queue[0], rx_interval1);
    rx1.start();
    Consumer rx2(msg_queue[1], rx_interval2);
    rx2.start();

    Operator oper(table_mgr);
    oper.run();
    return 0;
}
