#pragma once




class GreenPipePairs
{
    public:
    GreenPipePairs() = default;
    ~GreenPipePairs() = default;


    

    float x = 0,yTop = 0,heightTop = 0;
    float yBottom = 0,heightBottom = 0; 


    static constexpr float width = 100;

    void reusePipe();

    void drawPipePair();
};