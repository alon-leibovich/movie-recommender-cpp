
#ifndef RECOMMENDATIONSYSTEMLOADER_H
#define RECOMMENDATIONSYSTEMLOADER_H
#include "RecommendationSystem.h"
class RecommendationSystemLoader {
    public:
    RecommendationSystemLoader() = delete;
    static std::unique_ptr<RecommendationSystem> create_rs_from_movies(const std::string &fileName);
};

#endif // RECOMMENDATIONSYSTEMLOADER_H
