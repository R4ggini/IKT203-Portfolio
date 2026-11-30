//
// Created by Lande on 18.11.2026.
//

#include "TPlayer.h"

#include <numbers>

#include "StructureReader.h"

// Data is initialized here and not in main to comply with SOC
TPlayer::TPlayer() {
    masterLibrary = new TLinkedList<TSong>(true);
    mainQueue = new TQueue<TSong>();
    wishQueue = new TQueue<TSong>();
    historyStack = new TStack<TSong>();

    // Populate masterLibrary
    ReadSongsFromFile(this, &TPlayer::OnSongRead);
}

// Ensures memory isn't leaked
TPlayer::~TPlayer() {
    delete mainQueue;
    delete wishQueue;
    delete historyStack;
    delete masterLibrary;
}

// Return is based on if a new song now plays
bool TPlayer::PlayNext() {
    // Move current song onto history stack
    if (currentSong != nullptr) {
        historyStack->Push(currentSong);
    }

    // Retrieve next song to be played
    if (!wishQueue->IsEmpty()) {
        currentSong = wishQueue->Dequeue();
        return true;
    }
    if (!mainQueue->IsEmpty()) {
        currentSong = mainQueue->Dequeue();
        return true;
    }
    return false;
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
    mainQueue->Enqueue(song);
    return true;
}

bool TPlayer::AddToPriorityQueue(TSong* song) {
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