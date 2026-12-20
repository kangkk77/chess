// 负责人：成员 B（玩家抽象基类）
#include "Player.h"

Player::Player(Side side, const QString& name, QObject* parent) 
    :QObject(parent), side_(side), name_(name) {
}

Side Player::side() const{
    return side_;
}

const QString& Player::name() const{
    return name_;
}

void Player::setName(const QString& name) {
    name_ = name;
}
