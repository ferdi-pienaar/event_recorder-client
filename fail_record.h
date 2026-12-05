/*
 *
 */
#pragma once

// A snapshot of the app state when a failure happens.
struct FailRecord
{
    struct
    {
        unsigned free = 0;
        unsigned available = 0;
    } pool;

    unsigned queue_num_items[2];
};
