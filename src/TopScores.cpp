#include "TopScores.h"

#include <godot_cpp/variant/dictionary.hpp>
#include <algorithm>
#include <utility>

using namespace godot;

void TopScores::_bind_methods() {
    ClassDB::bind_method(D_METHOD("submit_score", "player", "score"), &TopScores::submit_score);
    ClassDB::bind_method(D_METHOD("get_ranking"), &TopScores::get_ranking);
    ClassDB::bind_method(D_METHOD("clear"), &TopScores::clear);
}

std::vector<TopScores::ScoreEntry> TopScores::get_sorted_entries() {
    std::vector<ScoreEntry> entries;
    entries.reserve(heap.size());

    while (!heap.is_empty()) {
        entries.push_back(heap.get());
    }

    for (const ScoreEntry& entry : entries) {
        heap.insert(entry);
    }

    std::vector<ScoreEntry> sorted = entries;
    std::reverse(sorted.begin(), sorted.end());
    return sorted;
}

void TopScores::submit_score(const String& player, int score) {
    ScoreEntry candidate{ std::string(player.utf8().get_data()), score };

    if (!heap.is_full()) {
        heap.insert(std::move(candidate));
        return;
    }

    if (candidate.score >= heap.top().score) {
        heap.get();
        heap.insert(std::move(candidate));
    }
}

bool TopScores::can_submit_score(int score) const {
    if (score <= 0) {
        return false;
    }

    if (!heap.is_full()) {
        return true;
    }

    return score >= heap.top().score;
}

Array TopScores::get_ranking() {
    Array result;
    std::vector<ScoreEntry> sorted = get_sorted_entries();
    result.resize(static_cast<int>(sorted.size()));

    for (std::size_t i = 0; i < sorted.size(); ++i) {
        Dictionary item;
        item["rank"] = static_cast<int>(i + 1);
        item["player"] = String::utf8(sorted[i].player.c_str());
        item["score"] = sorted[i].score;
        result[static_cast<int>(i)] = item;
    }

    return result;
}

void TopScores::clear() {
    heap.clear();
}