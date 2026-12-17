#include "TitleScene.h"
#include"DxLib.h"
#include<cstring>

TitleScene::TitleScene(int screenW, int screenH) :centerX(screenW / 2), titleY(static_cast<int>(screenH * 0.29f)),
titleFont(CreateFontToHandle(nullptr, 64, 6, DX_FONTTYPE_ANTIALIASING)), btnFont(CreateFontToHandle(nullptr, 28, 4, DX_FONTTYPE_ANTIALIASING)),
mouseX(0), mouseY(0), prevMouse(GetMouseInput()){
	const int btnW = 280;
	const int btnH = 64;
	const int startY = static_cast<int>(screenH * 0.53f);

	startBtn = { centerX - btnW / 2,startY,btnW,btnH,"スタート" };
	exitBtn = { centerX - btnW / 2,startY + 90,btnW,btnH,"閉じる" };
}

TitleScene::~TitleScene() {
	if (titleFont != -1) {
		DeleteFontToHandle(titleFont);
	}

	if (btnFont != -1) {
		DeleteFontToHandle(btnFont);
	}
}

TitleAction TitleScene::Update() {
	GetMousePoint(&mouseX, &mouseY);
	int nowMouse = GetMouseInput();

	bool leftClicked = (nowMouse & MOUSE_INPUT_LEFT) && !(prevMouse & MOUSE_INPUT_LEFT);
	prevMouse = nowMouse;

	if (leftClicked) {
		if (IsHover(startBtn, mouseX, mouseY))
		{
			return TitleAction::Start;
		}
		if (IsHover(exitBtn, mouseX, mouseY))
		{
			return TitleAction::Exit;
		}
	}
	return TitleAction::None;
}

void TitleScene::Draw()const {
	DrawCenterString(centerX, titleY, "タイトル", GetColor(255, 255, 255), titleFont);
	const Button buttons[] = { startBtn,exitBtn };
	const int fontSize = GetFontSizeToHandle(btnFont);
	for (const Button& b : buttons) {
		bool hover = IsHover(b, mouseX, mouseY);
		unsigned int bgColor = hover ? GetColor(80, 140, 220) : GetColor(50, 60, 80);
		unsigned int frameColor = hover ? GetColor(255, 255, 255) : GetColor(160, 170, 190);

		DrawBox(b.x, b.y, b.x + b.w, b.y + b.h, bgColor, TRUE);
		DrawBox(b.x, b.y, b.x + b.w, b.y + b.h, frameColor, FALSE);
		DrawCenterString(b.x + b.w / 2, b.y + (b.h - fontSize) / 2, b.label, GetColor(255, 255, 255), btnFont);
	}

}

bool TitleScene::IsHover(const Button& btn, int mx, int my) {
	return mx >= btn.x && mx <= btn.x + btn.w &&
		my >= btn.y && my <= btn.y + btn.h;
}

void TitleScene::DrawCenterString(int centerX, int y, const char* text, unsigned int color, int fontHandle) {
	int textW = GetDrawStringWidthToHandle(text, static_cast<int>(std::strlen(text)), fontHandle);
	DrawStringToHandle(centerX - textW / 2, y, text, color, fontHandle);
}


