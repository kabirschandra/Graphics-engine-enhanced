#pragma once
#include <cstdint>

enum class COLOUR_PRESET : uint32_t {

    BLACK         = 0x00000000,
    WHITE         = 0x00FFFFFF,

    DARK_GREY     = 0x00404040,
    GREY          = 0x00808080,
    LIGHT_GREY    = 0x00C0C0C0,

    DARK_RED      = 0x00800000,
    RED           = 0x00FF0000,
    LIGHT_RED     = 0x00FF8080,

    DARK_GREEN    = 0x00008000,
    GREEN         = 0x0000FF00,
    LIGHT_GREEN   = 0x0080FF80,

    DARK_BLUE     = 0x00000080,
    BLUE          = 0x000000FF,
    LIGHT_BLUE    = 0x008080FF,

    DARK_YELLOW   = 0x00808000,
    YELLOW        = 0x00FFFF00,
    LIGHT_YELLOW  = 0x00FFFF80,

    DARK_CYAN     = 0x00008080,
    CYAN          = 0x0000FFFF,
    LIGHT_CYAN    = 0x0080FFFF,

    DARK_MAGENTA  = 0x00800080,
    MAGENTA       = 0x00FF00FF,
    LIGHT_MAGENTA = 0x00FF80FF,

    DARK_ORANGE   = 0x00804000,
    ORANGE        = 0x00FF8000,
    LIGHT_ORANGE  = 0x00FFC080,

    DARK_PURPLE   = 0x00400080,
    PURPLE        = 0x008000FF,
    LIGHT_PURPLE  = 0x00C080FF,

    DARK_BROWN    = 0x00402000,
    BROWN         = 0x00804000,
    LIGHT_BROWN   = 0x00C08040
};


class Colour {
    private:
    uint32_t colour = 0xFFFFFFFF;

    public:
    Colour(uint8_t r, uint8_t g, uint8_t b) {
        this->set_colour(r, g, b);
    }
    Colour(uint32_t colour) {
        this->colour = colour;
    }
    Colour(COLOUR_PRESET colour) {
        this->colour = static_cast<uint32_t>(colour);
    }

    uint32_t get_red(void) {
        return ((this->colour >> 16) & 0xFF);
    }
    uint32_t get_green(void) {
        return ((this->colour >> 8) & 0xFF);
    }
    uint32_t get_blue(void) {
        return ((this->colour) & 0xFF);
    }

    void adjust_brightness(float s) {
        s = std::max(0.0f, s);
        this->colour = Colour(
            static_cast<uint8_t>(this->get_red() * s),
            static_cast<uint8_t>(this->get_green() * s),
            static_cast<uint8_t>(this->get_blue() * s)
        ).get_colour();
        return;
    }

    void set_colour(uint8_t r, uint8_t g, uint8_t b) {
        this->colour = b + (g << 8) + (r << 16);
    }

    uint32_t get_colour(void) {
        return colour;
    }
};





