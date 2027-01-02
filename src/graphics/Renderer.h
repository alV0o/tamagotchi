#ifndef TAMAGOTCHI_RENDERER_H
#define TAMAGOTCHI_RENDERER_H
#include "models/AnimationModel.h"
#include "models/Cat.h"
#include <TFT_eSPI.h>

//метаданные из бинарника со спрайтами
struct SpriteHeader {
    uint16_t width = 0;
    uint16_t height = 0;
};

//отрисовывает кадр
class Renderer {
public:
    static void print_sprite(Cat &cat, TFT_eSprite &sprite);
    static void print_sprite(AnimationModel &model, TFT_eSprite &sprite);
private:
    void check_status();
    static void draw_layer(
        TFT_eSprite &sprite,
        const char* path,
        uint8_t id,
        int x,
        int y,
        SpriteHeader &header
    );
    static_assert(sizeof(SpriteHeader) == 4); //какая то штука непонятно зачем
};


#endif //TAMAGOTCHI_RENDERER_H
