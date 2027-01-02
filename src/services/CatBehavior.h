#ifndef TAMAGOTCHI_CATBEHAVIOR_H
#define TAMAGOTCHI_CATBEHAVIOR_H
#include <string>
#include <vector>
#include "../models/Cat.h"

class CatBehavior {
private:
    enum class BodyPart : uint8_t {
        HEAD,
        BODY,
        TAIL,
        PAW,
        EYES
    };
    struct Instruction {
        uint32_t ms;
        BodyPart type;
        uint8_t id_sprite;
    };
    Cat* _cat;
    using Timeline = std::vector<Instruction>;
    bool swipe(std::string name, uint32_t &ms, Timeline &instructions, Timeline::iterator &it); //метод переключения состояния
    Timeline _instructions;
    Timeline::iterator _it;
    Timeline _action_instructions;
    Timeline::iterator _action_it;
    Timeline parsing_instruction(std::string name);
public:
    enum class CatAction {
        NONE,
        SLEEP_TAIL,
        SLEEP_EAR,
        LOOK_AROUND
    };
    CatBehavior(Cat *cat);//указатель на реальный экземпляр
    void sleep(uint32_t &ms);
    void sit(uint32_t &ms);
    void action(CatAction action, uint32_t &ms);
    void move(uint32_t &ms);
    void something(uint32_t &ms);
    bool check_status(CatStatus target_status);
    bool can_change_status = true;
    bool can_change_action = true;
};
#endif //TAMAGOTCHI_CATBEHAVIOR_H
