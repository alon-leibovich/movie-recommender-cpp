#include "User.h"
#include "RecommendationSystem.h"

User::User(const std::string &user_name, const rank_map &ranks, std::shared_ptr<RecommendationSystem> rs)
    : _username(user_name), _ranks(ranks), _rs(rs) {
}

std::string User::get_name() const {
    return _username;
}

const rank_map& User::get_rank() const {
    return _ranks;
}

void User::add_movie_to_user(const std::string &name, int year,
                              const std::vector<double> &features,
                              double rate) {

    if (rate < 1.0 || rate > 10.0) {
        throw std::invalid_argument("Rating must be between 1 and 10");
    }


    sp_movie movie = _rs->add_movie_to_rs(name, year, features);


    _ranks[movie] = rate;
}

sp_movie User::get_rs_recommendation_by_content() const {

    return _rs->recommend_by_content(*this);
}

sp_movie User::get_rs_recommendation_by_cf(int k) const {

    return _rs->recommend_by_cf(*this, k);
}

double User::get_rs_prediction_score_for_movie(const std::string& name, int year, int k) const {

    sp_movie movie = _rs->get_movie(name, year);


    if (movie == nullptr) {
        return 0.0;
    }


    return _rs->predict_movie_score(*this, movie, k);
}

std::ostream& operator<<(std::ostream &os, const User &user) {

    os << "name: " << user.get_name() << std::endl;

    os << *(user._rs);


    os << std::endl;

    return os;
}