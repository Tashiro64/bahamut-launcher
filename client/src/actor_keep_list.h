#pragma once

#include "packet_observer.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <unordered_set>

namespace bahamut_client
{

// 0x0006 starts a list of actors, 0x0008 to 0x000B fill it, and 0x0007 removes every
// actor that is not in it. Without a list, 0x0007 removes them all.
class ActorKeepList
{
public:
    void Observe(const packet_observer::GameMessage& message)
    {
        if (message.opcode == 0x0006u)
        {
            kept_.clear();
            return;
        }
        if (message.opcode < 0x0008u || message.opcode > 0x000Bu)
        {
            return;
        }
        // Only 0x0008 starts with a count. The others are padded with zeros.
        const std::size_t first = message.opcode == 0x0008u ? 4u : 0u;
        for (std::size_t offset = first; offset + 4u <= message.payload.size(); offset += 4u)
        {
            std::uint32_t actorId = 0;
            std::memcpy(&actorId, message.payload.data() + offset, sizeof(actorId));
            if (actorId != 0u)
            {
                kept_.insert(actorId);
            }
        }
    }

    [[nodiscard]] bool Contains(std::uint32_t actorId) const
    {
        return kept_.contains(actorId);
    }

    // Applies 0x0007 to a map whose keys are actor IDs.
    template <typename Map>
    void Apply(Map& actors) const
    {
        std::erase_if(actors, [this](const auto& actor)
                      {
                          return !Contains(actor.first);
                      });
    }

    void Clear()
    {
        kept_.clear();
    }

private:
    std::unordered_set<std::uint32_t> kept_;
};

} // namespace bahamut_client
