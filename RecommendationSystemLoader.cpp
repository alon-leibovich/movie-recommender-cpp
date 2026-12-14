//
// Created by אלון ליבוביץ on 11/01/2026.
//
#include "RecommendationSystem.h"
#include "RecommendationSystemLoader.h"
#include <fstream>
#include <memory>
#include <sstream>
#include <vector>


// std::unique_ptr<RecommendationSystem> RecommendationSystemLoader::create_rs_from_movies(const std::string &fileName) {
//     auto rs = std::make_unique<RecommendationSystem>();
//     std::ifstream file(fileName);
//     if (!file.is_open()) {
//         throw std::runtime_error("Could not open file");
//     }
//     std::string line;
//     while (std::getline(file, line)) {
//         std::string name;
//         int year =0;
//
//         std::istringstream iss(line);
//         if (!(std::getline(iss, name, '-'))) {
//             throw std::runtime_error("Invalid format");
//         }
//         if (!iss >> year) {
//             throw std::runtime_error("Invalid format");
//         }
//         std::vector<double> features;
//         double val;
//         while (iss>> val) {
//             if (val >10.0 || val < 1.0) {
//                 throw std::invalid_argument("Invalid val");
//             }
//             features.push_back(val);
//         }
//         if (features.empty()) {
//             continue;
//         }
//
//         // try {
//         //     rs->add_movie_to_rs(name, year, features);
//         // } catch (const std::invalid_argument& e) {
//         //
//         //     continue;
//         // }
//         rs->add_movie_to_rs(name, year, features);
//
//     }
//     file.close();
//     return rs;
// }
std::unique_ptr<RecommendationSystem>
RecommendationSystemLoader::create_rs_from_movies(const std::string &fileName)
{
    auto rs = std::make_unique<RecommendationSystem>();
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file");
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::istringstream iss(line);
        std::string first_token;
        if (!(iss >> first_token))
        {
            continue;
        }

        std::size_t pos = first_token.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos + 1 >= first_token.size())
        {
            throw std::runtime_error("Invalid format");
        }

        std::string name = first_token.substr(0, pos);
        std::string year_part = first_token.substr(pos + 1);

        int year = 0;
        std::istringstream year_stream(year_part);
        if (!(year_stream >> year) || !(year_stream.eof()))
        {
            throw std::runtime_error("Invalid format");
        }

        std::vector<double> features;
        double val = 0.0;
        while (iss >> val)
        {
            if (val > 10.0 || val < 1.0)
            {
                throw std::invalid_argument("Invalid val");
            }
            features.push_back(val);
        }

        if (features.empty())
        {
            continue;
        }

        rs->add_movie_to_rs(name, year, features);
    }

    return rs;
}
