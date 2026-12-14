# Movie Recommendation System in C++

A movie recommendation library in modern C++. Each movie is described by a feature vector, and each user has ratings for the movies they watched. The system recommends a new movie to a user with one of two algorithms.

Course project, C/C++ Programming Workshop (67315), Hebrew University of Jerusalem.

## Algorithms

- **Content-based.** Builds a preference vector from the features of the movies the user rated, weighted by how far each rating is from the user's average. It then recommends the unwatched movie with the highest cosine similarity to that vector.
- **Collaborative filtering.** Predicts the user's rating for a movie from the k most similar movies the user already rated (by cosine similarity), as a weighted average of those ratings. It then recommends the movie with the highest predicted rating.

## What the project shows

- **Smart pointers and ownership.** Movies are shared through `std::shared_ptr`. The loader returns the system as a `std::unique_ptr`, and ownership moves to the users as a `shared_ptr` when they are created.
- **STL containers chosen for performance.** A `std::map` with a custom comparator keeps movies sorted, so finding a movie takes O(log n). A `std::unordered_map` with a custom hash stores each user's ratings. A `std::priority_queue` selects the k most similar movies.
- **File parsing** of movie and user files, with exceptions for invalid input (`std::invalid_argument`, `std::runtime_error`).
- **Classes that depend on each other** (`User` and `RecommendationSystem`), handled with forward declarations.

## Files

| File | Contents |
|------|----------|
| `Movie.h / .cpp` | A movie: name, year, comparison, printing |
| `User.h / .cpp` | A user: ratings, adding movies, asking for recommendations |
| `RecommendationSystem.h / .cpp` | Stores the movies and runs both algorithms |
| `RecommendationSystemLoader.h / .cpp` | Builds the system from a movie features file |
| `UsersLoader.h / .cpp` | Builds the users from a ratings file |

Compiled with `g++ -Wall -Wextra -Wvla -Werror -std=c++20`.
