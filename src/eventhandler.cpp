#include "eventhandler.h"
#include <iostream>


EventHandler::EventHandler() {
    mouse_click_callback_ = [](int x, int y) {};
    key_press_callback_ = [](SDL_Keycode key) {};
}

EventHandler::~EventHandler() = default;

void EventHandler::setMouseClickCallback(std::function<void(int, int)> callback){
    mouse_click_callback_ = callback;
}

void EventHandler::setKeyPressCallback(std::function<void(SDL_Keycode)> callback){
    key_press_callback_ = callback;
}

bool EventHandler::handleEvents(SDL_Event &e){
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_QUIT:
                std::cout << "Quit event" << std::endl;
                return false;
                break;

            case SDL_MOUSEBUTTONDOWN: {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    // Left click, process the mouse position
                    int mouseX = e.button.x;
                    int mouseY = e.button.y;
                    mouse_click_callback_(mouseX, mouseY);
                }
                break;
            }

            case SDL_KEYDOWN: {
                // Process keypress events
                std::cout << "key pressed" << std::endl;     
                SDL_Keycode key = e.key.keysym.sym;
                key_press_callback_(key);
                break;
            }

            default:
                break;
        }
    }
    return true;
}
