#ifndef SCORES_BOARD_H
#define SCORES_BOARD_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/string.hpp>

#include <cstddef>
#include <string>
#include <vector>
#include <heap.hpp> // Ajusta la ruta de include según cómo tengas configurado DeSiGNAR

namespace godot {

class TopScores : public RefCounted {
    GDCLASS(TopScores, RefCounted)

public:
    ~TopScores() noexcept override = default;

private:
    struct ScoreEntry {
        std::string player;
        int score;

        bool operator<(const ScoreEntry& other) const {
            if (score != other.score) {
                return score < other.score;
            }
            return player > other.player;
        }
    };

    static constexpr Designar::nat_t MAX_PLAYERS = 20;
    Designar::FixedHeap<ScoreEntry, std::less<ScoreEntry>, MAX_PLAYERS> heap;

    std::vector<ScoreEntry> get_sorted_entries();

protected:
    static void _bind_methods();

public:
    TopScores() = default;

    void submit_score(const String& player, int score);
    bool can_submit_score(int score) const;
    Array get_ranking();
    void clear();
};

} // namespace godot

#endif // GODOT_TOP_SCORES_BOARD_H