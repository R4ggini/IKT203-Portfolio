//
// Created by Lande on 18.11.2026.
//

#include "TPlayer.h"

#include "StructureReader.h"

// Data is initialized here and not in main to comply with SOC
TPlayer::TPlayer() {
    masterLibrary = new TLinkedList<TSong>(true);
    mainQueue = new TQueue<TSong>();
    wishQueue = new TQueue<TSong>();
    historyStack = new TStack<TSong>();

    // Populate masterLibrary
    ReadSongsFromFile(this, &TPlayer::OnSongRead);

    // Pointer to keep track of where in the library the user has traversed to
    traversedSong = masterLibrary->GetHead()->GetNext();
}

// Ensures memory isn't leaked
TPlayer::~TPlayer() {
    delete mainQueue;
    delete wishQueue;
    delete historyStack;
    delete masterLibrary;
}

TSong* TPlayer::TraverseForward() {
    // Empty library: traversedSong is the tail dummy node
    if (traversedSong == masterLibrary->GetTail()) return nullptr;

    if (traversedSong->GetNext() == masterLibrary->GetTail()) {
        return nullptr;
    }
    traversedSong = traversedSong->GetNext();
    return traversedSong->GetData();
}

TSong* TPlayer::TraverseBackward() {
    // Empty library: traversedSong is the tail dummy node
    if (traversedSong == masterLibrary->GetTail()) return nullptr;

    if (traversedSong->GetPrev() == masterLibrary->GetHead()) {
        return nullptr;
    }

    traversedSong = traversedSong->GetPrev();
    return traversedSong->GetData();
}

TSong *TPlayer::GetTraversedSong() {
    return traversedSong->GetData();
}

// Return is based on if a new song now plays
bool TPlayer::PlayNext() {
    // Retrieve next song to be played, wish queue has priority
    TSong* nextSong = nullptr;
    if (!wishQueue->IsEmpty()) nextSong = wishQueue->Dequeue();
    else if (!mainQueue->IsEmpty()) nextSong = mainQueue->Dequeue();

    // Current song keeps playing if there is nothing to skip to
    if (nextSong == nullptr) return false;

    // Move current song onto history stack
    if (currentSong != nullptr) historyStack->Push(currentSong);

    currentSong = nextSong;
    return true;
}

// Return is based on if a song from the history stack is set as currently playing
bool TPlayer::PlayPrevious() {
    // Retrieve song from history stack
    if (!historyStack->IsEmpty()) {
        currentSong = historyStack->Pop();
        return true;
    }
    return false;
}

bool TPlayer::AddToQueue(TSong *song) {
    if (song == nullptr) return false;
    mainQueue->Enqueue(song);
    return true;
}

bool TPlayer::AddToPriorityQueue(TSong* song) {
    if (song == nullptr) return false;
    wishQueue->Enqueue(song);
    return true;
}

TSong* TPlayer::GetCurrentSong() {
    return currentSong;
}

// Simple search engine that returns a list of each element matching the search
TLinkedList<TSong> *TPlayer::SearchFor(FCompareSongs aOnCompare, void *searchParameter) {
    auto* resultList = new TLinkedList<TSong>(false);

    for (TNode<TSong>* current = masterLibrary->GetHead()->GetNext(); current != masterLibrary->GetTail(); current = current->GetNext()) {
        if (aOnCompare(current->GetData(), searchParameter)) {
            resultList->Append(current->GetData());
        }
    }
    if (resultList->IsEmpty()) {
        delete resultList;
        return nullptr;
    }
    return resultList;
}

// Compares the search parameter with the title of a song
bool TPlayer::SearchForTitle(TSong* song, void *searchParameter) {
    auto searchKey = static_cast<std::string*>(searchParameter);

    if (song->GetTitle().find(*searchKey) != std::string::npos) return true;
    return false;
}

// Compares the search parameter with the title of a song
bool TPlayer::SearchForArtist(TSong* song, void *searchParameter) {
    auto searchKey = static_cast<std::string*>(searchParameter);

    if (song->GetArtist().find(*searchKey) != std::string::npos) return true;
    return false;
}

TStack<TSong>* TPlayer::GetHistory() {
    return historyStack;
}

bool TPlayer::OnSongRead(const int, const int, const std::string& artist,
    const std::string& title, const std::string& year, const std::string& genre, const std::string& source) {
    masterLibrary->Append(new TSong(artist, title, year, genre, source));

    return true;
}