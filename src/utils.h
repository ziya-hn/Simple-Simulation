#pragma once
#include "core.h"


Module z
{
    template <typename T = f>
    constexpr inline T clamp(const T& expr, const T& low, const T& high)
    {
        return (expr < low) ? low :
            (expr > high) ? high :
            expr;
    }


    template <typename T>
    inline void limit(T& expr, const T& low, const T& high)
    {
        // fast path: already valid, return immediately
        if (expr >= low && expr <= high) return;

        // clamp only when needed
        expr = (expr < low) ? low : high;
    }

    __attribute__((noinline)) inline f32 fastrand(f32 min, f32 max) {
        static uint32_t state = 0;
    
        if (state == 0) {
            auto ns = std::chrono::high_resolution_clock::now()
            .time_since_epoch().count();

            state = static_cast<uint>(ns);
        }
    
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
    
        f32 normalized = (state & 0xFFFFFFFFu) * (1.0f / 4294967296.0f);
    
        return min + normalized * (max - min);
    }


    constexpr inline bool printable(uchar key) {
        return (key >= 32 && key <= 126);
    }

};






class Strvec
{
public:
    std::vector<string> data;
    mutable uint64 last_max_width = 100;

    char& operator()(uint x, uint y) {
        // Expand vertically if needed
        if (y >= data.size())
            data.resize(y + 1);

        // Expand horizontally if needed
        if (x >= data[y].size()) {
            data[y].resize(x + 1, '\0');

            // Update max_width if this row is now longer
            if (data[y].size() > last_max_width) {
                last_max_width = data[y].size();
            }
        }

        return data[y][x];
    }

    const char& operator()(uint x, uint y) const {
        static const char dummy = '\0';
        if (y >= data.size() || x >= data[y].size())
            return dummy;
        return data[y][x];
    }

    // safe access method
    char get(uint x, uint y) const {
        if (y >= data.size() || x >= data[y].size())
            return '\0';
        return data[y][x];
    }

    string& at(uint i) {
        return data.at(i);
    }

    const string& at(uint i) const {
        return data.at(i);
    }

    uint64 getWidth() const {
        return last_max_width;
    }

    uint64 getHeight() const {
        return std::max((uint64)data.size(), (uint64)50);
    }


    bool str_has_only_null(uint index) {
        uint8 checker = false;
        foreach (const char& c  : this->data.at(index)) {
            if (c == '\0') ++checker;
        }
        return bool(checker);
    }
};

