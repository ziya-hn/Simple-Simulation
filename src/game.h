#pragma once
#include "utils.h"


#define SETTINGS

inline namespace Settings
{
    constexpr inline f32 init_win_w   =  1500u;
    constexpr inline f32 init_win_h   =  840u;

    inline constinit f32 win_w = init_win_w;
    inline constinit f32 win_h = init_win_h;

    constexpr inline Color  win_clr =  {0u, 0u, 0u, 255u};

    constexpr inline f32  targetFPS    =  60u;

    constexpr inline std::array<ConfigFlags, 15> FLAGS  
    {
        FLAG_WINDOW_RESIZABLE,

    };
};

inline int fps;
inline f32 dt;

extern Font font;



enum K_Keys
{
    //  Movement-Keys
    k_right =  KEY_RIGHT,
    k_left  =  KEY_LEFT,
    k_up    =  KEY_UP,
    k_down  =  KEY_DOWN,

    //  Control-Keys
    k_control = KEY_LEFT_CONTROL, k_ctrl   = KEY_LEFT_CONTROL,
    k_alt     = KEY_LEFT_ALT,
    k_shift   = KEY_LEFT_SHIFT,
    k_win  = KEY_LEFT_SUPER,  k_windows  = KEY_LEFT_SUPER,  k_super  = KEY_LEFT_SUPER,
    k_enter     =  KEY_ENTER,
    k_esc       =  KEY_ESCAPE,
    k_space     =  KEY_SPACE,  // yeah, its not control-key
    k_tab       =  KEY_TAB,
    k_backspace =  KEY_BACKSPACE,
    Kdelete  =  KEY_DELETE,


    //  Symbols
    k_plus  = KEY_KP_ADD,
    k_minus = KEY_KP_SUBTRACT,


    //  Numpad-Keys
    k_numpad_0 =  KEY_KP_0,
    k_numpad_1 =  KEY_KP_1,
    k_numpad_2 =  KEY_KP_2,
    k_numpad_3 =  KEY_KP_3,
    k_numpad_4 =  KEY_KP_4,
    k_numpad_5 =  KEY_KP_5,
    k_numpad_6 =  KEY_KP_6,
    k_numpad_7 =  KEY_KP_7,
    k_numpad_8 =  KEY_KP_8,
    k_numpad_9 =  KEY_KP_9,


    //  Letters
    k_a = KEY_A,
    k_b = KEY_B,
    k_c = KEY_C,
    k_d = KEY_D,
    k_e = KEY_E,
    k_f = KEY_F,
    k_g = KEY_G,
    k_h = KEY_H,
    k_i = KEY_I,
    k_j = KEY_J,
    k_k = KEY_K,
    k_l = KEY_L,
    k_m = KEY_M,
    k_n = KEY_N,
    k_o = KEY_O,
    k_p = KEY_P,
    k_q = KEY_Q,
    k_r = KEY_R,
    k_s = KEY_S,
    k_t = KEY_T,
    k_u = KEY_U,
    k_v = KEY_V,
    k_w = KEY_W,
    k_x = KEY_X,
    k_y = KEY_Y,
    k_z = KEY_Z,

};


struct GFX
{
    void write(const char *text, Vector2 pos, Color color = {WHITE},
        uint fsize = 24, f spacing = 0.5f) const {

        DrawTextEx(font, text, pos, fsize, spacing, color);
    }

    void write(const char text, Vector2 pos, Color color = {WHITE},
        uint fsize = 40, f spacing = 0.5f) const {

        DrawTextEx(font, std::to_string(text).c_str(), pos, fsize, spacing, color);
    }



    void drawRect(Rectangle rec, Color color, f radius=0.f) const {
        DrawRectangleRounded(rec, radius, 10000, color);
    }

    void drawCircle(Vector2 pos, uint radius, Color color) const {
        DrawCircle(pos.x, pos.y, radius, color);
    }
};

constexpr GFX gfx;



Module z {
    inline bool hadKeyPressing(KeyboardKey _key) {
        return  { IsKeyPressed(_key) || IsKeyPressedRepeat(_key) };
    }

    // @overload
    inline bool hadKeyPressing(K_Keys _key, f delta = 0.1) {
        static std::map<K_Keys, f> timers;
    
        timers[_key] -= dt;

        if (timers[_key] <= 0.0) {
            timers[_key] = delta;
            return IsKeyPressed(_key);
        }
    
        return false;
    }    


    //  Forward Decleration of @fn `haskeypressing`
    bool hasKeyPressing
        (const K_Keys,const f64,const f64,const f64)
    ;


    is_default_param(INIT_DELTA);
    __attribute__ ((noinline)) inline bool hasKeyPressing
    (
        const K_Keys key,
        const f64 delta = 0.1,       // repeat interval
        INIT_DELTA_t init_delta = {},  // delay after first press
        const f64 primar_delay = 0.0 // startup delay
    ) {
        return hasKeyPressing(key, delta, delta, primar_delay);
    }

    __attribute__ ((noinline)) inline bool hasKeyPressing
    (
        const K_Keys key,
        const f64 delta = 0.1,       // repeat interval
        const f64 init_delta = 0.1,  // delay after first press
        const f64 primar_delay = 0.0 // startup delay
    ) {
        struct KeyState {
            f64 timer = 0.0;
            bool waitingPrimar = true;
            bool waitingInit   = true;
        };
    
        static std::map<K_Keys, KeyState> states;
        auto &state = states[key];
    
        // --- First press handling ---
        if (IsKeyPressed(key)) {
            // On very first press, set startup delay (if any)
            state.timer        = primar_delay > 0.0 ? primar_delay : init_delta;
            state.waitingPrimar = primar_delay > 0.0;
            state.waitingInit   = !state.waitingPrimar;
            return primar_delay <= 0.0; // fire instantly if no primary delay
        }
    
        // --- While key is held down ---
        if (IsKeyDown(key)) {
            state.timer -= dt;
    
            // Phase 1: primary delay
            if (state.waitingPrimar && state.timer <= 0.0) {
                state.timer = init_delta;
                state.waitingPrimar = false;
                state.waitingInit   = true;
                return true; // fire first time after primar_delay
            }
    
            // Phase 2: init delay (keyboard-like pause before auto-repeat)
            if (state.waitingInit && state.timer <= 0.0) {
                state.timer = delta;
                state.waitingInit = false;
                return true;
            }
    
            // Phase 3: steady repeating at interval delta
            if (!state.waitingPrimar && !state.waitingInit && state.timer <= 0.0) {
                state.timer = delta;
                return true;
            }
        }
    
        return false;
    }
    
    
}


struct Label
{
    f x, y;
    f width, height;
    f K = 1u;
    f R = 0.05f;

    Color bgcolor;
};


/// I also tried to write Extensions logic to be able to easly add features but it had stupid bugs

