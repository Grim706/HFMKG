#ifndef PUERTA_H
#define PUERTA_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node.hpp>

namespace godot {

class Puerta : public Area2D {
    GDCLASS(Puerta, Area2D)

private:
    bool player_en_puerta = false;
    bool ya_activada = false;

protected:
    static void _bind_methods();

public:
    Puerta();
    ~Puerta();

    void _ready() override;
    void _process(double delta) override;

    void _on_body_entered(Node *body);
    void _on_body_exited(Node *body);
};

} // namespace godot

#endif