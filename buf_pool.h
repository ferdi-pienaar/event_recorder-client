/*
 *
 */
#pragma once

//#include "message.h"
#include "seq_buf_pool.h"

constexpr unsigned NUM_BUFS = 8;
constexpr unsigned BUF_SIZE = 16;

using EventMsgPool = SeqBufPool::Pool<NUM_BUFS, BUF_SIZE>;
