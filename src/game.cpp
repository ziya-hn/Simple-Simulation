#pragma GCC diagnostic ignored "-Wunused-variable"

#include "game.h"

#if __cplusplus >= 202302  /// Compiler should be flagged as at least `-std=c++23`


Font font;


Module Sim {

    f32 gravity = 5'000.f;

};


struct Object;
struct Circle;

std::vector<Circle> circles;
std::vector<Object> objects;


#pragma region GET_SIDE_XY

template <class T>
static Vec2 leftof(T obj) {
    return {
        obj.pos.x, obj.pos.y + obj.height/2
    };
}

template <class T>
static Vec2 rightof(T obj) {
    return {
            obj.pos.x + obj.width, obj.pos.y + obj.height/2
    };
}

template <class T>
static Vec2 bottomof(T obj) {
    return {
        obj.pos.x + obj.width/2, obj.pos.y + obj.height
    };
}

template <class T>
static Vec2 topof(T obj) {
    return {
        obj.pos.x + (obj.width/2), obj.pos.y
    };
}

template <class T>
static Vec2 centerof(T obj) {
    return {
        obj.pos.x + obj.width/2, obj.pos.y + obj.height/2
    };
}

#pragma endregion GET_SIDE_XY


enum Body { $dyna, $stat, $solid_stat, $solid_dyna };

struct Object {

    Color color;

    Body body;
    f32 width, height;
    Vec2 pos;
    Rect rec;

    f32 mass;
    Vec2 vel;
    f32 angle;


    Object (Color clr, Body _b, f32 w, f32 h, Vec2 xy, f32 _m=1, Vec2 _v={0, 0}, f32 ang=0)
        : color(clr), body(_b), width(w), height(h),
        pos(xy), mass(_m), vel(_v), angle(ang)
    {
        objects.push_back(*this);
    }

    template <class Affected>
    void outbound()
    {
        auto& o = *this;

        foreach (Affected& c  : circles)
        {
            if (
                    bottomof(c).y >= topof(o).y
                    && topof(c).y <= bottomof(o).y
                    &&  !(rightof(c).x <= leftof(o).x)
                    && !(leftof(c).x >= rightof(o).x)
               )
            {
                c.vel.y = 0;
                c.pos.y = topof(o).y - c.radius;

                if (c.energy > 0.f) {
                    c.vel.y -= c.energy;
                    c.energy -= 200.f;
                }

                Call_Once (log "collision: obj[up] & circle[bottom]");

            }
        }
    }

    void start() {

    }

    template <class Affected>
    void loop()
    {

        if (body==$dyna || body==$solid_dyna)
        {
            vel.y += Sim::gravity * dt;
        }

        if (body==$solid_dyna || body==$solid_stat) {
            outbound<Affected>();
        }

        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

        rec.x = pos.x;
        rec.y = pos.y;
        rec.width = width;
        rec.height = height;

    }

    void draw() {
        gfx.drawRect(rec, color, 0.f);
    }
};



struct Circle {

    Color color;
    f32 radius;
    f32 width, height;  // for compabality, same as radius

    Vec2 pos;
    f32 mass;
    Vec2 vel;
    f32 angle;

    f32 energy;

    Circle (Color clr, f32 r=40, Vec2 xy={win_w/2,win_h/2},
        f32 m=1, Vec2 v={0,0}, f32 ang=0)
        : color(clr), radius(r),  width(radius), height(radius),
        pos(xy), mass(m), vel(v), angle(ang), energy(1000)
    {
        circles.push_back(*this);
    }

    void start(void) {

    }

    void loop(void)
    {
        width = height = radius;

        vel.y += Sim::gravity * dt;

        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

    }

    void draw() {
        gfx.drawCircle(pos, radius, color);
    }

};

void SETUP(void)
{
    font = LoadFontEx("Assets\\Fonts\\CascadiaCode-Bold.ttf", 48, nullptr, 0);

    circles.reserve(32);

    foreach (Circle& crl  : circles) {
        crl.start();
    }

    foreach (Object& obj  : objects) {
        obj.start();
    }

    Console::InitNoneBlocking();
}


#pragma region __UPDATE__

void UPDATE(void)
{
    using Module z;

    if (hasKeyPressing(k_w, 0.05, 0.1)) {
        log win_w << " : " << win_h << '\n';
    }


    [[maybe_unused]]
    const lambda relacent = [](f32 _r){
        return Vec2 {
            win_w/2 - _r/2,
            win_h/2 - _r/2
        };
    };


    // Object spawners
    if (hasKeyPressing(k_numpad_4, 0.1, 0.2)) {
        Object {YELLOW, Body::$solid_stat, win_w, win_h*0.1f,
            {0.f, win_h - win_h*0.1f}};
        log "Object[static] created!\n";
    }

    // Circle spanwers
    if (hasKeyPressing(k_numpad_1, 0.1, 0.2)) {
        Circle {RED, 50, {fastrand(0, win_w), fastrand(0, win_h/4)}};
        log "Red circle created!\n";
    }
    if (hasKeyPressing(k_numpad_2, 0.1, 0.2)) {
        Circle {GREEN, 50, {fastrand(0, win_w), fastrand(0, win_h/4)}};
        log "Green circle created!\n";
    }
    if (hasKeyPressing(k_numpad_3, 0.1, 0.2)) {
        Circle {BLUE, 50, {fastrand(0, win_w), fastrand(0, win_h/4)}};
        log "Blue circle created!\n";
    }


    for (uint i=0u;  i < circles.size();) {
        Circle& crl = circles[i];

        crl.loop();

        if (crl.pos.x > 1920+1000 || crl.pos.x < -1000
            || crl.pos.y > 1200+10'000 || crl.pos.y < -10'000)
        {
            circles.erase(circles.begin() + i);
        } else  {
            ++i;
        }
    }


    // Keybindings
    if (IsKeyPressed(k_c)) {
        circles.clear();
    }
    if (hasKeyPressing(k_s, 1/60, 1/60)) {
        foreach (auto& obj  : objects) {
            obj.pos = {(f32)GetMouseX(), (f32)GetMouseY()};
        }
    }


    foreach (Object& obj  : objects) {
        obj.loop<Circle>();
    }


#pragma region  __RENDER__
    DRAWER();

    foreach (Circle& crl  : circles) {
        crl.draw();
    }

    foreach (Object& obj  : objects) {
        obj.draw();
    }


#pragma region Rest-Code

    EndDrawing();
}


void RENDER(void) {}


void CLEAN(void)
{
    UnloadFont(font);
}


#endif // __cplusplus >= 202302
