//
// Created by Jayanth Sadhasivan on 2/17/26.
//

#ifndef ZOEKT_CPP_ZOEKT_INDEX_H
#define ZOEKT_CPP_ZOEKT_INDEX_H

#include <api.h>

namespace zoekt::build {

    namespace api = zoekt::api;
    struct Options {

        // Maximum file size
        int size_max{};
        // Maximum number of shards we index at once
        int parallel{};
        // Maximum shard size
        int shard_max{};
        // Maximum number of distinct trigrams per document
        // Care about: trigrams, vector embeddings, maybe other things
        // I want some kind of parameter which specifies which we care
        // about at compile time. Also change the name
        int trigram_max{};
        // Maximum number of neighbors between any two embeddings.
        // This is useful when we want to run a GNN on nodes whose context
        // is embeddings of functions. We will also have utilities to show
        // the attention scores of different pieces of code in the codebase.
        int neighbor_max{};
        // Holds a unique identifier for the corresponding repository
        api::Repository repository_description;
        // Disables ctag metadata generation
        bool disable_ctags;
        // File to ctags binary to run if it exists
        string ctags_file;
        // Tells whether run only contains changed documents since previous
        // run.
        bool is_delta;

        void setDefaults();
    };

    class Builder {
        Options opts;


        public:
            Builder() = default;
            Builder build(Options opts) {};

    };
}

#endif //ZOEKT_CPP_ZOEKT_INDEX_H