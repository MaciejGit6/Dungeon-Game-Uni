#pragma once
#include "Weapon.h"
#include "Player.h"


class Axe : public Weapon {
public:
    Axe() : Weapon(20) {

    }

    std::string getName() const override { return "Axe"; }
    std::string getSymbol() const override { return "a"; }

    void onEquip(Player& p) override {
        // jesli dwureczna juz jest
        Weapon* lw = dynamic_cast<Weapon*>(p.getLeftHand());
        Weapon* rw = dynamic_cast<Weapon*>(p.getRightHand());
        if ((lw && lw->isTwoHanded()) || (rw && rw->isTwoHanded()))
            p.clearHands();

        // 
        if (p.getRightHand() == this) {
            p.equipRight(nullptr);
        }
        // 
        else if (p.getLeftHand() == this) {
            p.equipLeft(nullptr);
        }
        // najpierw bierze prawa
        else if (p.getRightHand() == nullptr) {
            p.equipRight(this);
        }
        else if (p.getLeftHand() == nullptr) {
            p.equipLeft(this);
        }
        else {
            //Jesli obie zajete, wymien w prawej
            p.equipRight(this);
        }
    }

};