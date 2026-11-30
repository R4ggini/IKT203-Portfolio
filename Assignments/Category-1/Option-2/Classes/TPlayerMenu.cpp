//
// Created by Lande on 19.11.2026.
//

#include "TPlayerMenu.h"

#include <iostream>
#include "DataStructure.h"
#include "TPlayer.h"

TPlayerMenu::TPlayerMenu() {
    player = new TPlayer();
}

TPlayerMenu::~TPlayerMenu() {
    delete player;
}

void TPlayerMenu::MainMenu() {
    if (player->GetCurrentSong()) {
        std::cout << "Now playing " << player->GetCurrentSong()->GetTitle() << " by " << player->GetCurrentSong()->GetArtist() << std::endl;
    }

    std::cout << "===== Menu =====" << std::endl
        << "1. Play next song" << std::endl
        << "2. Play previous song" << std::endl
        << "3. Add song to priority queue" << std::endl
        << "4. Add song to queue" << std::endl
        << "5. View history" << std::endl;

    int choice;
    std::cin >> choice;

    TSong* newSong = nullptr; // Ptr to song that will be added to queue

    switch (choice) {
        case 1: // Play next song
            if (!player->PlayNext()) std::cout << "No songs in queue" << std::endl;

            break;
        case 2: // Play previous song
            if (!player->PlayPrevious()) std::cout << "No songs in history" << std::endl;
            break;
        case 3: // Add song to priority queue
            newSong = AddToQueueMenu();

            if (!player->AddToPriorityQueue(newSong) && newSong != nullptr) std::cout << "Couldn't add song to queue" << std::endl;
            break;
        case 4: // Add to standard queue
            newSong = AddToQueueMenu();

            if (!player->AddToQueue(newSong) && newSong != nullptr) std::cout << "Couldn't add song to queue" << std::endl;
            break;
        case 5: // View history
            ViewHistory();
            break;
        default: // Invalid input safeguard
            std::cout << "Invalid input" << std::endl;
            break;
    }
}

void TPlayerMenu::PrintSong(TSong* song) {
    std::cout << song->GetTitle() << " by " << song->GetArtist() << " (" << song->GetReleaseYear() << ")" << std::endl;
}

TSong* TPlayerMenu::AddToQueueMenu() {
    std::cout << "What do you want to search by?:" << std::endl
        << "1. Title" << std::endl
        << "2. Artist" << std::endl;

    int choice;
    std::cin >> choice;
    std::getchar();

    std::cout << "What do you want to search?:" << std::endl;
    std::string searchParameter;
    std::getline(std::cin, searchParameter);

    // To keep track of returned data
    auto* resultList = new TLinkedList<TSong>(false);

    switch (choice) {
        case 1:
            resultList = player->SearchFor(FCompareSongs(TPlayer::SearchForTitle), &searchParameter);
            break;
        case 2:
            resultList = player->SearchFor(FCompareSongs(TPlayer::SearchForArtist), &searchParameter);
            break;
        default:
            std::cout << "Invalid input" << std::endl;
            break;
    }

    // Removes OoB runtime errors from later code with an early return
    if (resultList == nullptr) {
        std::cout << "No songs found" << std::endl;

        delete resultList;
        return nullptr;
    }

    // Prints out data
    for (TNode<TSong>* currentNode = resultList->GetHead()->GetNext(); currentNode != resultList->GetTail(); currentNode = currentNode->GetNext()) {
        PrintSong(currentNode->GetData());
    }

    std::cout << "Select song to add (0 to exit):" << std::endl;
    std::cin >> choice;

    // Returns data ptr
    for (TNode<TSong>* currentNode = resultList->GetHead(); currentNode != resultList->GetTail(); currentNode = currentNode->GetNext()) {
        // Loops until currentNode is the one chosen by the user (will also work for exit as currentNode->GetData() will be a nullptr)
        if (choice-- == 0) {
            auto* data = currentNode->GetData();
            delete resultList;

            return data;
        }
    }

    std::cout << "No song at that position" << std::endl;
    delete resultList;
    return nullptr;
}

void TPlayerMenu::ViewHistory() {
    auto* historyStack = player->GetHistory();
    auto tempStack = new TStack<TSong>();

    // Moves items onto temporary stack
    while (historyStack->IsEmpty() != true) {
        tempStack->Push(historyStack->Pop());
        PrintSong(tempStack->Peek());
    }

    // Moves stack back onto historyStack
    while (tempStack->IsEmpty() != true) {
        historyStack->Push(tempStack->Pop());
    }
    delete tempStack;

    std::cout << std::endl;
}
