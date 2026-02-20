//
// Created by Jayanth Sadhasivan on 2/17/26.
//

//
// Created by Jayanth Sadhasivan on 2/17/26.
//
#include "zoekt_index.h"
#include <iostream>

namespace zoekt::index {
    Builder Builder::build(Options opts) {
        opts.setDefaults();

        Builder b;
        b.opts = std::move(opts);

        b.throttle = Throttle{b.opts.parallelism};
        b.finishedShards.clear();

        // Create parser bins
        auto parserBins = ctags::newParserBinMap(
            b.opts.ctagsPath,
            b.opts.scipCtagsPath,
            b.opts.languageMap,
            b.opts.ctagsMustSucceed
        );

        if (!parserBins) {
            return std::unexpected(parserBins.error());
        }

        b.parserBins = std::move(*parserBins);

        // Delta handling
        if (b.opts.isDelta) {
            auto shards = b.opts.findAllShards();
            b.nextShardNum = static_cast<int>(shards.size());
        }

        // Initialize shard builder
        auto shardInit = b.newShardBuilder();
        if (!shardInit) {
            return std::unexpected(shardInit.error());
        }

        // Set time + ID
        auto now = Clock::now();
        b.indexTime = now;
        b.id = xid::newWithTime(now).toString();

        return b;
    }
}

