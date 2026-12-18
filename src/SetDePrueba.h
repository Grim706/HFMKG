#ifndef SET_DE_PRUEBA_H
#define SET_DE_PRUEBA_H
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "Player/ninja.h"
namespace godot {

    class SetDePrueba: public Node2D {
        GDCLASS(SetDePrueba, Node2D);
        private:
          Node2D *contenedor_mapa = nullptr;
          Ninja *player = nullptr;
        static int score;
        
        protected:
        static void _bind_methods();

        public:
           
            void _ready() override;
            void add_score(int amount);
            int get_score() const;
            void reset_score();



    };
}
#endif