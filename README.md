# Introduction
This project is an example client of these libraries:
- [event_recorder](https://github.com/ferdi-pienaar/event_recorder)
- [seq_buf_pool](https://github.com/ferdi-pienaar/seq_buf_pool)
- [strqueue](https://github.com/ferdi-pienaar/strqueue)

The producer thread gets a reference to an event from the event_recorder Table corresponding to the consumer that will handle the event, and writes the begin-time of event-processing in it. The producer then sends the reference to the event in a message that's received by one of the consumer threads. The consumer thread updates the event with the end-time of the event processing.

The operator can display the recorded events in each table, showing the varying delays between the beginning and end of event-handling. This illustrates a typical use of the event tables: record timestamps corresponding to the beginning and end of event handling so the duration of event handling can be assessed.

Because there are 2 consumers that can handle events at different rates, fragmentation of the buffer pool can cause allocation to fail. If this happens, the producer creates a failure event record that captures the state of the queues and the message buffer pool at that time. This illustrates another typical use of the event tables: capturing the state of the system when a significant event happens. (To avoid cluttering the diagram, this third event table isn't illustrated below.)

The following diagram shows the three used libraries, in their namespaces Event_record, SeqBufPool, and StreamQueue.

```mermaid
---
config:
  layout: elk
  class:
    hideEmptyMembersBox: true
---

classDiagram

    CompositionRoot *--> Producer
    CompositionRoot *--> "2" Consumer
    CompositionRoot *--> Operator
    Table *--> Event
    Producer --> "2" EventMsgQueue : sends Messages to
    Consumer --> EventMsgQueue : receives Messages from
    EventMsgQueue --> Message : carries reference to
    Producer --> Event : writes to
    Consumer --> Event : writes to
    Producer --> Message : allocates and sends
    Consumer --> Message : receives and frees
    Message --> Event : carries reference to

    namespace Event_record {
        class TableManager
        class Table
    }

    namespace SeqBufPool { class Pool }
    namespace StreamQueue { class queue }

    EventMsgPool --|> Pool
    EventMsgQueue --|> queue

    Message --> EventMsgPool : allocates memory from
    TableManager --> Table : manages
    Producer --> Table : gets Event from
    Operator --> TableManager : displays and manages Table

```

# Building
To use libraries installed in non-standard location, configure like this:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=<install/path>
```
# Third-party software
This project uses [linenoise](https://github.com/antirez/linenoise) for command line completion and history. The full SHA of the version used is a473823d74b93eab2ba83480df16ed37617493f2.

The unchanged source files and license file are in third_pary/linenoise.
