//
// Created by Lande on 18.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TSONG_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TSONG_H
#include <string>

class TSong {
public:
    // Creates a song with parameters artist, title, releaseYear, genre and source
    TSong(std::string artist, std::string title, std::string releaseYear, std::string genre, std::string source);
    // Default destructor
    ~TSong();

    std::string GetArtist() const;
    std::string GetTitle() const;
    std::string GetReleaseYear() const;
    std::string GetGenre() const;
    std::string GetSource() const;

private:
    std::string artist;
    std::string title;
    std::string releaseYear;
    std::string genre;
    std::string source;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TSONG_H
