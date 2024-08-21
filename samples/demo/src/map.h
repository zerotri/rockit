#pragma once

template<typename Type>
struct Grid2
{
    int width;
    int height;
    Type *data;

    const Type& Get(int x, int y)
    {
        return data[y * width + x];
    }

    void Set(int x, int y, const Type& value)
    {
        data[y * width + x] = value;
    }
};