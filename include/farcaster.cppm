export module farcaster;

import <string_view>;

export struct AppInfo {
    std::string_view name;
    std::string_view version;
};

export class FarcasterSDK {
public:
    constexpr FarcasterSDK() noexcept = default;
    static constexpr std::string_view getVersion() noexcept { return "0.0.1"; }
};
