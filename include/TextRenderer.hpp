#pragma once

#include <SDL.h>
#include <SDL_log.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <SDL_surface.h>
#include <SDL_ttf.h>
#include <string>

#include "Config.hpp"
#include "Pos.hpp"

class TextRenderer {

public:

    TextRenderer(const std::string& path, int size)
        : _font(TTF_OpenFont(path.c_str(), size)) {
        if (!_font) SDL_Log("Erro na fonte: %s", TTF_GetError());
    }

    ~TextRenderer() { if(_font) TTF_CloseFont(_font); }
    TextRenderer(const TextRenderer&) = delete;
    TextRenderer& operator=(const TextRenderer&) = delete;

    void draw(SDL_Renderer* renderer, const std::string& text, Pos pos) {
        if (!_font) return;
        SDL_Surface* surface = TTF_RenderUTF8_Solid(_font, text.c_str(), {255, 255, 255, 255});
        if (!surface) return;
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        const SDL_Rect rect{pos.x, pos.y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }

    void drawCentered(SDL_Renderer* renderer, const std::string& text, int y) {

        if (!_font) return;
        int w = 0, h = 0;
        TTF_SizeUTF8(_font, text.c_str(), &w, &h);
        draw(renderer, text, {(Config::LOGICAL_WIDTH-w)/2, y});
    }

private:

    TTF_Font* _font;

};

