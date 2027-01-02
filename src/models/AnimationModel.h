#ifndef TAMAGOTCHI_ANIMATIONMODEL_H
#define TAMAGOTCHI_ANIMATIONMODEL_H
#include <string>

//класс для всяких кружек, каминов, окон и тд
class AnimationModel {
public:
    AnimationModel(std::string name, int count);
    int x, y;
    int id_sprite;
    std::string name; //название для типа модели, который поможет при нахождении спрайтов
                      //(fire_1, fire_2, etc.)
                      //наверное корректнее заменить на enum (FIRE = "fire", CUP = "cup"),
                      //но непонятно где хранить этот enum
    int count; //количество спрайтов, нужен для определения длины цикла до обнуления
};

#endif //TAMAGOTCHI_ANIMATIONMODEL_H
