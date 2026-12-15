//
// Created by Lande on 19.11.2026.
//

#include "TPlayerMenu.h"

#include <iostream>
#include <limits>
#include "DataStructure.h"
#include "TPlayer.h"

TPlayerMenu::TPlayerMenu() {
    player = new TPlayer();
}

TPlayerMenu::~TPlayerMenu() {
    delete player;
}

bool TPlayerMenu::MainMenu() {
    if (player->GetCurrentSong()) {
        std::cout << "Now playing " << player->GetCurrentSong()->GetTitle() << " by " << player->GetCurrentSong()->GetArtist() << std::endl;
    }

    std::cout << "===== Menu =====" << std::endl
        << "1. Browse library" << std::endl
        << "2. Play next song" << std::endl
        << "3. Play previous song" << std::endl
        << "4. Add song to priority queue" << std::endl
        << "5. Add song to queue" << std::endl
        << "6. View history" << std::endl
        << "0. Exit" << std::endl;

    int choice = ReadInt();
    if (std::cin.eof()) return false;

    TSong* newSong = nullptr; // Ptr to song that will be added to queue

    switch (choice) {
        case 1: // Browse library
            TraverseMenu();
            break;
        case 2: // Play next song
            if (!player->PlayNext()) std::cout << "No songs in queue" << std::endl;

            break;
        case 3: // Play previous song
            if (!player->PlayPrevious()) std::cout << "No songs in history" << std::endl;
            break;
        case 4: // Add song to priority queue
            newSong = AddToQueueMenu();

            if (newSong != nullptr && !player->AddToPriorityQueue(newSong)) std::cout << "Couldn't add song to queue" << std::endl;
            break;
        case 5: // Add to standard queue
            newSong = AddToQueueMenu();

            if (newSong != nullptr && !player->AddToQueue(newSong)) std::cout << "Couldn't add song to queue" << std::endl;
            break;
        case 6: // View history
            ViewHistory();
            break;
        case 0:
            return false;
        default: // Invalid input safeguard
            std::cout << "Invalid input" << std::endl;
            break;
    }
    return true;
}

void TPlayerMenu::PrintSong(TSong* song) {
    std::cout << song->GetTitle() << " by " << song->GetArtist() << " (" << song->GetReleaseYear() << ")" << std::endl;
}

TSong* TPlayerMenu::AddToQueueMenu() {
    std::cout << "What do you want to search by?:" << std::endl
        << "1. Title" << std::endl
        << "2. Artist" << std::endl;

    int choice = ReadInt();
    if (std::cin.eof()) return nullptr;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "What do you want to search?:" << std::endl;
    std::string searchParameter;
    std::getline(std::cin, searchParameter);

    // Filled by SearchFor, which returns nullptr when nothing matches
    TLinkedList<TSong>* resultList = nullptr;

    switch (choice) {
        case 1:
            resultList = player->SearchFor(FCompareSongs(TPlayer::SearchForTitle), &searchParameter);
            break;
        case 2:
            resultList = player->SearchFor(FCompareSongs(TPlayer::SearchForArtist), &searchParameter);
            break;
        default:
            std::cout << "Invalid input" << std::endl;
            return nullptr; // Nothing to choose from
    }

    // Removes OoB runtime errors from later code with an early return
    if (resultList == nullptr) {
        std::cout << "No songs found" << std::endl;
        return nullptr;
    }

    // Prints out data
    for (TNode<TSong>* currentNode = resultList->GetHead()->GetNext(); currentNode != resultList->GetTail(); currentNode = currentNode->GetNext()) {
        PrintSong(currentNode->GetData());
    }

    std::cout << "Select song to add (0 to exit):" << std::endl;
    choice = ReadInt();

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

void TPlayerMenu::TraverseMenu() {
    TSong* song = player->GetTraversedSong();
    if (song == nullptr) {
        std::cout << "The library is empty" << std::endl;
        return;
    }

    std::cout << "Current song is ";
    PrintSong(song);

    while (true) {
        std::cout << "Do you wish to traverse the library" << std::endl
            << "1. Backwards" << std::endl
            << "2. Forwards" << std::endl
            << "0. Exit" << std::endl;

        int input = ReadInt();
        if (input == 0 || std::cin.eof()) return;

        if (input == 1) song = player->TraverseBackward();
        else if (input == 2) song = player->TraverseForward();
        else {
            std::cout << "Invalid input" << std::endl;
            continue;
        }

        // Traverse methods return nullptr when there is nothing further in that direction
        if (song == nullptr) {
            std::cout << (input == 1 ? "Start of library" : "End of library") << std::endl;
        } else {
            std::cout << "Current song is ";
            PrintSong(song);
        }
    }
}

// Reads a number, asking again until a valid one is entered. Returns -1 at end of input.
int TPlayerMenu::ReadInt() {
    int value;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) return -1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}
