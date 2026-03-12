#ifndef UTILS_CONVERTERS_H
#define UTILS_CONVERTERS_H
#pragma once

#include <GLFW/glfw3.h>
#include <Xinput.h>

#include <utils/Keys.h>z

namespace utils
{
    int     ToGLFW(E_KEYS _key);
    int     ToGLFW(E_MOUSE_BUTTON _mb);
    WORD    ToXInput(E_CONTROLLER_KEYS _key);
}

#endif //UTILS_CONVERTERS_H
