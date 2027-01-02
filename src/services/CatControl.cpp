#include "CatControl.h"

CatControl::CatControl(CatBehavior *cat_behavior) {
    _cat_behavior = cat_behavior;
}

void CatControl::generate_status() {
    current_status = CatStatus::SLEEP;



    _full_duration_status_ms = 15000;
    _current_duration_status_ms = 0;
}

void CatControl::completion_status() {
    if (current_status == CatStatus::SLEEP) _cat_behavior->sleep(_status_ms);
}

void CatControl::generate_action() {
    if (current_action == CatBehavior::CatAction::SLEEP_TAIL)
        current_action = CatBehavior::CatAction::NONE;
    else
        current_action = CatBehavior::CatAction::SLEEP_TAIL;

    _action_ms = 0;
    _generation_action_ms = 0;

    completion_action();
}

void CatControl::completion_action() {
    _cat_behavior->action(current_action, _action_ms);
}

void CatControl::update(uint32_t delta_ms) {
    _status_ms += delta_ms;//увеличиваем таймер для статуса кота
    _action_ms += delta_ms;//увеличиваем таймер для действия кота


    //начинаем отсчет длительности с момента завершения подготовки
    if (_cat_behavior->check_status(current_status)) {
        _current_duration_status_ms += delta_ms;
        _generation_action_ms += delta_ms;//увеличиваем таймер для КД генерации действия
    }

    //если прошла заданная длительность на сценарий, то контрол готов генерировать новый статус
    if (_current_duration_status_ms >= _full_duration_status_ms) _can_generate_status = true;

    //генерация нового статуса если контрол готов и все инструкции выполнены
    if (_can_generate_status && _cat_behavior->can_change_status && _cat_behavior->can_change_action) {
        generate_status();
        _can_generate_status = false;
    }

    //генерация нового побочного действия если прошла 1с, закончилось прошлое действие,
    //контрол не готов сгенерировать новый статус и статус закончил подготовку
    if (_generation_action_ms >= 2450
        && _cat_behavior->can_change_action
        && !_can_generate_status
        && _cat_behavior->check_status(current_status)) generate_action();
    //итерация выполнения действия, если оно не закончилось и статус находится не в подготовительном состоянии
    else if (_cat_behavior->check_status(current_status) && !_cat_behavior->can_change_action) completion_action();
    //итерация выполнения статуса если контрол не готов сгенерировать новое, либо инструкция уже выполняется
    if (!_can_generate_status || !_cat_behavior->can_change_status) completion_status();
}
