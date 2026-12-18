#ifndef PUERTA_AUTOMATICA_H
#define PUERTA_AUTOMATICA_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/node.hpp>

namespace godot {

class PuertaAutomatica : public Area2D {
    GDCLASS(PuertaAutomatica, Area2D)

private:
    bool transicion_iniciada = false;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _on_body_entered(Node *body);
};

} // namespace godot

#endif
