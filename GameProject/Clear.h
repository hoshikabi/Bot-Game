#pragma once

class ClearScene
{
private:
    int FontHandle;

public:
    ClearScene();
    ~ClearScene();

    void Init();
    void Draw();
    void Update();
};