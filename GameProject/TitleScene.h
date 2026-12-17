#pragma once
enum class TitleAction {
	None,
	Start,
	Exit
};


class TitleScene
{
public:
	TitleScene(int screenW, int screenH);
	~TitleScene();
	TitleAction Update();
	void Draw()const;

private:
	struct Button {
		int x, y, w, h;
		const char* label;
	};

	static bool IsHover(const Button& btn, int mx, int my);
	static void DrawCenterString(int centerX, int y, const char* text, unsigned int color, int fontHandle);

	int centerX;
	int titleY;
	int titleFont;
	int btnFont;
	int mouseX;
	int mouseY;
	int prevMouse;
	Button startBtn;
	Button exitBtn;


















};

