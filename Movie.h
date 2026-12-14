
#ifndef EX5_MOVIE_H
#define EX5_MOVIE_H

#include <iostream>
#include <vector>
#include <memory>

#define HASH_START 17

class Movie;

typedef std::shared_ptr<Movie> sp_movie; // define your smart pointer

/**
 * those declartions and typedefs are given to you and should be used in the ex
 */
typedef std::size_t (*hash_func)(const sp_movie& movie);
typedef bool (*equal_func)(const sp_movie& m1,const sp_movie& m2);

std::size_t sp_movie_hash(const sp_movie& movie);

bool sp_movie_equal(const sp_movie& m1, const sp_movie& m2);

/**
 * @class Movie
 * @brief Represents a movie in the recommendation system.
 *
 * A movie is uniquely identified by its name and release year.
 * Movies can be compared and printed in a predefined format.
 */
class Movie
{
public:
    /**
     * @brief Constructs a Movie object.
     * @param movie_name Name of the movie.
     * @param year Release year of the movie.
     */
    Movie(const std::string &movie_name, int year);

    /**
     * @brief Returns the movie name.
     */
    const std::string& get_name() const;

    /**
     * @brief Returns the movie release year.
     */
    int get_year() const;

    /**
     * @brief Comparison operator.
     *
     * Movies are ordered by release year.
     * If years are equal, comparison is lexicographical by name.
     */
    bool operator<(const Movie& other) const;

    /**
     * @brief Output stream operator.
     *
     * Prints the movie in the format:
     * <movie_name> (<year>)
     */
    friend std::ostream& operator<<(std::ostream &ostream,
                                     const Movie &movie);

private:
    std::string _name; ///< Movie name
    int _year;         ///< Release year
};

#endif // EX5_MOVIE_H