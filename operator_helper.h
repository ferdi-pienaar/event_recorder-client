/*
 * Helper functions used by the operator that manages and dumps the record tables.
 */
#pragma once
#include "event.h"
#include "fail_record.h"
#include "record_table_op_itf.h"
#include <string>

void dump_event_cb(const Event &entry);
void dump_fail_cb(const FailRecord &entry);
void dump_table_state_cb(const Event_record::Table_op_itf &t);
void operator_out_cb(const std::string &);
void operator_result_cb(Event_record::Table_op_itf::Result r, const std::string &name);
