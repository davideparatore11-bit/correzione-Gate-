#pragma once

namespace ParamIDs
{
    inline constexpr const char* threshold   = "gate_threshold";
    inline constexpr const char* ratio       = "gate_ratio";
    inline constexpr const char* attackMs    = "gate_attack";
    inline constexpr const char* releaseMs   = "gate_release";
    inline constexpr const char* holdMs      = "gate_hold";
    inline constexpr const char* rangeDb     = "gate_range";
    inline constexpr const char* hysteresis  = "gate_hysteresis";
    inline constexpr const char* makeupDb    = "gate_makeup";

    inline constexpr const char* detector    = "gate_detector";   // 0 peak, 1 rms
    inline constexpr const char* stereoLink  = "gate_stereoLink";
    inline constexpr const char* externalSC  = "gate_externalSC";
    inline constexpr const char* lookaheadMs = "gate_lookahead";

    inline constexpr const char* bypass      = "gate_bypass";
}
