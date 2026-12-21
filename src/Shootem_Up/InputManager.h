#pragma once
#include "Vector2.h"
#include <SDL3/SDL.h>

class InputManager {
private:
  static const int MOUSE_BUTTON_COUNT = 4; // Taille du tableau

  bool m_quitRequested =
      false; // Variable pour savoir si ont veut quitter le jeu ou pas
  bool m_keysDown[SDL_SCANCODE_COUNT] =
      {}; // Tableaux pour mettre les touches appuyer
  bool m_mouseButtonsDown[MOUSE_BUTTON_COUNT] =
      {}; // Tableaux pour mettre les touches souris appuyer
  bool m_keysPressed[SDL_SCANCODE_COUNT] = {};
  Vector2 m_mousePosition = {
      0.0f,
      0.0f}; // Variable pour avoir la position de la souris sur l'axe x et y

  InputManager() {}
  ~InputManager() {}

public:
  static inline InputManager &Instance() {
    static InputManager instance;
    return instance;
  }

  void Update();
  bool IsQuitRequested() const { return m_quitRequested; }
  bool IsKeyDown(SDL_Scancode scancode) const;
  bool IsMouseButtonDown(Uint8 button) const;
  bool IsKeyPressed(SDL_Scancode scancode) const;
  Vector2 GetMousePosition() const { return m_mousePosition; }
};
