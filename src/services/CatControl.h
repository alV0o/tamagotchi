#ifndef TAMAGOTCHI_CATCONTROL_H
#define TAMAGOTCHI_CATCONTROL_H
#include "CatBehavior.h"

//формирует следующие действия и составляет цепочку действий кота
class CatControl {
private:
    struct CatStatusWeight {
        CatStatus status;
        int weight;
    };
    struct CatActionWeight {
        CatBehavior::CatAction action;
        int weight;
    };
    struct CatStatusConfig {
        CatStatus status;
        std::vector<CatStatusWeight> available_statuses;
        std::vector<CatActionWeight> available_actions;
    };
    std::vector<CatStatusConfig> configs;
    void fill_configs();
    CatBehavior* _cat_behavior;
    CatStatus current_status;
    CatBehavior::CatAction current_action = CatBehavior::CatAction::NONE;
    uint32_t _full_duration_status_ms = 0; //длительность статуса в мс
    uint32_t _current_duration_status_ms = 0; //пройденное время статуса в мс
    uint32_t _status_ms = 0;
    uint32_t _action_ms = 0;
    uint32_t _generation_action_ms = 0;
    bool _can_generate_status = true; //флаг для генерации большого события. действия генерируются каждую секунду, им флаг не нужен.
    void generate_status();
    void generate_action();
    void completion_status();
    void completion_action();
public:
    CatControl(CatBehavior* cat_behavior);
    void update(uint32_t delta_ms);
};


#endif //TAMAGOTCHI_CATCONTROL_H
