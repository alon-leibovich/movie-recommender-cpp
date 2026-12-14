//
// Created by אלון ליבוביץ on 11/01/2026.
//
#include "UsersLoader.h"
#include <fstream>
#include <sstream>
#include "RecommendationSystem.h"

// std::vector<User> UsersLoader::create_users(const std::string& file_path, std::unique_ptr<RecommendationSystem> rs) {
//     std::shared_ptr<RecommendationSystem> shared_rs = std::shared_ptr<RecommendationSystem>(std::move(rs));
//     std::vector<User> users;
//     std::ifstream file(file_path);
//     if (!file.is_open()) {
//         throw std::runtime_error("Unable to open file");
//     }
//     std::string line;
//     if (!std::getline(file, line)) {
//         throw std::runtime_error("file is empty");
//     }
//     std::istringstream stream(line);
//     std::vector<sp_movie> movies;
//     std::string cur_movie_all;
//     while (stream >> cur_movie_all) { // "brother-2022"
//         std::istringstream ss(cur_movie_all);
//         std::string cur_movie;
//         int year =0;
//         if (!std::getline(ss, cur_movie, '-')) {
//             throw std::runtime_error("Invalid format");
//         }
//         if (!ss >> year) {
//             throw std::runtime_error("Invalid format");
//         }
//         sp_movie movie = shared_rs->get_movie(cur_movie, year);
//         movies.push_back(movie); // 1 movie added to the vector of sp_movie
//     }
//
//     while (std::getline(file, line)) {
//         if (line.empty()) {
//             continue;
//         }
//         rank_map ranks(0, sp_movie_hash, sp_movie_equal);
//         std::istringstream uss(line);
//         int movie_index = 0;
//         std::string user_name;
//         std::string rate_str;
//         uss >> user_name;
//
//         while (uss >> rate_str) {
//             if (static_cast<size_t>(movie_index) >= movies.size()) {
//                 break;
//             }
//             if (rate_str != "NA") {
//                 double rank;
//                 try {
//                     rank = std::stod(rate_str);
//                 }
//                 catch (...) {
//                     throw std::invalid_argument("Invalid format");
//                 }
//                 if (rank < 1.0 || rank > 10.0) {
//                     throw std::invalid_argument("Rank must be between 1 and 10");
//                 }
//                 sp_movie m = movies[movie_index];
//                 if (m) {
//                     ranks[m] = rank;
//                 }
//             }
//
//             movie_index++;
//         }
//         User tmp_user(user_name, ranks, shared_rs);
//         users.push_back(tmp_user);
//     }
//
//     file.close();
//     return users;
// }

std::vector<User> UsersLoader::create_users(const std::string& file_path,
                                            std::unique_ptr<RecommendationSystem> rs)
{
    std::shared_ptr<RecommendationSystem> shared_rs(std::move(rs));
    std::vector<User> users;

    std::ifstream file(file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file");
    }

    std::string line;
    if (!std::getline(file, line))
    {
        throw std::runtime_error("file is empty");
    }

    std::istringstream header_stream(line);
    std::vector<sp_movie> movies;
    std::string token;

    while (header_stream >> token)
    {
        std::size_t pos = token.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos + 1 >= token.size())
        {
            throw std::runtime_error("Invalid format");
        }

        std::string name = token.substr(0, pos);
        std::string year_part = token.substr(pos + 1);

        int year = 0;
        std::istringstream year_stream(year_part);
        if (!(year_stream >> year) || !(year_stream.eof()))
        {
            throw std::runtime_error("Invalid format");
        }

        sp_movie movie = shared_rs->get_movie(name, year);
        if (!movie)
        {
            throw std::runtime_error("Invalid format");
        }

        movies.push_back(movie);
    }

    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        rank_map ranks(0, sp_movie_hash, sp_movie_equal);
        std::istringstream uss(line);

        std::string user_name;
        uss >> user_name;

        int movie_index = 0;
        std::string rate_str;

        while (uss >> rate_str)
        {
            if (static_cast<std::size_t>(movie_index) >= movies.size())
            {
                break;
            }

            if (rate_str != "NA")
            {
                double rank = 0.0;
                try
                {
                    rank = std::stod(rate_str);
                }
                catch (...)
                {
                    throw std::invalid_argument("Invalid format");
                }

                if (rank < 1.0 || rank > 10.0)
                {
                    throw std::invalid_argument("Rank must be between 1 and 10");
                }

                ranks[movies[movie_index]] = rank;
            }

            movie_index++;
        }

        users.emplace_back(user_name, ranks, shared_rs);
    }

    return users;
}
