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

    // Owns the player, copying would delete it twice
    TPlayerMenu(const TPlayerMenu&) = delete;
    TPlayerMenu& operator=(const TPlayerMenu&) = delete;

    bool MainMenu(); // Returns false when there is no more input

    static void PrintSong(TSong *song);

    void ViewHistory();

    void TraverseMenu();

    TSong* AddToQueueMenu(); // Returns the song that will be added

private:
    static int ReadInt();

    TPlayer* player;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYERMENU_H
