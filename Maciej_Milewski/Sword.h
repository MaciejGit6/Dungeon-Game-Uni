#pragma once
#include "Weapon.h"
#include "Player.h"

class Sword : public Weapon {
public:
    Sword() : Weapon(15) {}

    std::string getSymbol() const override { return "/"; }
    std::string getName() const override { return "Iron Sword"; }

    void onEquip(Player& p) override {
        // jesli juz jest dwureczna
        Weapon* lw = dynamic_cast<Weapon*>(p.getLeftHand());
        Weapon* rw = dynamic_cast<Weapon*>(p.getRightHand());
        if ((lw && lw->isTwoHanded()) || (rw && rw->isTwoHanded()))
            p.clearHands();

        //jesli jest w dłoni->usunąć
        if (p.getRightHand() == this) {
            p.equipRight(nullptr);
        }

        else if (p.getLeftHand() == this) {
            p.equipLeft(nullptr);
        }

        else if (p.getRightHand() == nullptr) {
            p.equipRight(this);
        }
        else if (p.getLeftHand() == nullptr) {
            p.equipLeft(this);
        }
        else {
            // jesli obie rece są zajete -> zamiana w prawej
            p.equipRight(this);
        }
    }
};