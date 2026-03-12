#ifndef CORE_INPUTSYSTEM_WIN32_IMPL_H
#define CORE_INPUTSYSTEM_WIN32_IMPL_H
#pragma once

#include <core/InputSystem.h>
#include <array>

namespace core
{
    struct InputSystem::Impl
    {
        explicit Impl(GLFWwindow* _window);

        std::array<bool, size_t(utils::E_KEYS::Count)> KeyPressed = {};
        std::array<bool, size_t(utils::E_KEYS::Count)> KeyHeld = {};
        std::array<bool, size_t(utils::E_KEYS::Count)> KeyReleased = {};

        std::array<bool, size_t(utils::E_MOUSE_BUTTON::Count)> MouseButtonPressed = {};
        std::array<bool, size_t(utils::E_MOUSE_BUTTON::Count)> MouseButtonHeld = {};
        std::array<bool, size_t(utils::E_MOUSE_BUTTON::Count)> MouseButtonReleased = {};

        std::pair<double, double> mousePosition = {0.0, 0.0};
        std::pair<double, double> mouseDelta = {0.0, 0.0};

        std::pair<double, double> scrollDelta = {0.0, 0.0};

        GLFWwindow* window;

        static void ScrollCallback(GLFWwindow* _window, double _xOffset, double _yOffset);
    };
}

#endif //CORE_INPUTSYSTEM_WIN32_IMPL_H