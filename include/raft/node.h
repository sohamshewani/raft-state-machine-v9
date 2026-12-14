// node.h: Node management for the Raft consensus protocol implementation

#ifndef RAFT_NODE_H
#define RAFT_NODE_H

#include <functional>
#include <mutex>
#include <condition_variable>
#include <optional>
#include "config.h"

class Node {
public:
    Node(const Config& config, std::function<void()> on_state_change);
    ~Node();

    void initialize();
    void handle_message(const std::string& message);
    void start_election();
    void become_follower();
    void become_candidate();
    void become_leader();
    void append_entries(const std::vector<LogEntry>& entries);
    void apply_log_entries(const std::vector<LogEntry>& entries);

private:
    void heartbeat();
    void send_heartbeat();
    void on_message_received(const std::string& message);
    void on_heartbeat_timeout();
    void on_election_timeout();
    void on_leader_timeout();

    Config config;
    std::function<void()> on_state_change;
    std::mutex mutex;
    std::condition_variable condition_variable;
    std::optional<int> current_term;
    std::optional<std::string> voted_for;
    std::optional<int> last_log_index;
    std::optional<int> last_log_term;
    std::optional<int> last_applied_index;
    std::optional<int> commit_index;
    std::optional<int> next_index;
    std::optional<int> match_index;
    bool is_leader;
    bool is_election_in_progress;
};

#endif // RAFT_NODE_H