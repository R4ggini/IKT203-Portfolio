//
// Created by Lande on 19.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYERMENU_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYERMENU_H

#include "TPlayer.h"
#include "TSong.h"

class TPlayerMenu {
public:
    TPlayerMenu();
    ~TPlayerMenu();

    void MainMenu();

    static void PrintSong(TSong *song);

    void ViewHistory();

    TSong* AddToQueueMenu(); // Returns the song that will be added

private:
    TPlayer* player;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYERMENU_H
