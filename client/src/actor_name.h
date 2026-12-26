#pragma once

#include "actor_keep_list.h"

#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>

namespace packet_observer
{

struct GameMessage;

}

namespace bahamut_client
{

class PlayerStateService;

class ActorNameService final
{
public:
    // The player-state service must outlive this service.
    explicit ActorNameService(PlayerStateService* playerState);

    void                      Observe(const packet_observer::GameMessage& message);
    [[nodiscard]] std::string NameFor(std::uint32_t actorId);
    void                      Clear();

private:
    PlayerStateService*                            playerState_ = nullptr;
    std::mutex                                     mutex_;
    std::unordered_map<std::uint32_t, std::string> names_;
    ActorKeepList                                  keepList_;
};

} // namespace bahamut_client
