//
// Created on 2/21/2022.
//

#ifndef USERFACTORY_H
#define USERFACTORY_H

#include "User.h"

/**
 * @class UsersLoader
 * @brief Factory class for creating users from input files.
 *
 * Responsible for parsing user data and associating users
 * with a shared recommendation system instance.
 */
class UsersLoader {
public:
    /**
     * @brief Disabled constructor.
     *
     * This class is not meant to be instantiated.
     */
    UsersLoader() = delete;

    /**
     * @brief Creates users from a formatted input file.
     *
     * Loads user ratings from file and assigns them to the
     * provided recommendation system.
     *
     * @param users_file_path Path to the users input file.
     * @param rs Unique ownership pointer to the recommendation system.
     *           Ownership is transferred to the created users.
     *
     * @return Vector of initialized User objects.
     */
    static std::vector<User>
    create_users(const std::string &users_file_path,
                 std::unique_ptr<RecommendationSystem> rs);
};

#endif // USERFACTORY_H
