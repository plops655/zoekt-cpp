//
// Created by Jayanth Sadhasivan on 2/19/26.
//

#ifndef ZOEKT_CPP_API_H
#define ZOEKT_CPP_API_H
#include <cstdint>
#include <string>

using namespace std;
namespace zoekt::api {
    struct Repository {
        uint32_t repository_id;
        string url;
        string local_path;
        string host;
        string index_options;
        bool tombstone;
    };
}


#endif //ZOEKT_CPP_API_H