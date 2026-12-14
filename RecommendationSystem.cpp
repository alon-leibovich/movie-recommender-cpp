//
// Created by אלון ליבוביץ on 10/01/2026.
//
#include "RecommendationSystem.h"
#include <cmath>
#include <queue>
#include <limits>

bool check_features(const std::vector<double>& features) {
    for (auto it = features.begin(); it != features.end(); ++it) {
        if (*it > 10.0 || *it < 1.0) {
            return false;
        }
    }
    return true;
}

double compute_similarity(const std::vector<double>& u, const std::vector<double>& v) {
    double dot_product = 0.0;
    double norm_u = 0.0;
    double norm_v = 0.0;

    for (size_t i = 0; i < u.size(); ++i) {
        dot_product += u[i] * v[i];
        norm_u += u[i] * u[i];
        norm_v += v[i] * v[i];
    }

    norm_u = std::sqrt(norm_u);
    norm_v = std::sqrt(norm_v);


    if (norm_u == 0.0 || norm_v == 0.0) {
        return 0.0;
    }

    return dot_product / (norm_u * norm_v);
}

RecommendationSystem::RecommendationSystem() {}

sp_movie RecommendationSystem::get_movie(const std::string &movie_name, int year) const {
    sp_movie tmp_movie = std::make_shared<Movie>(movie_name, year);
    auto it = recommendations.find(tmp_movie);
    if (it != recommendations.end()) {
        return it->first;
    }
    return nullptr;
}

sp_movie RecommendationSystem::add_movie_to_rs(const std::string& name, int year, const std::vector<double>& features) {
    // ✅ תמיד בדוק ותזרוק exception אם לא תקין
    if (!check_features(features)) {
        throw std::invalid_argument("features are invalid");
    }

    sp_movie movie = std::make_shared<Movie>(name, year);
    auto it = recommendations.find(movie);
    if (it != recommendations.end()) {
        it->second = features;
        return it->first;
    }

    recommendations[movie] = features;
    return movie;
}

std::ostream& operator<<(std::ostream &os, const RecommendationSystem &rs) {
    for (const auto &pair : rs.recommendations) {
        os << *(pair.first);
    }
    return os;
}

sp_movie RecommendationSystem::recommend_by_content(const User& user_rankings) {
    const rank_map& user_ranks = user_rankings.get_rank();


    if (user_ranks.empty() || recommendations.empty()) {
        return nullptr;
    }

    double total = 0.0;
    for (const auto &pair : user_ranks) {
        total += pair.second;
    }
    double average = total / user_ranks.size();

    size_t feature_size = recommendations.begin()->second.size();
    std::vector<double> p(feature_size, 0.0);

    for (const auto &pair : user_ranks) {
        sp_movie movie = pair.first;
        double rank = pair.second;


        auto it = recommendations.find(movie);
        if (it == recommendations.end()) {
            continue;
        }

        const std::vector<double>& v = it->second;
        double s_i = rank - average;

        for (size_t i = 0; i < v.size(); ++i) {
            p[i] += v[i] * s_i;
        }
    }


    double max_similarity = -std::numeric_limits<double>::infinity();
    sp_movie recommend_movie = nullptr;

    for (const auto &pair : recommendations) {
        sp_movie curr_movie = pair.first;
        const std::vector<double>& curr_features = pair.second;


        if (user_ranks.find(curr_movie) != user_ranks.end()) {
            continue;
        }

        double cur_similarity = compute_similarity(curr_features, p);
        if (cur_similarity > max_similarity) {
            max_similarity = cur_similarity;
            recommend_movie = curr_movie;
        }
    }

    return recommend_movie;
}

double RecommendationSystem::predict_movie_score(const User& user_rankings, const sp_movie &movie, int k) const {
    const rank_map& user_ranks = user_rankings.get_rank();


    auto movie_it = recommendations.find(movie);
    if (movie_it == recommendations.end()) {
        return 0.0;
    }

    const std::vector<double> &u = movie_it->second;


    std::priority_queue<
        std::pair<double, double>,
        std::vector<std::pair<double, double>>,
        std::greater<std::pair<double, double>>
    > _queue;

    for (const auto &pair : user_ranks) {
        sp_movie curr_movie = pair.first;
        double rank = pair.second;


        auto curr_it = recommendations.find(curr_movie);
        if (curr_it == recommendations.end()) {
            continue;
        }

        const std::vector<double> &v = curr_it->second;
        double cs = compute_similarity(u, v);

        _queue.push({cs, rank});
        if (_queue.size() > static_cast<size_t>(k)) {
            _queue.pop();
        }
    }


    double total_c_i_s_i = 0.0;
    double total_c_i = 0.0;

    while (!_queue.empty()) {
        total_c_i_s_i += _queue.top().first * _queue.top().second;
        total_c_i += _queue.top().first;
        _queue.pop();
    }


    if (total_c_i == 0.0) {
        return 0.0;
    }

    return total_c_i_s_i / total_c_i;
}

sp_movie RecommendationSystem::recommend_by_cf(const User& user_rankings, int k) const {
    const rank_map& user_ranks = user_rankings.get_rank();

    double max_predict_score = -std::numeric_limits<double>::infinity();
    sp_movie recommend_movie = nullptr;

    for (const auto &pair : recommendations) {
        sp_movie curr_movie = pair.first;


        if (user_ranks.find(curr_movie) != user_ranks.end()) {
            continue;
        }

        double predict_score = predict_movie_score(user_rankings, curr_movie, k);

        if (predict_score > max_predict_score) {
            max_predict_score = predict_score;
            recommend_movie = curr_movie;
        }
    }

    return recommend_movie;
}