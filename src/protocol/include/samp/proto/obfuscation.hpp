// The SA-MP datagram obfuscation transform.
//
// The shipped 0.3.DL client computes the masked checksum at FUN_1001f0f0,
// applies the substitution transform at FUN_1001f120, and composes them at
// FUN_1001f170. This file keeps the transform in C++ for the socket client.
//
// Direction
//   The transform is applied to the *client to server* direction only.  The
//   server never obfuscates what it sends.  The query/RCON dialect is not
//   obfuscated in either direction (verified live against the official
//   server: the "SAMP" magic is readable on the wire).
//
// Algorithm (client -> server)
//   1. checksum  = XOR over every plaintext byte of (byte & 0xAA)
//   2. mask      = (port & 0xFF) ^ 0xCC
//   3. out[0]    = checksum
//   4. out[i+1]  = SBOX[plain[i]] ^ (mask when i is odd, else 0)
//
// The server-side inverse is the same algorithm with the inverse table.

#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

#include "samp/proto/sbox.hpp"

namespace samp::proto {

inline constexpr std::uint8_t kMaskXor = 0xCC;
inline constexpr std::uint8_t kChecksumMask = 0xAA;

// XOR of every plaintext byte masked with 0xAA.
// 0x0001f0f0

[[nodiscard]] inline std::uint8_t obfuscation_checksum(std::span<const std::uint8_t> plain) noexcept {
    std::uint8_t c = 0;
    for (const std::uint8_t b : plain) {
        c = static_cast<std::uint8_t>(c ^ (b & kChecksumMask));
    }
    return c;
}

// In-place substitution: each byte goes through the forward table, then is
// XORed with even_key at even indices and odd_key at odd indices.
// 0x0001f120
inline void obfuscation_transform(std::uint8_t even_key, std::uint8_t odd_key,
                                  std::span<std::uint8_t> data) noexcept {
    for (std::size_t i = 0; i < data.size(); ++i) {
        const auto value = sbox::kForward[data[i]];
        data[i] = static_cast<std::uint8_t>(value ^ ((i & 1u) != 0u ? odd_key : even_key));
    }
}

// The client datagram transform: the checksum, then the transformed plaintext.
// 0x0001f170
[[nodiscard]] inline std::vector<std::uint8_t> obfuscate(std::span<const std::uint8_t> plain,
                                                         std::uint16_t port) {
    const std::uint8_t mask = static_cast<std::uint8_t>((port & 0xFFu) ^ kMaskXor);
    std::vector<std::uint8_t> out;
    out.reserve(plain.size() + 1);
    out.push_back(obfuscation_checksum(plain));
    out.insert(out.end(), plain.begin(), plain.end());
    obfuscation_transform(0, mask, std::span<std::uint8_t>(out).subspan(1));
    return out;
}

// Server-side de-obfuscation uses the port-derived byte mask.

[[nodiscard]] inline std::optional<std::vector<std::uint8_t>> deobfuscate(
    std::span<const std::uint8_t> datagram, std::uint16_t port) {
    if (datagram.empty()) {
        return std::nullopt;
    }
    const auto mask = static_cast<std::uint8_t>((port & 0xFFu) ^ kMaskXor);
    const auto body = datagram.subspan(1);
    std::vector<std::uint8_t> out;
    out.reserve(body.size());
    for (std::size_t i = 0; i < body.size(); ++i) {
        std::uint8_t v = body[i];
        if ((i & 1u) != 0u) {
            v = static_cast<std::uint8_t>(v ^ mask);
        }
        out.push_back(sbox::kInverse[v]);
    }
    if (obfuscation_checksum(out) != datagram[0]) {
        return std::nullopt;
    }
    return out;
}

}  // namespace samp::proto
