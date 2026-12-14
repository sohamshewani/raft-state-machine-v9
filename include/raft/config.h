// config.h: Configuration settings for the Raft consensus protocol implementation

#ifndef RAFT_CONFIG_H
#define RAFT_CONFIG_H

#include <string>
#include <vector>
#include <optional>

struct Config {
    std::string node_id;
    std::vector<std::string> peers;
    int heartbeat_interval_ms = 1000;
    int election_timeout_ms = 5000;
    int log_entry_size_limit = 1024 * 1024;
    std::optional<int> leader_timeout_multiplier = 2;
    bool is_leader = false;
    bool is_election_in_progress = false;
    std::optional<int> current_term = 0;
    std::optional<std::string> voted_for = std::nullopt;
    std::optional<int> last_applied_index = 0;
    std::optional<int> commit_index = 0;
    std::optional<int> last_log_index = 0;
    std::optional<int> last_log_term = 0;
};

#endif // RAFT_CONFIG_H