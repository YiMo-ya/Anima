#include "UI.h"

namespace UI
{
	void RectUI::Draw(RenWin& window)
	{
		using namespace xs;

		pos.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		pos.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		size.x.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
		size.y.UpdateAnimation(XEase::EaseBasic::easeOut, 4);
	}
}