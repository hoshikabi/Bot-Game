#pragma once
enum class TitleAction {
	None,
	Start,
	Exit
};

struct MenuRect {
	int left = 0;
	int top = 0;
	int right = 0;
	int bottom = 0;
};

class TitleScene
{
public:
	void Load();
	void Unload();
	TitleAction Update();
	void Draw()const;

private:
	MenuRect GetItemRect(int index, int screenW, int screenH)const;

	int hovered = -1;
	int titleFont = -1;
	int menuFont = -1;
	bool prevLeftClick = false;



















};

