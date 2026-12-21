// Optional CRT look for the picture: scanlines, a shadow mask and a slightly
// curved screen. Off by default; F9 steps through the settings.
#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

class CrtFilter {
public:
    enum class Mode { Off, Scanlines, Crt };

    // Compiles the shader. Returns false (and the filter stays off) when the
    // graphics driver has no shader support or rejects it.
    bool init();
    bool available() const { return shader_.has_value(); }

    Mode mode() const { return mode_; }
    void setMode(Mode m) { mode_ = available() ? m : Mode::Off; }
    void next();
    static const char* name(Mode m);
    static std::optional<Mode> parse(const std::string& s);

    // Draws the game picture into `rect` of `target`. `texture` holds the
    // frame and `rgba` the same pixels (texture-sized, four bytes a pixel);
    // `inputWidth` and `inputHeight` are how much of it the picture uses,
    // from its top left corner.
    void draw(sf::RenderTarget& target, const sf::Texture& texture, const std::uint8_t* rgba, int inputWidth,
              int inputHeight, sf::FloatRect rect);

private:
    void setUniforms(int inputWidth, int inputHeight);

    std::optional<sf::Shader> shader_;
    Mode mode_ = Mode::Off;
    sf::Texture linear_;          // the frame again, read by the shader as linear light
    sf::RenderTexture stage_;     // the filtered picture before it is scaled up
};
