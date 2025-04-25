#ifndef EVENTHANDLER_H
#define EVENTHANDLER_H

#include <SDL2/SDL.h>
#include <functional>

class EventHandler {
public:
    EventHandler();
    ~EventHandler();

    void setMouseClickCallback(std::function<void(int, int)> callback);
    void setKeyPressCallback(std::function<void(SDL_Keycode)> callback);

    bool handleEvents(SDL_Event &e);

private:
    std::function<void(int, int)> mouse_click_callback_;
    std::function<void(SDL_Keycode)> key_press_callback_;
};

#endif
