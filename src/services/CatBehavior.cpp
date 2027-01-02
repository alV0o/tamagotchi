#include "CatBehavior.h"
#include <algorithm>
#include <vector>
#include <LittleFS.h>

CatBehavior::CatBehavior(Cat* cat) {
    _cat = cat;
}

bool CatBehavior::check_status(CatStatus target_status) {
    return _cat->status == target_status;
}

void CatBehavior::move(uint32_t &ms) { //заменить на нужные статусы и названия
    can_change_status = false;
    if (_cat->status == CatStatus::SLEEP) {
        if (!swipe("sleep_to_idle", ms, _instructions, _it)) return;
        _cat->status = CatStatus::IDLE;
    }

    if (_cat->status == CatStatus::IDLE) {
        can_change_status = swipe("idle", ms, _instructions, _it);
    }
}


void CatBehavior::action(CatAction action, uint32_t &ms) {
    std::string type;

    if (action == CatAction::SLEEP_TAIL)
        type = "sleep_tail";
    else if (action == CatAction::SLEEP_EAR)
        type = "sleep_ear";
    else if (action == CatAction::LOOK_AROUND)
        type = "look_around";
    else
        return;

    can_change_action = swipe(type, ms, _action_instructions, _action_it);
}

void CatBehavior::sit(uint32_t &ms) {
    can_change_status = false;
    if (_cat->status == CatStatus::SLEEP) {
        if (!swipe("sleep_to_idle", ms, _instructions, _it)) return;
        _cat->status = CatStatus::IDLE;
    }

    if (_cat->status == CatStatus::IDLE) {
        can_change_status = swipe("idle", ms, _instructions, _it);
    }
}

void CatBehavior::sleep(uint32_t &ms) {
    can_change_status = false;
    if (_cat->status == CatStatus::SLEEP) {
        can_change_status = swipe("sleep", ms, _instructions, _it);
    } else if (_cat->status == CatStatus::IDLE) {
        if (!swipe("idle_to_sleep", ms, _instructions, _it)) return;
        _cat->status = CatStatus::SLEEP;
    }
}

CatBehavior::Timeline CatBehavior::parsing_instruction(std::string name) {
    Timeline instructions;

    std::string path = "/instructions/"+name+".anim";
    auto file = LittleFS.open(path.c_str(), "r");
    BodyPart type;
    while (file && file.available()) {
        auto line = file.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) continue;
        if (line.startsWith("[")) {
            std::string temp_type = line.substring(1, line.length() - 1).c_str();
            if (temp_type == "head") type = BodyPart::HEAD;
            else if (temp_type == "body") type = BodyPart::BODY;
            else if (temp_type == "eyes") type = BodyPart::EYES;
            else if (temp_type == "paw") type = BodyPart::PAW;
            else if (temp_type == "tail") type = BodyPart::TAIL;
        } else {
            Instruction instruction;
            instruction.ms = line.substring(0, line.indexOf("=")).toInt();
            instruction.id_sprite = line.substring(line.indexOf("=") + 1).toInt();
            instruction.type = type;
            instructions.push_back(instruction);
        }
    }
    std::ranges::sort(instructions, std::ranges::less{}, &Instruction::ms);//если c++20 не поддерживается, то напишу свой компаратор
    file.close();
    return instructions;
}

bool CatBehavior::swipe(std::string name, uint32_t &ms, Timeline &instructions, Timeline::iterator &it) {

    if (instructions.empty()) { //парсим новые инструкции единоразово
        instructions = parsing_instruction(name);
        if (instructions.empty()) return false;//если получили пустую инструкцию
        it = instructions.begin();
    }

    while (it != instructions.end() && it->ms <= ms) { //если перескочили с 48 -> 112мс (условно)
        switch (it->type) {
            case BodyPart::HEAD:
                _cat->head = static_cast<HeadSprite>(it->id_sprite);
                break;
            case BodyPart::BODY:
                _cat->body = static_cast<BodySprite>(it->id_sprite);
                break;
            case BodyPart::TAIL:
                _cat->tail = static_cast<TailSprite>(it->id_sprite);
                break;
            case BodyPart::EYES:
                _cat->eyes = static_cast<EyesSprite>(it->id_sprite);
                break;
            case BodyPart::PAW:
                break;
        }

        ++it;
    }

    if (it == instructions.end()) {
        instructions.clear();
        ms = 0;//сбрасываем таймер
        return true;
    }

    return false;
}
