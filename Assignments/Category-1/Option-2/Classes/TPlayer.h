//
// Created by Lande on 18.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYER_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYER_H
#include "DataStructure.h"
#include "TSong.h"

typedef bool (*FCompareSongs)(const TSong* a, void* searchParameter);

class TPlayer {
public:
    TPlayer();
    ~TPlayer();

    // Owns the library, copying would delete every song twice
    TPlayer(const TPlayer&) = delete;
    TPlayer& operator=(const TPlayer&) = delete;

    TSong* TraverseForward();
    TSong* TraverseBackward();
    TSong* GetTraversedSong();

    bool PlayNext();
    bool PlayPrevious();

    bool AddToQueue(TSong *song);
    bool AddToPriorityQueue(TSong* song);

    TSong* GetCurrentSong();
    TStack<TSong>* GetHistory();

    bool OnSongRead(int, int, const std::string &artist,
                    const std::string &title, const std::string &year,
                    const std::string &genre, const std::string &source);

    // NOTE: Does not delete returned list
    // NOTE: Might create process method to enable returning a linked list or an element
    TLinkedList<TSong>* SearchFor(FCompareSongs, void* searchParameter);

    static bool SearchForTitle(TSong *song, void *searchParameter);
    static bool SearchForArtist(TSong *song, void *searchParameter);
private:
    TLinkedList<TSong>* masterLibrary = nullptr;
    TSong* currentSong = nullptr;
    TQueue<TSong>* mainQueue = nullptr;
    TQueue<TSong>* wishQueue = nullptr;
    TStack<TSong>* historyStack = nullptr;
    TNode<TSong>* traversedSong = nullptr;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TPLAYER_H
