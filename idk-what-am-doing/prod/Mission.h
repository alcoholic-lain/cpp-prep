#pragma once
#include <string>

class Mission
{
public:
    // Constructeur
    Mission(int id = 0, int x = 0, int y = 0);

    // Getters
    int getId() const;
    int getX() const;
    int getY() const;
    int getAcheve() const;

    // Setters
    void setId(int id);
    void setX(int x);
    void setY(int y);
    void setAcheve(int acheve);

    // Affichage
    void afficher() const;

protected:
    int x;
    int y;
    int acheve; // 0: non achevée, 1: achevée

private:
    int id; // identifiant unique
};
