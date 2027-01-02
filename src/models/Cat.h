#ifndef TAMAGOTCHI_CAT_H
#define TAMAGOTCHI_CAT_H

enum class CatStatus{IDLE, SLEEP};
enum class EyesSprite{OPEN, CLOSE, LEFT_CLOSE, RIGHT_CLOSE};
enum class PawSprite{SMTH};
enum class BodySprite{SMTH};
enum class HeadSprite{LEFT, RIGHT, FRONT, BACK};
enum class TailSprite{STATIC_UP, SLOWLY, FASTLY};

class Cat {
public:
    int x, y;
    CatStatus status;
    HeadSprite head;
    TailSprite tail;
    BodySprite body;
    PawSprite paws[4];
    EyesSprite eyes;
};

#endif //TAMAGOTCHI_CAT_H
