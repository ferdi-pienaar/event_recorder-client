/*
 * This is the client's command-line interface to a human operator.
 * It displays the data created by the event generator.
 * It depends only on the abstract interface record_table_manager_itf.h. It is independent of
 * the number and type of Event_record::Tables owned by its Event_record::Table_manager.
 */
#include "operator.h"
#include "record_table_manager_itf.h"
#include <iostream>
#include <regex>

std::map<std::string, std::string> Operator::m_commands = {
    {"dump", " <table regex>, or enter to display all tables"},
    {"state", " <table regex>, or enter to display state of all tables"},
    {"enable", " <table regex>, or enter to enable all tables"},
    {"disable", " <table regex>, or enter to disable all tables"},
    {"oneshot", " <table regex>, or enter to set all tables to oneshot mode"},
    {"rollover", " <table regex>, or enter to set all tables to rollover mode"},
    {"clear", " <table regex>, or enter to clear all tables"},
    {"size", " <table regex, e.g. .* for all> <number of entries>"}};

// Note: this fn never returns.
void Operator::run() const
{
    linenoiseSetCompletionCallback(completion);
    linenoiseSetHintsCallback(hints);
    linenoiseHistorySetMaxLen(64);

    while (true)
    {
        if (handle_command() == false)
        {
            std::cout << "Command failed on one or more tables." << std::endl;
        }
    }
}

// Read line from stdin and make corresponding calls to Table Manager.
// Example commands: "e": enable all tables, since 'e' suffices to identify the command.
//                   "si ^ti 100": set the size of tables with names starting with "ti" to 100.
//                   "si .* 10": set all tables to size 10.
// You may use only the initial letters of each command, but must write at least "si" to
// distinguish "size" from "state", and "di" to distinguish "disable" from "dump".
// If you hit tab, the first word is completed, based on the letters already entered.
bool Operator::handle_command() const
{
    char *input = linenoise("> ");
    if (input == nullptr)
    {
        exit(0);
    }

    // input is what operator entered, after completions.
    std::istringstream line(input);
    std::string cmd;
    std::string match_string; // Apply action to the tables whose names match this substring.
    line >> cmd >> match_string;
    std::regex r(match_string);

    // Lambda returns true if the table's name matches the regular expression in r.
    auto matcher = [&](const std::string &table_name) { return regex_search(table_name, r); };

    bool result = handle_command(cmd, line, matcher);

    linenoiseHistoryAdd(input);
    linenoiseFree(input);
    return result;
}

bool Operator::handle_command(const std::string &cmd, std::istringstream &line,
                              const std::function<bool(const std::string &)> &matcher) const
{
    if (std::string("dump").rfind(cmd, 0) == 0) // Before "disable", so "d" is "dump" not "disable".
    {
        return m_mgr.dump_tables(matcher);
    }
    if (std::string("state").rfind(cmd, 0) == 0) // Before "size", so "s" is "state" not "size".
    {
        return m_mgr.dump_tables_state(matcher);
    }
    if (std::string("enable").rfind(cmd, 0) == 0)
    {
        return m_mgr.enable_tables(matcher, true);
    }
    if (std::string("disable").rfind(cmd, 0) == 0)
    {
        return m_mgr.enable_tables(matcher, false);
    }
    if (std::string("oneshot").rfind(cmd, 0) == 0)
    {
        return m_mgr.oneshot_tables(matcher, true);
    }
    if (std::string("rollover").rfind(cmd, 0) == 0)
    {
        return m_mgr.oneshot_tables(matcher, false);
    }
    if (std::string("clear").rfind(cmd, 0) == 0)
    {
        return m_mgr.clear_tables(matcher);
    }
    if (std::string("size").rfind(cmd, 0) == 0)
    {
        unsigned size = 0;
        line >> size;
        return m_mgr.size_tables(matcher, size);
    }
    std::cout << "unknown command: " << cmd << std::endl;
    return false;
}

// Registered with linenoise to complete line when operator presses tab key.
void Operator::completion(const char *buf, linenoiseCompletions *lc)
{
    // Compare buf to commands to complete them.
    // If buf is longer than any command, suggest no completion.
    for (const auto& cmd : m_commands)
    {
        // If letters in buf match a command so far, add that command to possible completions.
        if (strncmp(buf, cmd.first.c_str(), strlen(buf)) == 0)
        {
            linenoiseAddCompletion(lc, cmd.first.c_str());
        }
    }
}

// Registered with linenoise to provide hint.
//  bold: 1 bold, 2 faint, 3 italic, 4 underline, 5 toggle bright/faint, 7 reverse bg and text
char *Operator::hints(const char *buf, int *color, int *bold)
{
    for (const auto& cmd : m_commands)
    {
        // If buf exactly matches a command, display its hint.
        if (strcmp(buf, cmd.first.c_str()) == 0)
        {
            *bold = 3; // italic
            *color = 35; // magenta
            return (char *)cmd.second.c_str();
        }
    }
    return nullptr;
}
