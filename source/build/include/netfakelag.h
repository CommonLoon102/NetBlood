// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "enet.h"
#include "osd.h"

namespace netfakelag
{
struct Settings
{
    int32_t lag = 0;
    int32_t jitter = 0;
};

inline Settings &settings()
{
    static Settings values;
    return values;
}

inline void apply(ENetHost *host)
{
    if (host)
        enet_host_set_simulated_lag(host, settings().lag, settings().jitter);
}

inline void registerCommands(ENetHost *(*getHost)())
{
    static auto const currentHost = getHost;
    static osdcvardata_t vars[] = {
        { "net_fakelag", "simulated delay per incoming or outgoing datagram in milliseconds", &settings().lag,
          CVAR_INT | CVAR_NOSAVE, 0, ENET_HOST_SIMULATED_LAG_MAX },
        { "net_fakejitter", "variation around net_fakelag in milliseconds per datagram", &settings().jitter,
          CVAR_INT | CVAR_NOSAVE, 0, ENET_HOST_SIMULATED_LAG_MAX },
    };

    for (auto &var : vars)
        OSD_RegisterCvar(&var, [](osdcmdptr_t command) -> int32_t
        {
            int32_t const result = osdcmd_cvar_set(command);
            if (result == OSDCMD_OK && command->numparms)
                apply(currentHost());
            return result;
        });
}
}  // namespace netfakelag
