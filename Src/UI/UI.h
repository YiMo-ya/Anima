#pragma once
#include "User/User.h"

#include "Xs/Xs.h"

namespace UI
{
	class RectUI
	{
	public:
		xs::EV2 pos, size;
		int alpha;

		void Draw(RenWin& window);
	};
}