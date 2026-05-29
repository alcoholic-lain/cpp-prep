#include "Mission.h"
#include <iostream>
using namespace std;

Mission::Mission(int id, int x, int y)
    : id(id), x(x), y(y), acheve(0)
{
}

int Mission::getId() const { return id; }
int Mission::getX() const { return x; }
int Mission::getY() const { return y; }
int Mission::getAcheve() const { return acheve; }

void Mission::setId(int id) { this->id = id; }
void Mission::setX(int x) { this->x = x; }
void Mission::setY(int y) { this->y = y; }
void Mission::setAcheve(int acheve) { this->acheve = acheve; }

void Mission::afficher() const
{
    cout << "Mission [id=" << id
         << ", x=" << x
         << ", y=" << y
         << ", acheve=" << acheve << "]" << endl;
}
