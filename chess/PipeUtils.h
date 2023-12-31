#pragma once
#include "Pipe.h"
#include <thread>
#include <iostream>

#define ZERO_IN_ASCII 48

class PipeUtils {
public:
	enum PipeErrors {
		VALID_NOT_CHESS = ZERO_IN_ASCII,
		VALID_CHESS = ZERO_IN_ASCII + 1,
		INVALID_NOT_YOUR_PLAYER = ZERO_IN_ASCII + 2,
		INVALID_DEST_NOT_FREE = ZERO_IN_ASCII + 3,
		INVALID_CHESS_WILL_APPEAR = ZERO_IN_ASCII + 4,
		INVALID_OUT_OF_BOUNDS = ZERO_IN_ASCII + 5,
		INVALID_ILLEGEAL_MOVEMENT = ZERO_IN_ASCII + 6,
		INVALID_SOURCE_AND_DEST_ARE_EQUAL = ZERO_IN_ASCII + 7,
		GAME_OVER_CHECK_MATE = ZERO_IN_ASCII + 8,
		UNKNOWN_MSG = ZERO_IN_ASCII + 9
	};

	static void InstantiatePipe(Pipe& p) {
		srand(time_t(NULL));

		bool isConnect = p.connect();
		std::string ans;
		while (!isConnect)
		{
			std::cout << "cant connect to graphics" << std::endl;
			std::cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << std::endl;
			std::cin >> ans;

			if (ans == "0")
			{
				std::cout << "trying connect again.." << std::endl;
				Sleep(5000);
				isConnect = p.connect();
			}
			else
			{
				p.close();
				return;
			}
		}
	}
};
