//
// Created on 2/20/2022.
//

#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include <map>
#include "User.h"
#include "Movie.h"

/**
 * @brief Comparator for shared_ptr<Movie>.
 *
 * Orders movies according to Movie::operator<.
 * Enables deterministic ordering inside std::map.
 */
struct sp_movie_compare {
    bool operator() (const sp_movie &movie1,
                     const sp_movie &movie2) const {
        return *movie1 < *movie2;
    }
};

/**
 * @class RecommendationSystem
 * @brief Core recommendation engine.
 *
 * Manages a collection of movies and provides
 * content-based and collaborative filtering recommendations.
 */
class RecommendationSystem
{
public:
    /**
     * @brief Default constructor.
     */
    RecommendationSystem();

    /**
     * @brief Retrieves a movie from the system.
     *
     * @return Shared pointer to the movie if found, nullptr otherwise.
     */
    sp_movie get_movie(const std::string &movie_name, int year) const;

    /**
     * @brief Adds a movie and its feature vector to the system.
     *
     * If the movie already exists, its features are overridden.
     */
    sp_movie add_movie_to_rs(const std::string& name,
                             int year,
                             const std::vector<double>& features);

    /**
     * @brief Recommends a movie using content-based filtering.
     *
     * Assumes the user has rated at least one movie and
     * there exists an unseen movie in the system.
     */
    sp_movie recommend_by_content (const User& user_rankings);

    /**
     * @brief Predicts the user's score for a given movie.
     *
     * Uses collaborative filtering with k nearest neighbors.
     */
    double predict_movie_score(const User& user_rankings,
                               const sp_movie &movie,
                               int k) const;

    /**
     * @brief Recommends a movie using collaborative filtering.
     *
     * Selects the unseen movie with the highest predicted score.
     */
    sp_movie recommend_by_cf(const User& user_rankings, int k) const;

    /**
     * @brief Prints all movies in the system in sorted order.
     */
    friend std::ostream& operator<<(std::ostream &os,
                                     const RecommendationSystem &rs);

private:
    /**
     * @brief Movie database.
     *
     * Maps movies to their feature vectors.
     * Ordered by movie release year and name.
     */
    std::map<sp_movie,
             std::vector<double>,
             sp_movie_compare> recommendations;
};

#endif // RECOMMENDATIONSYSTEM_H
