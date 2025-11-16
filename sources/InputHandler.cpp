#include "InputHandler.hpp"

InputHandler::InputHandler() : keystate(nullptr), quit(false)
{
	keystate = SDL_GetKeyboardState(nullptr);
}

InputHandler::~InputHandler()
{
}

void InputHandler::update()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_QUIT)
		{
			quit = true;
		}
		if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
		{
			quit = true;
		}
	}
}

bool InputHandler::isKeyPressed(SDL_Scancode key) const {
	return keystate && keystate[key];
}

bool InputHandler::isMoveForward() const {
	return isKeyPressed(SDL_SCANCODE_W);
}

bool InputHandler::isMoveBackward() const {
	return isKeyPressed(SDL_SCANCODE_S);
}

bool InputHandler::isStrafeLeft() const {
	return isKeyPressed(SDL_SCANCODE_A);
}

bool InputHandler::isStrafeRight() const {
	return isKeyPressed(SDL_SCANCODE_D);
}

bool InputHandler::isRotateLeft() const {
	return isKeyPressed(SDL_SCANCODE_LEFT);
}

bool InputHandler::isRotateRight() const {
	return isKeyPressed(SDL_SCANCODE_RIGHT);
}

bool InputHandler::isExit() const {
	return isKeyPressed(SDL_SCANCODE_ESCAPE);
}
