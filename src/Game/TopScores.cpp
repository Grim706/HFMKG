#include "TopScores.h"

#include <godot_cpp/variant/dictionary.hpp>
#include <utility>

using namespace godot;

void TopScores::_bind_methods() {
    ClassDB::bind_method(D_METHOD("submit_score", "player", "score"), &TopScores::submit_score);
    ClassDB::bind_method(D_METHOD("get_ranking"), &TopScores::get_ranking);
    ClassDB::bind_method(D_METHOD("clear"), &TopScores::clear);
}

Designar::DynArray<TopScores::ScoreEntry> TopScores::get_sorted_entries() {
    Designar::DynArray<ScoreEntry> entries;
    entries.reserve(heap.size());

    while (!heap.is_empty()) {
        entries.append(heap.get());
    }

    for (const ScoreEntry& entry : entries) {
        heap.insert(entry);
    }

    Designar::DynArray<ScoreEntry> sorted;
    sorted.reserve(entries.size());
    for (Designar::nat_t i = entries.size(); i > 0; --i) {
        sorted.append(entries[i - 1]);
    }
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
    Designar::DynArray<ScoreEntry> sorted = get_sorted_entries();
    result.resize(static_cast<int>(sorted.size()));

    for (Designar::nat_t i = 0; i < sorted.size(); ++i) {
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