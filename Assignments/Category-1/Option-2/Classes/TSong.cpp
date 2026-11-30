//
// Created by Lande on 18.11.2026.
//

#include "TSong.h"

#include <utility>

TSong::TSong(std::string artist, std::string title, std::string releaseYear, std::string genre, std::string source)
    : artist(std::move(artist)), title(std::move(title)), releaseYear(std::move(releaseYear)), genre(std::move(genre)), source(std::move(source)) {}

TSong::~TSong() = default;

// Returns name of artist as string
std::string TSong::GetArtist() const {
    return artist;
}

// Returns song title as string
std::string TSong::GetTitle() const {
    return title;
}

// Returns release year of song as int
std::string TSong::GetReleaseYear() const {
    return releaseYear;
}

// Returns genre of song as EMusicGenreType
std::string TSong::GetGenre() const {
    return genre;
}

std::string TSong::GetSource() const {
    return source;
}