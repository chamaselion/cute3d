#ifndef INPUT_HANDLER_HPP
#define INPUT_HANDLER_HPP

#include <SDL2/SDL.h>
#include <cstdint>

class InputHandler
{
private:
	const uint8_t* keystate;
	bool quit;

public:
	InputHandler();
	~InputHandler();

	void update();
	bool shouldQuit() const { return quit; }

	// Adjust key bindings by editing methods below
	bool isKeyPressed(SDL_Scancode key) const;
	bool isMoveForward() const;
	bool isMoveBackward() const;
	bool isStrafeLeft() const;
	bool isStrafeRight() const;
	bool isRotateLeft() const;
	bool isRotateRight() const;
	bool isExit() const;
};

#endif
