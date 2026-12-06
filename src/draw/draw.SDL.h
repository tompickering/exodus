#ifndef GUARD_DRAW_SDL_H
#define GUARD_DRAW_SDL_H

#include "draw.h"

#include <SDL2/SDL.h>

// If defined, all blit operations are direct to the window, individually upscaled.
// Otherwise, blit operations are to a non-upscaled surface which is upscaled each frame.
// Pros: Less blitting, more efficient.
// Cons: Individual upscales can cause clipping of individual sprites.
//       Text looks terrible.
// N.B. THIS IS CURRENTLY BROKEN IN FULLSCREEN MODE
//#define CONTINUOUS_UPSCALING

enum Repair : uint8_t {
    REPAIR_None,
    REPAIR_Below = 0x1,
    REPAIR_This  = 0x2,
    REPAIR_Above = 0x4
};

class DrawManagerSDL : public DrawManager {
    public:
        DrawManagerSDL();
        virtual bool init(const DrawManagerOptions&) override;
        virtual bool get_window_dimensions(int&, int&) override;
        virtual void load_resources() override;
        virtual void update(float, MousePos, MousePos, MousePos, bool) override;
        virtual void clear() override;
        virtual void clear(DrawTarget) override;
        virtual void save_background() override;
        virtual void save_background(DrawArea) override;
        virtual void restore_background(DrawArea) override;
        virtual void draw_init_image() override;
        virtual void draw_line(int, int, int, int, RGB) override;
        virtual void draw_line(int, int, int, int, int, RGB) override;
        virtual void draw_rect(DrawArea, float, RGB) override;
        virtual void draw_circle(int, int, int, RGB) override;
        virtual void draw(const char*) override;
        virtual void draw(const char*, DrawArea) override;
        virtual void draw(const char*, DrawTransform) override;
        virtual void draw(SprID, const char*) override;
        virtual void draw(SprID, const char*, DrawArea) override;
        virtual void draw(SprID, const char*, DrawTransform) override;
        virtual void draw(DrawTarget, const char*) override;
        virtual void draw(DrawTarget, const char*, DrawArea) override;
        virtual void draw(DrawTarget, const char*, DrawTransform) override;
        virtual void draw(DrawTarget, SprID, const char*) override;
        virtual void draw(DrawTarget, SprID, const char*, DrawTransform) override;
        virtual void pixelswap_start() override;
        virtual void pixelswap_start(const DrawArea*) override;
        virtual bool pixelswap_active() override;
        virtual void pixelswap_update() override;
        virtual void fill(DrawArea, RGB) override;
        virtual void fill(SprID, DrawArea, RGB) override;
        virtual void fill(DrawTarget, SprID, DrawArea, RGB) override;
        virtual void fill(DrawTarget, DrawArea, RGB) override;
        virtual void fill(FillEffect, DrawArea, RGB) override;
        virtual void fill(FillEffect, DrawTarget, DrawArea, RGB) override;
        virtual void fill_pattern(DrawArea) override;
        virtual void fill_pattern(SprID, DrawArea) override;
        virtual void fill_pattern(DrawTarget, DrawArea) override;
        virtual void draw_text(const char*, Justify, int, int, RGB) override;
        virtual void draw_text(const char*, Justify, int, int, RGB, RGB) override;
        virtual void draw_text(Font, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(Font, SprID, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(Font, const char*, Justify, int, int, RGB, RGB) override;
        virtual void draw_text(SprID, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(SprID, Font, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(SprID, Font, const char*, Justify, int, int, RGB, int, int) override; // JK: Text Wrap update
        virtual void draw_text(SprID, Font, const char*, Justify, int, int, RGB, int, int, int) override; // JK: Text Wrap update
        virtual void draw_text(DrawTarget, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(DrawTarget, const char*, Justify, int, int, RGB, RGB) override;
        virtual void draw_text(DrawTarget, Font, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(DrawTarget, Font, const char*, Justify, int, int, RGB, RGB) override;
        virtual void draw_text(DrawTarget, SprID, const char*, Justify, int, int, RGB) override;
        virtual void draw_text(DrawTarget, SprID, Font, const char*, Justify, int, int, RGB) override;
        virtual void fade_start(float, int) override;
        virtual void fade_black(float, int) override;
        virtual void fade_white(float, int) override;
        virtual bool fade_active() override;
        virtual void get_upscale(float&, float&) override;
        virtual void cancel_transitions() override;
        virtual int calc_text_overfill(int, Font, const char*) override;

    protected:
        virtual void* get_sprite_data(const char*) override;
    private:
        bool fullscreen;
        int win_w;
        int win_h;
        SDL_Window *win;
        SDL_Surface *win_surf; // Upscaled
        SDL_Surface *surf;     // Not upscaled
        SDL_Surface *background;
        SDL_Surface *src_surf_0; // Used for pixelswap target, fade target
        SDL_Surface *src_surf_1; // Used for fade source
        SDL_Surface *pattern;
        SDL_Surface *cursor_underlay;
        SDL_Rect cursor_area;
        unsigned int pixelswap_stage;
        SDL_Surface *load_normalised_image(const char*);
        SDL_Surface *get_target(DrawTarget);
        void draw(DrawTarget, const char*, DrawArea*, SprID*);
        void draw(DrawTarget, const char*, DrawTransform, SprID*);
        void draw_text(DrawTarget, SprID, Font, const char*, Justify, int, int, RGB*, RGB*, int, int, int);
        void repair_dirty_area(SprID);
        void repair_dirty_area(SprID, int, int);
        DrawnSprite* update_dirty_area(SprID, DrawArea);

        // Special VFX
        virtual void draw_flag_vfx() override;
        virtual void draw_button_vfx() override;

        SDL_Rect fullscreen_area;
        void blit_surf_to_window();

        bool hardware_rendering;
        SDL_Renderer *renderer;
        SDL_Texture *texture;
};

#endif
